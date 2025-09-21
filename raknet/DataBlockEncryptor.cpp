#include "DataBlockEncryptor.h"
#include "rijndael.h"
#include <string.h>

DataBlockEncryptor::DataBlockEncryptor()
{
    keySet = false;
    memset(&keyEncrypt, 0, sizeof(keyInstance));
    memset(&keyDecrypt, 0, sizeof(keyInstance));
    memset(&cipherInst, 0, sizeof(cipherInstance));
}

DataBlockEncryptor::~DataBlockEncryptor()
{
}

bool DataBlockEncryptor::IsKeySet(void) const
{
    return keySet;
}

void DataBlockEncryptor::SetKey(const unsigned char* key)
{
    // Initialize cipher instance first
    cipherInit(&cipherInst, 0, NULL);
    
    // Setup encryption and decryption keys
    makeKey(&keyEncrypt, DIR_ENCRYPT, 128, (char*)key);
    makeKey(&keyDecrypt, DIR_DECRYPT, 128, (char*)key);
    
    keySet = true;
}

void DataBlockEncryptor::UnsetKey(void)
{
    keySet = false;
    memset(&keyEncrypt, 0, sizeof(keyInstance));
    memset(&keyDecrypt, 0, sizeof(keyInstance));
    memset(&cipherInst, 0, sizeof(cipherInstance));
}

void DataBlockEncryptor::Encrypt(unsigned char* input, const int inputLength,
                               unsigned char* output, int* outputLength)
{
    if (!keySet)
    {
        if (output != input)
            memcpy(output, input, inputLength);
        *outputLength = inputLength;
        return;
    }

    *outputLength = blockEncrypt(&cipherInst, &keyEncrypt, (BYTE*)input, inputLength, (BYTE*)output);
}

bool DataBlockEncryptor::Decrypt(unsigned char* input, const int inputLength,
                               unsigned char* output, int* outputLength)
{
    if (!keySet)
    {
        if (output != input)
            memcpy(output, input, inputLength);
        *outputLength = inputLength;
        return true;
    }

    *outputLength = blockDecrypt(&cipherInst, &keyDecrypt, (BYTE*)input, inputLength, (BYTE*)output);
    return (*outputLength >= 0); // Return false on error
}