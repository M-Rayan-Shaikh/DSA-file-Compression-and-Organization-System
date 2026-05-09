#define _CRT_SECURE_NO_WARNINGS
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

unsigned long long simpleHash(const char* data, int len) {
    unsigned long long hash = 5381;
    for (int i = 0; i < len; i++) {
        hash = ((hash << 5) + hash) + (unsigned char)data[i];
    }
    return hash;
}

void hashToString(unsigned long long hash, char* output) {
    const char* hexChars = "0123456789abcdef";
    for (int i = 15; i >= 0; i--) {
        output[i] = hexChars[hash & 0xF];
        hash >>= 4;
    }
    output[16] = '\0';
}

char* readFileContent(const char* filename, int& fileSize) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cout << "Error: Cannot open file '" << filename << "'\n";
        fileSize = 0;
        return nullptr;
    }

    file.seekg(0, ios::end);
    fileSize = file.tellg();
    file.seekg(0, ios::beg);

    char* content = new char[fileSize + 1];
    file.read(content, fileSize);
    content[fileSize] = '\0';
    file.close();

    return content;
}

bool writeFileContent(const char* filename, const char* content, int size) {
    ofstream file(filename, ios::binary);
    if (!file) {
        cout << "Error: Cannot write to file '" << filename << "'\n";
        return false;
    }

    file.write(content, size);
    file.close();
    return true;
}

char* bitsToBytes(const char* bitString, int bitLen, int& byteCount) {
    byteCount = (bitLen + 7) / 8;
    char* bytes = new char[byteCount];
    memset(bytes, 0, byteCount);

    for (int i = 0; i < bitLen; i++) {
        if (bitString[i] == '1') {
            int byteIndex = i / 8;
            int bitIndex = 7 - (i % 8);
            bytes[byteIndex] |= (1 << bitIndex);
        }
    }

    return bytes;
}