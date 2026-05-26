#include <iostream>
#include <thread>
#include <string>
#include <msclr/marshal_cppstd.h>
#include "Bank.h"

using namespace System;
using namespace System::IO;
using namespace System::Net;
using namespace System::Net::Sockets;
using namespace System::Threading;
using namespace System::Collections::Generic;
using namespace System::Security::Cryptography;
using namespace System::Text;

// ---- users ----
Dictionary<String^, String^>^ GetUserTable() {
    Dictionary<String^, String^>^ users = gcnew Dictionary<String^, String^>();
    users["admin"] = "1234";
    users["alice76"] = "c4t5andDogs";
    users["bob99"] = "p455w0rd";
    return users;
}



bool ValidateUser(String^ username, String^ password) {
    Dictionary<String^, String^>^ users = GetUserTable();
    return users->ContainsKey(username) && users[username] == password;
}


// ---- Encryption helpers ----
String^ DecryptAES(String^ base64Text, RijndaelManaged^ aes) {
    array<Byte>^ cipherBytes = Convert::FromBase64String(base64Text);
    MemoryStream^ ms = gcnew MemoryStream(cipherBytes);
    ICryptoTransform^ decryptor = aes->CreateDecryptor();
    CryptoStream^ cs = gcnew CryptoStream(ms, decryptor, CryptoStreamMode::Read);
    StreamReader^ sr = gcnew StreamReader(cs);
    return sr->ReadToEnd();
}
// --- Compute SHA256 digest of a string ---
array<Byte>^ ComputeDigest(String^ input) {
    SHA256Managed^ sha = gcnew SHA256Managed();
    array<Byte>^ bytes = Encoding::UTF8->GetBytes(input);
    return sha->ComputeHash(bytes);
}


String^ EncryptAES(String^ plainText, RijndaelManaged^ aes) {
    MemoryStream^ ms = gcnew MemoryStream();
    ICryptoTransform^ encryptor = aes->CreateEncryptor();
    CryptoStream^ cs = gcnew CryptoStream(ms, encryptor, CryptoStreamMode::Write);
    StreamWriter^ sw = gcnew StreamWriter(cs);
    sw->Write(plainText);
    sw->Close();
    return Convert::ToBase64String(ms->ToArray());
}

// ---- Contexts ----
ref struct ServerContext {
    Bank^ bank;
    RSACryptoServiceProvider^ rsaProvider;
    String^ rsaPublicKey;
};

ref struct ClientSessionArgs {
    TcpClient^ client;
    ServerContext^ serverCtx;
};

// ---- Client Handler ----
void HandleClient(Object^ obj) {
    ClientSessionArgs^ args = (ClientSessionArgs^)obj;
    TcpClient^ client = args->client;
    ServerContext^ ctx = args->serverCtx;

    RSACryptoServiceProvider^ rsaProvider = ctx->rsaProvider;
    String^ rsaPublicKey = ctx->rsaPublicKey;
    Bank^ bank = ctx->bank;

    RijndaelManaged^ aes = nullptr;
    NetworkStream^ stream = client->GetStream();
    StreamReader^ reader = gcnew StreamReader(stream);
    StreamWriter^ writer = gcnew StreamWriter(stream);
    writer->AutoFlush = true;

    String^ clientIP = client->Client->RemoteEndPoint->ToString();
    Console::WriteLine("[Connect] Client IP: " + clientIP);

    bool authenticated = false;
    bool sessionActive = true;
    Customer^ currentCustomer = nullptr;

    while (sessionActive) {
        try {
            // Read either control message or encrypted content
            String^ line = reader->ReadLine();
            if (line == nullptr) break;

            // Handle RSA public key request
            if (line == "GET_RSA_PUBLIC_KEY") {
                writer->WriteLine(rsaPublicKey);
                continue;
            }
            // AES session setup
            else if (line->StartsWith("SEND_AES")) {
                String^ encryptedKey = reader->ReadLine();
                String^ encryptedIV = reader->ReadLine();

                array<Byte>^ key = rsaProvider->Decrypt(Convert::FromBase64String(encryptedKey), false);
                array<Byte>^ iv = rsaProvider->Decrypt(Convert::FromBase64String(encryptedIV), false);

                aes = gcnew RijndaelManaged();
                aes->Key = key;
                aes->IV = iv;

                writer->WriteLine("OK_AES_ESTABLISHED");
                continue;
            }

            // --- Validate session ---
            if (aes == nullptr) {
                writer->WriteLine("ERROR: AES not established");
                continue;
            }

            // --- Read encrypted command and digest ---
            String^ encryptedLine = line;
            String^ encryptedDigest = reader->ReadLine();
            if (encryptedDigest == nullptr) {
                writer->WriteLine(EncryptAES("ERROR: Incomplete message received", aes));
                continue;
            }

            // --- Decrypt the message ---
            String^ decrypted = DecryptAES(encryptedLine, aes);

            // --- Decrypt the digest ---
            array<Byte>^ digestBytes;
            {
                array<Byte>^ encryptedDigestBytes = Convert::FromBase64String(encryptedDigest);
                MemoryStream^ ms = gcnew MemoryStream(encryptedDigestBytes);
                ICryptoTransform^ decryptor = aes->CreateDecryptor();
                CryptoStream^ cs = gcnew CryptoStream(ms, decryptor, CryptoStreamMode::Read);
                MemoryStream^ result = gcnew MemoryStream();
                cs->CopyTo(result);
                digestBytes = result->ToArray();
            }

            // --- Compute expected digest from decrypted message ---
            array<Byte>^ expectedDigest = ComputeDigest(decrypted);

            // --- Compare digests ---
            bool digestMatch = true;
            if (digestBytes->Length != expectedDigest->Length) {
                digestMatch = false;
            }
            else {
                for (int i = 0; i < digestBytes->Length; ++i) {
                    if (digestBytes[i] != expectedDigest[i]) {
                        digestMatch = false;
                        break;
                    }
                }
            }

            if (!digestMatch) {
                Console::WriteLine("[SECURITY] Digest mismatch from client: " + clientIP);
                writer->WriteLine(EncryptAES("ERROR: Digest verification failed", aes));
                continue;
            }

            // --- Process the decrypted command ---
            array<String^>^ parts = decrypted->Split(' ');
            String^ command = parts[0]->ToUpper();

            if (!authenticated) {
                if (command == "LOGIN" && parts->Length == 3) {
                    String^ user = parts[1];
                    String^ pass = parts[2];

                    if (ValidateUser(user, pass)) {
                        authenticated = true;
                        writer->WriteLine(EncryptAES("OK", aes));
                    }
                    else {
                        writer->WriteLine(EncryptAES("ERROR", aes));
                    }
                    continue;
                }
                else {
                    writer->WriteLine(EncryptAES("ERROR: Login required", aes));
                    continue;
                }
            }

            if (command == "FIND_CUSTOMER" && parts->Length == 3) {
                int custNum = Int32::Parse(parts[1]);
                int pin = Int32::Parse(parts[2]);
                currentCustomer = bank->FindCustomer(custNum, pin);
                writer->WriteLine(EncryptAES(currentCustomer != nullptr ? "OK" : "ERROR", aes));
            }
            else if (command == "BALANCE" && currentCustomer != nullptr) {
                double checking = currentCustomer->GetCheckingAccnt()->GetBalance();
                double savings = currentCustomer->GetSavingsAccnt()->GetBalance();
                writer->WriteLine(EncryptAES("CHECKING: " + checking + " SAVINGS: " + savings, aes));
            }
            else if (command == "DEPOSIT" && parts->Length == 3 && currentCustomer != nullptr) {
                String^ accType = parts[1]->ToUpper();
                double amount = Double::Parse(parts[2]);

                BankAccount^ acc = accType == "CHECKING"
                    ? currentCustomer->GetCheckingAccnt()
                    : currentCustomer->GetSavingsAccnt();

                acc->Deposit(amount);
                writer->WriteLine(EncryptAES("New balance: " + acc->GetBalance(), aes));
            }
            else if (command == "WITHDRAW" && parts->Length == 3 && currentCustomer != nullptr) {
                String^ accType = parts[1]->ToUpper();
                double amount = Double::Parse(parts[2]);

                BankAccount^ acc = accType == "CHECKING"
                    ? currentCustomer->GetCheckingAccnt()
                    : currentCustomer->GetSavingsAccnt();

                acc->Withdraw(amount);
                writer->WriteLine(EncryptAES("New balance: " + acc->GetBalance(), aes));
            }
            else if (command == "QUIT") {
                sessionActive = false;
                writer->WriteLine(EncryptAES("GOODBYE", aes));
            }
            else {
                writer->WriteLine(EncryptAES("ERROR: Unknown or malformed command", aes));
            }
        }
        catch (Exception^ ex) {
            writer->WriteLine("ERROR: " + ex->Message);
            Console::WriteLine("[ERROR from " + clientIP + "] " + ex->Message);
            sessionActive = false;
        }
    }

    client->Close();
    Console::WriteLine("[Session End with " + clientIP + "]");
}

// ---- Main Entry Point ----
int main() {
    TcpListener^ listener = gcnew TcpListener(IPAddress::Any, 5000);
    listener->Start();
    Console::WriteLine("ATM Server started on port 5000...");

    // Create bank and RSA
    Bank^ bank = gcnew Bank();
    RSACryptoServiceProvider^ rsaProvider = gcnew RSACryptoServiceProvider(2048);
    String^ rsaPublicKey = rsaProvider->ToXmlString(false);

    // Shared server context
    ServerContext^ serverCtx = gcnew ServerContext();
    serverCtx->bank = bank;
    serverCtx->rsaProvider = rsaProvider;
    serverCtx->rsaPublicKey = rsaPublicKey;

    // Accept connections
    while (true) {
        TcpClient^ client = listener->AcceptTcpClient();
        Console::WriteLine("[Connect] New client connected.");

        ClientSessionArgs^ args = gcnew ClientSessionArgs();
        args->client = client;
        args->serverCtx = serverCtx;

        Thread^ t = gcnew Thread(gcnew ParameterizedThreadStart(&HandleClient));
        t->Start(args);
    }

    return 0;
}
