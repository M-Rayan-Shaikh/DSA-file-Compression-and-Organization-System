#define _CRT_SECURE_NO_WARNINGS
#include "UndoRedoManager.h"
#include <iostream>
#include <cstring>
using namespace std;

// ── Operation ─────────────────────────────────────────────────────────────────

Operation::Operation(OperationType t, const char* tgt) : type(t) {
    target = new char[strlen(tgt) + 1];
    strcpy(target, tgt);
}

Operation::~Operation() {
    delete[] target;
}

// ── OpNode ────────────────────────────────────────────────────────────────────

OpNode::OpNode(Operation* o) : op(o), next(nullptr) {}

OpNode::~OpNode() {
    delete op;
}

// ── UndoRedoManager ──────────────────────────────────────────────────────────

UndoRedoManager::UndoRedoManager()
    : undoTop(nullptr), redoTop(nullptr), undoCount(0), redoCount(0) {
}

UndoRedoManager::~UndoRedoManager() {
    while (undoTop) {
        OpNode* temp = undoTop;
        undoTop = undoTop->next;
        delete temp;
    }
    while (redoTop) {
        OpNode* temp = redoTop;
        redoTop = redoTop->next;
        delete temp;
    }
}

void UndoRedoManager::record(Operation* op) {
    OpNode* newNode = new OpNode(op);
    newNode->next = undoTop;
    undoTop = newNode;
    undoCount++;

    // Clear redo stack
    while (redoTop) {
        OpNode* temp = redoTop;
        redoTop = redoTop->next;
        delete temp;
    }
    redoCount = 0;
}

bool UndoRedoManager::undo() {
    if (!undoTop) {
        cout << "Nothing to undo!\n";
        return false;
    }

    OpNode* temp = undoTop;
    undoTop = undoTop->next;
    undoCount--;

    temp->next = redoTop;
    redoTop = temp;
    redoCount++;

    cout << "Undone operation on: " << temp->op->target << "\n";
    return true;
}

bool UndoRedoManager::redo() {
    if (!redoTop) {
        cout << "Nothing to redo!\n";
        return false;
    }

    OpNode* temp = redoTop;
    redoTop = redoTop->next;
    redoCount--;

    temp->next = undoTop;
    undoTop = temp;
    undoCount++;

    cout << "Redone operation on: " << temp->op->target << "\n";
    return true;
}

void UndoRedoManager::printStats() {
    cout << "\n=== History ===\n";
    cout << "Undo available: " << undoCount << "\n";
    cout << "Redo available: " << redoCount << "\n";
}