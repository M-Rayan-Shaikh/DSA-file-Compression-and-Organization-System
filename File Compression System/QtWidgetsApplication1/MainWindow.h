#pragma once

#include <QMainWindow>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>
#include <QProgressBar>

#include "ChunkStore.h"
#include "CompressionSystem.h"
#include "FileGraph.h"
#include "HuffmanTree.h"
#include "UndoRedoManager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onCompressFromDisk();
    void onAddFile();
    void onAddChunk();
    void onShowStats();
    void onUndo();
    void onRedo();
    void onClearOutput();

private:
    CompressionSystem compressionSystem;
    ChunkStore* chunkStore;
    FileGraph* fileGraph;
    UndoRedoManager* undoManager;

    QTabWidget* tabWidget;
    QTextEdit* outputArea;
    QProgressBar* progressBar;
    QLabel* statusLabel;

    QLineEdit* filePathInput;
    QLineEdit* fileContentInput;
    QLineEdit* chunkDataInput;

    void setupUI();
    void setupStyles();
    void appendOutput(const QString& text);
    void appendError(const QString& text);
    void appendSuccess(const QString& text);
};