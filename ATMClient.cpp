#include "ATMClient.h"
#include <iostream>

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace System::Net::Sockets;
using namespace System::Security::Cryptography;

// --- AES encryption helper: encrypt plain text and return base64-encoded ciphertext
String^ ATMClient::EncryptAES(String^ plainText) {
    if (aes == nullptr) return "ERROR: AES not established.";

    MemoryStream^ ms = gcnew MemoryStream();
    ICryptoTransform^ encryptor = aes->CreateEncryptor();
    CryptoStream^ cs = gcnew CryptoStream(ms, encryptor, CryptoStreamMode::Write);
    StreamWriter^ sw = gcnew StreamWriter(cs);
    sw->Write(plainText);
    sw->Close();
    return Convert::ToBase64String(ms->ToArray());
}

// --- AES decryption helper: decrypt base64-encoded ciphertext to plain text
String^ ATMClient::DecryptAES(String^ base64Text) {
    if (aes == nullptr) return "ERROR: AES not established.";

    array<Byte>^ cipherBytes = Convert::FromBase64String(base64Text);
    MemoryStream^ ms = gcnew MemoryStream(cipherBytes);
    ICryptoTransform^ decryptor = aes->CreateDecryptor();
    CryptoStream^ cs = gcnew CryptoStream(ms, decryptor, CryptoStreamMode::Read);
    StreamReader^ sr = gcnew StreamReader(cs);
    return sr->ReadToEnd();
}

// --- Establish TCP connection to server
bool ATMClient::Connect(String^ ip, int port) {
    try {
        client = gcnew TcpClient();
        client->Connect(ip, port);
        stream = client->GetStream();
        reader = gcnew StreamReader(stream);
        writer = gcnew StreamWriter(stream);
        writer->AutoFlush = true;
        return true;
    }
    catch (Exception^ ex) {
        Console::WriteLine("Connection failed: " + ex->Message);
        return false;
    }
}

// --- Cleanly close the connection and resources
void ATMClient::Disconnect() {
    try {
        if (writer != nullptr) writer->Close();
        if (reader != nullptr) reader->Close();
        if (stream != nullptr) stream->Close();
        if (client != nullptr) client->Close();
    }
    catch (Exception^ ex) {
        Console::WriteLine("Error during disconnect: " + ex->Message);
    }
}

// --- Perform hybrid encryption handshake with server
bool ATMClient::PerformAESHandshake() {
    try {
        // Step 1: Request the server's RSA public key
        writer->WriteLine("GET_RSA_PUBLIC_KEY");
        Console::WriteLine("[Client -> Server] GET_RSA_PUBLIC_KEY");

        String^ publicKeyXml = reader->ReadLine();
        Console::WriteLine("[Server -> Client] Received RSA Public Key");

        // Step 2: Generate AES key/IV and encrypt them with RSA
        RSACryptoServiceProvider^ rsa = gcnew RSACryptoServiceProvider();
        rsa->FromXmlString(publicKeyXml);

        aes = gcnew RijndaelManaged();
        aes->GenerateKey();
        aes->GenerateIV();

        array<Byte>^ encryptedKey = rsa->Encrypt(aes->Key, false);
        array<Byte>^ encryptedIV = rsa->Encrypt(aes->IV, false);

        // Step 3: Send encrypted AES key and IV to server
        writer->WriteLine("SEND_AES");
        writer->WriteLine(Convert::ToBase64String(encryptedKey));
        writer->WriteLine(Convert::ToBase64String(encryptedIV));
        Console::WriteLine("[Client -> Server] Sent encrypted AES key and IV");

        // Step 4: Wait for confirmation
        String^ response = reader->ReadLine();
        Console::WriteLine("[Server -> Client] " + response);

        if (response == "OK_AES_ESTABLISHED") {
            Console::WriteLine("Secure AES channel established.");
            return true;
        }
        else {
            Console::WriteLine("Handshake failed: " + response);
            return false;
        }
    }
    catch (Exception^ ex) {
        Console::WriteLine("Handshake error: " + ex->Message);
        return false;
    }
}
// --- Compute SHA-256 digest of a string and return byte array ---
array<Byte>^ ATMClient::ComputeDigest(String^ input) {
    SHA256Managed^ sha = gcnew SHA256Managed();
    array<Byte>^ inputBytes = Encoding::UTF8->GetBytes(input);
    return sha->ComputeHash(inputBytes);
}

// --- Encrypts and sends a command to the server, then decrypts and returns the response
String^ ATMClient::SendCommand(String^ plainText) {
    try {
        if (aes == nullptr)
            return "ERROR: AES not established.";

        // Step 1: Encrypt the message
        String^ encryptedMessage = EncryptAES(plainText);
        // Step 2: Compute digest from the original plaintext
        array<Byte>^ digest = ComputeDigest(plainText);

        // Step 3: Encrypt the digest using AES
        MemoryStream^ ms = gcnew MemoryStream();
        ICryptoTransform^ encryptor = aes->CreateEncryptor();
        CryptoStream^ cs = gcnew CryptoStream(ms, encryptor, CryptoStreamMode::Write);
        cs->Write(digest, 0, digest->Length);
        cs->Close();
        String^ encryptedDigest = Convert::ToBase64String(ms->ToArray());

        // Step 4: Send both encrypted message and encrypted digest
        writer->WriteLine(encryptedMessage);
        writer->WriteLine(encryptedDigest);

        // Step 5: Read server response and decrypt
        String^ response = reader->ReadLine();
        return DecryptAES(response);
    }
    catch (Exception^ ex) {
        return "ERROR: " + ex->Message;
    }
}
