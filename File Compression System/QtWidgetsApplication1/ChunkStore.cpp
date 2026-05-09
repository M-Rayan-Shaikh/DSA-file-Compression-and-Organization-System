#define _CRT_SECURE_NO_WARNINGS
#include "ChunkStore.h"
#include "Utils.h"
#include <iostream>
#include <cstring>
using namespace std;

// ── Chunk ─────────────────────────────────────────────────────────────────────

Chunk::Chunk(const char* d, int s, const char* h)
    : size(s), refCount(1), next(nullptr) {
    data = new char[size];
    memcpy(data, d, size);
    strcpy(hash, h);
}

Chunk::~Chunk() {
    delete[] data;
}

// ── ChunkStore ────────────────────────────────────────────────────────────────

ChunkStore::ChunkStore(int size)
    : tableSize(size), totalChunks(0), uniqueChunks(0),
    totalBytes(0), uniqueBytes(0) {
    hashTable = new Chunk * [tableSize];
    for (int i = 0; i < tableSize; i++) hashTable[i] = nullptr;
}

ChunkStore::~ChunkStore() {
    for (int i = 0; i < tableSize; i++) {
        Chunk* curr = hashTable[i];
        while (curr) {
            Chunk* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
    delete[] hashTable;
}

int ChunkStore::getTableIndex(const char* hash) {
    unsigned long long h = 0;
    for (int i = 0; i < 16; i++) {
        h = h * 16 + (hash[i] >= '0' && hash[i] <= '9'
            ? hash[i] - '0'
            : hash[i] - 'a' + 10);
    }
    return h % tableSize;
}

Chunk* ChunkStore::findChunk(const char* hash) {
    int index = getTableIndex(hash);
    Chunk* curr = hashTable[index];
    while (curr) {
        if (strcmp(curr->hash, hash) == 0) return curr;
        curr = curr->next;
    }
    return nullptr;
}

char* ChunkStore::putChunk(const char* data, int size) {
    unsigned long long hashVal = simpleHash(data, size);
    char* hashStr = new char[17];
    hashToString(hashVal, hashStr);

    totalChunks++;
    totalBytes += size;

    Chunk* existing = findChunk(hashStr);
    if (existing) {
        existing->refCount++;
        delete[] hashStr;

        char* result = new char[17];
        strcpy(result, existing->hash);
        return result;
    }

    int index = getTableIndex(hashStr);
    Chunk* newChunk = new Chunk(data, size, hashStr);
    newChunk->next = hashTable[index];
    hashTable[index] = newChunk;

    uniqueChunks++;
    uniqueBytes += size;

    char* result = new char[17];
    strcpy(result, hashStr);
    delete[] hashStr;
    return result;
}

void ChunkStore::printStats() {
    cout << "\n=== Chunk Store Statistics ===\n";
    cout << "Total Chunks: " << totalChunks << "\n";
    cout << "Unique Chunks: " << uniqueChunks << "\n";
    cout << "Deduplication Saved: " << (totalChunks - uniqueChunks) << " chunks\n";
    cout << "Total Data: " << totalBytes << " bytes\n";
    cout << "Storage Used: " << uniqueBytes << " bytes\n";
    if (totalBytes > 0) {
        float saved = (1.0f - (float)uniqueBytes / totalBytes) * 100;
        cout << "Space Saved: " << saved << "%\n";
    }
}