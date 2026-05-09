#define _CRT_SECURE_NO_WARNINGS
#include "FileGraph.h"
#include <iostream>
#include <cstring>
using namespace std;

// ── Edge ──────────────────────────────────────────────────────────────────────

Edge::Edge(GraphNode* t) : target(t), next(nullptr) {}

// ── GraphNode ─────────────────────────────────────────────────────────────────

GraphNode::GraphNode(const char* nodeId, NodeType t)
    : type(t), edges(nullptr), next(nullptr), size(0), visited(false) {
    id = new char[strlen(nodeId) + 1];
    strcpy(id, nodeId);
}

GraphNode::~GraphNode() {
    delete[] id;
    Edge* curr = edges;
    while (curr) {
        Edge* temp = curr;
        curr = curr->next;
        delete temp;
    }
}

void GraphNode::addEdge(GraphNode* target) {
    Edge* newEdge = new Edge(target);
    newEdge->next = edges;
    edges = newEdge;
}

// ── FileGraph ─────────────────────────────────────────────────────────────────

FileGraph::FileGraph() : nodes(nullptr), nodeCount(0) {}

FileGraph::~FileGraph() {
    GraphNode* curr = nodes;
    while (curr) {
        GraphNode* temp = curr;
        curr = curr->next;
        delete temp;
    }
}

GraphNode* FileGraph::findNode(const char* id) {
    GraphNode* curr = nodes;
    while (curr) {
        if (strcmp(curr->id, id) == 0) return curr;
        curr = curr->next;
    }
    return nullptr;
}

void FileGraph::clearVisited() {
    GraphNode* curr = nodes;
    while (curr) {
        curr->visited = false;
        curr = curr->next;
    }
}

void FileGraph::listHelper(GraphNode* node, int depth) {
    if (!node || node->visited) return;
    node->visited = true;

    for (int i = 0; i < depth; i++) cout << "  ";
    cout << node->id;
    if (node->size > 0) cout << " (" << node->size << " bytes)";
    cout << "\n";

    Edge* edge = node->edges;
    while (edge) {
        if (!edge->target->visited)
            listHelper(edge->target, depth + 1);
        edge = edge->next;
    }
}

GraphNode* FileGraph::addNode(const char* id, NodeType type) {
    GraphNode* existing = findNode(id);
    if (existing) return existing;

    GraphNode* newNode = new GraphNode(id, type);
    newNode->next = nodes;
    nodes = newNode;
    nodeCount++;
    return newNode;
}

bool FileGraph::addEdge(const char* fromId, const char* toId) {
    GraphNode* from = findNode(fromId);
    GraphNode* to = findNode(toId);
    if (!from || !to) return false;
    from->addEdge(to);
    return true;
}

void FileGraph::listFiles(const char* startId) {
    GraphNode* start = findNode(startId);
    if (!start) {
        cout << "Path not found: " << startId << "\n";
        return;
    }
    clearVisited();
    listHelper(start, 0);
}

void FileGraph::printStats() {
    cout << "\n=== File Graph Statistics ===\n";
    cout << "Total Nodes: " << nodeCount << "\n";
}