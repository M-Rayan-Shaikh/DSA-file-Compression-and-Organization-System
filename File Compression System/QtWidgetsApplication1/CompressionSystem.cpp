#define _CRT_SECURE_NO_WARNINGS
#include "CompressionSystem.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
using namespace std;

// ────────────────────────────────────────────────────────────────────────────
// Free helpers
// ────────────────────────────────────────────────────────────────────────────

bool saveCompressedFile(const char* filename, const char* bitString, int bitLen,
    char* symbols, unsigned long long* frequencies, int uniqueCount) {
    ofstream file(filename, ios::binary);
    if (!file) {
        cout << "Error: Cannot write to file '" << filename << "'\n";
        return false;
    }

    file.write((char*)&bitLen, sizeof(int));
    file.write((char*)&uniqueCount, sizeof(int));

    for (int i = 0; i < uniqueCount; i++) {
        file.write(&symbols[i], sizeof(char));
        file.write((char*)&frequencies[i], sizeof(unsigned long long));
    }

    int byteCount;
    char* bytes = bitsToBytes(bitString, bitLen, byteCount);
    file.write(bytes, byteCount);
    delete[] bytes;

    file.close();
    return true;
}

bool saveCompressedWithBits(const char* filename, const char* bitString, int bitLen,
    char* symbols, unsigned long long* frequencies, int uniqueCount,
    const char* originalText, int originalLen) {
    ofstream file(filename);
    if (!file) {
        cout << "Error: Cannot write to file '" << filename << "'\n";
        return false;
    }

    // Section 1: Original Text
    file << "==========================================\n"
        << "         COMPRESSION REPORT               \n"
        << "==========================================\n\n"
        << "ORIGINAL TEXT:\n"
        << "----------------------------------------\n"
        << originalText << "\n"
        << "----------------------------------------\n"
        << "Original Size: " << originalLen << " bytes (" << (originalLen * 8) << " bits)\n\n";

    // Section 2: Huffman Code Table
    file << "HUFFMAN CODE TABLE:\n"
        << "----------------------------------------\n"
        << "Character | Frequency | Huffman Code\n"
        << "----------|-----------|-------------\n";

    struct CodeMapping { char ch; char code[32]; unsigned long long freq; };
    CodeMapping* codeMappings = new CodeMapping[uniqueCount];

    HuffmanTree tempTree;
    tempTree.buildFromFrequencies(symbols, frequencies, uniqueCount);

    for (int i = 0; i < uniqueCount; i++) {
        char singleChar[2] = { symbols[i], '\0' };
        int tempBitLen;
        char* tempCode = tempTree.encode(singleChar, 1, tempBitLen);

        codeMappings[i].ch = symbols[i];
        codeMappings[i].freq = frequencies[i];
        strncpy(codeMappings[i].code, tempCode, tempBitLen);
        codeMappings[i].code[tempBitLen] = '\0';
        delete[] tempCode;

        if (symbols[i] == ' ')  file << "'SPACE'   ";
        else if (symbols[i] == '\n') file << "'NEWLINE' ";
        else if (symbols[i] == '\t') file << "'TAB'     ";
        else                         file << "'" << symbols[i] << "'       ";

        file << "| " << frequencies[i] << "         | " << codeMappings[i].code << "\n";
    }
    file << "----------------------------------------\n\n";

    // Section 3: Character-by-character encoding
    file << "CHARACTER-BY-CHARACTER ENCODING:\n"
        << "----------------------------------------\n";
    int charCount = 0;

    for (int i = 0; i < originalLen; i++) {
        char currentChar = originalText[i];
        for (int j = 0; j < uniqueCount; j++) {
            if (codeMappings[j].ch == currentChar) {
                if (currentChar == ' ')  file << "[SPACE] ";
                else if (currentChar == '\n') file << "[NEWLINE] ";
                else if (currentChar == '\t') file << "[TAB] ";
                else                          file << "[" << currentChar << "] ";

                file << "-> " << codeMappings[j].code
                    << " (" << strlen(codeMappings[j].code) << " bits)\n";
                charCount++;
                break;
            }
        }
    }
    file << "----------------------------------------\n"
        << "Total Characters Encoded: " << charCount << "\n"
        << "Total Bits Used: " << bitLen << " bits\n\n";

    // Section 4: Full bit string
    file << "COMPLETE COMPRESSED BIT STRING:\n"
        << "----------------------------------------\n";
    for (int i = 0; i < bitLen; i++) {
        file << bitString[i];
        if ((i + 1) % 64 == 0 && i < bitLen - 1) file << "\n";
        else if ((i + 1) % 8 == 0 && i < bitLen - 1) file << " ";
    }
    file << "\n----------------------------------------\n\n";

    // Section 5: Compression statistics
    file << "COMPRESSION STATISTICS:\n"
        << "----------------------------------------\n"
        << "Original Size:    " << originalLen << " bytes (" << (originalLen * 8) << " bits)\n"
        << "Compressed Size:  " << (bitLen + 7) / 8 << " bytes (" << bitLen << " bits)\n"
        << "Space Saved:      " << (originalLen - (bitLen + 7) / 8) << " bytes\n"
        << "Compression Ratio: " << ((float)(originalLen * 8) / (float)bitLen) << ":1\n"
        << "Compression Rate:  " << (100.0 - ((float)bitLen / (float)(originalLen * 8) * 100.0)) << "%\n"
        << "----------------------------------------\n\n";

    // Section 6: Hex dump
    file << "BINARY PACKED DATA (Hexadecimal):\n"
        << "----------------------------------------\n";
    int byteCount;
    char* bytes = bitsToBytes(bitString, bitLen, byteCount);
    for (int i = 0; i < byteCount; i++) {
        char hex[4];
        sprintf(hex, "%02X", (unsigned char)bytes[i]);
        file << hex << " ";
        if ((i + 1) % 16 == 0) file << "\n";
    }
    delete[] bytes;
    file << "\n----------------------------------------\n"
        << "Total Bytes: " << byteCount << "\n\n"
        << "==========================================\n"
        << "    END OF COMPRESSION REPORT             \n"
        << "==========================================\n";

    delete[] codeMappings;
    file.close();
    return true;
}

// ────────────────────────────────────────────────────────────────────────────
// CompressionSystem private helpers
// ────────────────────────────────────────────────────────────────────────────

void CompressionSystem::calculateFrequencies(const char* text, int len,
    char*& symbols,
    unsigned long long*& frequencies,
    int& uniqueCount) {
    const int MAX_CHARS = 256;
    unsigned long long freqMap[MAX_CHARS] = { 0 };

    for (int i = 0; i < len; i++) freqMap[(unsigned char)text[i]]++;

    uniqueCount = 0;
    for (int i = 0; i < MAX_CHARS; i++) if (freqMap[i] > 0) uniqueCount++;

    symbols = new char[uniqueCount];
    frequencies = new unsigned long long[uniqueCount];

    int index = 0;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (freqMap[i] > 0) {
            symbols[index] = (char)i;
            frequencies[index] = freqMap[i];
            index++;
        }
    }
}

// ────────────────────────────────────────────────────────────────────────────
// CompressionSystem public methods
// ────────────────────────────────────────────────────────────────────────────

void CompressionSystem::compressFile(const char* filename, const char* content) {
    cout << "\n=== Compressing File: " << filename << " ===\n";

    int len = strlen(content);
    cout << "Original Size: " << len << " bytes\n";

    char* symbols;
    unsigned long long* frequencies;
    int uniqueCount;
    calculateFrequencies(content, len, symbols, frequencies, uniqueCount);

    HuffmanTree huffman;
    huffman.buildFromFrequencies(symbols, frequencies, uniqueCount);

    int encodedBitLen;
    char* encoded = huffman.encode(content, len, encodedBitLen);

    cout << "Compressed Size: " << (encodedBitLen + 7) / 8 << " bytes\n";
    cout << "Compression Ratio: " << ((float)(len * 8) / (float)encodedBitLen) << ":1\n";

    int offset = 0, chunkCount = 0;
    while (offset < len) {
        int chunkSize = (len - offset > CHUNK_SIZE) ? CHUNK_SIZE : (len - offset);
        char* chunkHash = chunkStore.putChunk(content + offset, chunkSize);
        delete[] chunkHash;
        offset += chunkSize;
        chunkCount++;
    }
    cout << "Created " << chunkCount << " chunks\n";

    GraphNode* fileNode = fileGraph.addNode(filename, FILE_NODE);
    fileNode->size = len;

    history.record(new Operation(OP_COMPRESS, filename));
    cout << "File compressed successfully!\n";

    delete[] symbols;
    delete[] frequencies;
    delete[] encoded;
}

void CompressionSystem::compressFileFromDisk(const char* inputPath, const char* outputPath) {
    cout << "\n=== Reading and Compressing File: " << inputPath << " ===\n";

    int fileSize;
    char* content = readFileContent(inputPath, fileSize);
    if (!content) return;

    compressFile(inputPath, content);

    char* symbols;
    unsigned long long* frequencies;
    int uniqueCount;
    calculateFrequencies(content, fileSize, symbols, frequencies, uniqueCount);

    HuffmanTree huffman;
    huffman.buildFromFrequencies(symbols, frequencies, uniqueCount);

    int encodedBitLen;
    char* encoded = huffman.encode(content, fileSize, encodedBitLen);

    if (saveCompressedWithBits(outputPath, encoded, encodedBitLen,
        symbols, frequencies, uniqueCount,
        content, fileSize)) {
        cout << "Detailed compression report saved to: " << outputPath << "\n"
            << "File contains:\n"
            << "  - Original text\n"
            << "  - Huffman symbol table\n"
            << "  - Compressed bit representation\n"
            << "  - Binary hexadecimal data\n";
    }

    delete[] content;
    delete[] symbols;
    delete[] frequencies;
    delete[] encoded;
}

void CompressionSystem::addFile(const char* path, const char* content) {
    cout << "\n=== Adding File: " << path << " ===\n";
    GraphNode* fileNode = fileGraph.addNode(path, FILE_NODE);
    fileNode->size = strlen(content);
    history.record(new Operation(OP_ADD_FILE, path));
    cout << "File added to system!\n";
}

void CompressionSystem::addFileFromDisk(const char* filePath) {
    int fileSize;
    char* content = readFileContent(filePath, fileSize);
    if (!content) return;
    addFile(filePath, content);
    delete[] content;
}

void CompressionSystem::exportToFile(const char* outputPath, const char* content) {
    cout << "\n=== Exporting to File: " << outputPath << " ===\n";
    if (writeFileContent(outputPath, content, strlen(content)))
        cout << "Content exported successfully!\n";
}

void CompressionSystem::createFolder(const char* path) {
    cout << "\n=== Creating Folder: " << path << " ===\n";
    fileGraph.addNode(path, FOLDER_NODE);
    cout << "Folder created!\n";
}

void CompressionSystem::listFiles(const char* path) {
    cout << "\n=== File Structure from " << path << " ===\n";
    fileGraph.listFiles(path);
}

void CompressionSystem::linkFileToFolder(const char* parentPath, const char* childPath) {
    cout << "\n=== Linking " << childPath << " to " << parentPath << " ===\n";
    if (fileGraph.addEdge(parentPath, childPath)) {
        cout << "Successfully linked!\n"
            << "Use Option 7 to view the updated structure.\n";
    }
    else {
        cout << "Error: One or both paths not found in graph.\n"
            << "Make sure both paths exist (use Options 3/4/6 first).\n";
    }
}

void CompressionSystem::showStats() {
    chunkStore.printStats();
    fileGraph.printStats();
    history.printStats();
}

void CompressionSystem::undo() { history.undo(); }
void CompressionSystem::redo() { history.redo(); }

void CompressionSystem::printMenu() {
    cout << "\n============================================\n"
        << "  File Compression & Organization System  \n"
        << "============================================\n"
        << "\n1.  Compress File (Manual Input)\n"
        << "2.  Compress File (From Disk)\n"
        << "3.  Add File (Manual Input)\n"
        << "4.  Add File (From Disk)\n"
        << "5.  Export Text to File\n"
        << "6.  Create Folder\n"
        << "7.  List Files\n"
        << "8.  Show Statistics\n"
        << "9.  Undo\n"
        << "10. Redo\n"
        << "11. Run Demo\n"
        << "12. Link File to Folder (Graph Edge)\n"
        << "13. Exit\n"
        << "\nChoice: ";
}

void CompressionSystem::runDemo() {
    cout << "\n============================================\n"
        << "          Running System Demo              \n"
        << "============================================\n";

    createFolder("/");
    createFolder("/documents");
    createFolder("/code");

    fileGraph.addEdge("/", "/documents");
    fileGraph.addEdge("/", "/code");

    const char* report = "This is a sample report with some repeated data. "
        "This report contains important information.";
    const char* code = "#include <iostream>\nusing namespace std;\n"
        "int main() { cout << \"Hello\"; return 0; }";

    addFile("/documents/report.txt", report);
    compressFile("/documents/report.txt", report);
    fileGraph.addEdge("/documents", "/documents/report.txt");

    addFile("/code/main.cpp", code);
    compressFile("/code/main.cpp", code);
    fileGraph.addEdge("/code", "/code/main.cpp");

    addFile("/documents/report_copy.txt", report);
    compressFile("/documents/report_copy.txt", report);
    fileGraph.addEdge("/documents", "/documents/report_copy.txt");

    listFiles("/");
    showStats();
    cout << "\nDemo completed! Try the other menu options.\n";
}