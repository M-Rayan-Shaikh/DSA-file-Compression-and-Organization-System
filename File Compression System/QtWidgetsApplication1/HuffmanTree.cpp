#define _CRT_SECURE_NO_WARNINGS
#include "HuffmanTree.h"
#include <cstring>

// ── HuffmanNode ───────────────────────────────────────────────────────────────

HuffmanNode::HuffmanNode(char s, unsigned long long f)
    : symbol(s), frequency(f), left(nullptr), right(nullptr) {
}

bool HuffmanNode::isLeaf() const {
    return left == nullptr && right == nullptr;
}

// ── MinHeap ───────────────────────────────────────────────────────────────────

MinHeap::MinHeap(int cap) : capacity(cap), size(0) {
    heap = new HuffmanNode * [capacity];
}

MinHeap::~MinHeap() {
    delete[] heap;
}

void MinHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index]->frequency >= heap[parent]->frequency) break;

        HuffmanNode* temp = heap[index];
        heap[index] = heap[parent];
        heap[parent] = temp;

        index = parent;
    }
}

void MinHeap::heapifyDown(int index) {
    while (true) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && heap[left]->frequency < heap[smallest]->frequency) smallest = left;
        if (right < size && heap[right]->frequency < heap[smallest]->frequency) smallest = right;

        if (smallest == index) break;

        HuffmanNode* temp = heap[index];
        heap[index] = heap[smallest];
        heap[smallest] = temp;

        index = smallest;
    }
}

void MinHeap::push(HuffmanNode* node) {
    if (size >= capacity) return;
    heap[size] = node;
    heapifyUp(size);
    size++;
}

HuffmanNode* MinHeap::pop() {
    if (size == 0) return nullptr;
    HuffmanNode* minNode = heap[0];
    heap[0] = heap[size - 1];
    size--;
    heapifyDown(0);
    return minNode;
}

int MinHeap::getSize() const { return size; }

// ── HuffmanTree::CodeNode ─────────────────────────────────────────────────────

HuffmanTree::CodeNode::CodeNode(char c, const char* cd) : ch(c), next(nullptr) {
    code = new char[strlen(cd) + 1];
    strcpy(code, cd);
}

HuffmanTree::CodeNode::~CodeNode() {
    delete[] code;
}

// ── HuffmanTree ───────────────────────────────────────────────────────────────

HuffmanTree::HuffmanTree() : root(nullptr), codeTable(nullptr) {}

HuffmanTree::~HuffmanTree() {
    deleteTree(root);
    deleteCodeTable();
}

void HuffmanTree::deleteTree(HuffmanNode* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void HuffmanTree::deleteCodeTable() {
    while (codeTable) {
        CodeNode* temp = codeTable;
        codeTable = codeTable->next;
        delete temp;
    }
}

void HuffmanTree::buildCodesHelper(HuffmanNode* node, char* prefix, int depth) {
    if (node->isLeaf()) {
        prefix[depth] = '\0';
        CodeNode* newCode = new CodeNode(node->symbol, prefix);
        newCode->next = codeTable;
        codeTable = newCode;
        return;
    }

    if (node->left) {
        prefix[depth] = '0';
        buildCodesHelper(node->left, prefix, depth + 1);
    }
    if (node->right) {
        prefix[depth] = '1';
        buildCodesHelper(node->right, prefix, depth + 1);
    }
}

void HuffmanTree::buildFromFrequencies(char* symbols, unsigned long long* frequencies, int size) {
    if (size == 0) return;

    MinHeap pq(size);
    for (int i = 0; i < size; i++) {
        pq.push(new HuffmanNode(symbols[i], frequencies[i]));
    }

    while (pq.getSize() > 1) {
        HuffmanNode* left = pq.pop();
        HuffmanNode* right = pq.pop();

        HuffmanNode* parent = new HuffmanNode('\0', left->frequency + right->frequency);
        parent->left = left;
        parent->right = right;

        pq.push(parent);
    }

    root = pq.pop();

    char prefix[256];
    buildCodesHelper(root, prefix, 0);
}

char* HuffmanTree::encode(const char* text, int textLen, int& encodedBitLen) {
    char* bitString = new char[textLen * 32];
    int bitPos = 0;

    for (int i = 0; i < textLen; i++) {
        CodeNode* curr = codeTable;
        while (curr) {
            if (curr->ch == text[i]) {
                for (int j = 0; curr->code[j] != '\0'; j++) {
                    bitString[bitPos++] = curr->code[j];
                }
                break;
            }
            curr = curr->next;
        }
    }

    bitString[bitPos] = '\0';
    encodedBitLen = bitPos;
    return bitString;
}

char* HuffmanTree::decode(const char* encoded, int bitLen, int& decodedLen) {
    if (!root) return nullptr;

    char* decoded = new char[bitLen + 1];
    int decPos = 0;
    HuffmanNode* current = root;

    for (int i = 0; i < bitLen; i++) {
        current = (encoded[i] == '0') ? current->left : current->right;

        if (current->isLeaf()) {
            decoded[decPos++] = current->symbol;
            current = root;
        }
    }

    decoded[decPos] = '\0';
    decodedLen = decPos;
    return decoded;
}

HuffmanNode* HuffmanTree::getRoot() const { return root; }