#pragma once

using namespace System;
using namespace System::IO;
using namespace System::Net::Sockets;
using namespace System::Security::Cryptography;

ref class ATMClient
{
private:
    TcpClient^ client;
    NetworkStream^ stream;
    StreamReader^ reader;
    StreamWriter^ writer;
    RijndaelManaged^ aes;
    array<Byte>^ ComputeDigest(String^ input);


    // AES Encryption
    String^ EncryptAES(String^ plainText);
    String^ DecryptAES(String^ base64Text);

public:
    bool Connect(String^ ip, int port);
    void Disconnect();
    bool PerformAESHandshake(); // New: RSA → AES setup
    String^ SendCommand(String^ plainText); // Now encrypted
    property bool IsConnected {
        bool get() {
            return client != nullptr && client->Connected;
        }
    }
};
