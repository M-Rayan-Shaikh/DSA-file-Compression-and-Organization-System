#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , chunkStore(new ChunkStore())
    , fileGraph(new FileGraph())
    , undoManager(new UndoRedoManager())
{
    setupUI();
    setupStyles();
    appendSuccess("Welcome to DSA Compression System!");
}

MainWindow::~MainWindow()
{
    delete chunkStore;
    delete fileGraph;
    delete undoManager;
}

void MainWindow::setupStyles()
{
    // Simple colorful stylesheet
    this->setStyleSheet(R"(
        QMainWindow {
            background-color: #1a1a2e;
        }
        QTabWidget::pane {
            border: 2px solid #0f3460;
            border-radius: 8px;
            background-color: #16213e;
        }
        QTabBar::tab {
            background-color: #0f3460;
            color: #e94560;
            padding: 8px 16px;
            margin: 4px;
            border-radius: 6px;
            font-weight: bold;
        }
        QTabBar::tab:selected {
            background-color: #e94560;
            color: white;
        }
        QGroupBox {
            color: #e94560;
            font-weight: bold;
            border: 2px solid #0f3460;
            border-radius: 8px;
            margin-top: 12px;
            padding-top: 8px;
        }
        QLineEdit {
            background-color: #0f3460;
            border: 1px solid #e94560;
            border-radius: 4px;
            padding: 6px;
            color: white;
        }
        QPushButton {
            background-color: #e94560;
            border: none;
            border-radius: 6px;
            padding: 8px 16px;
            color: white;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #ff6b6b;
        }
        QTextEdit {
            background-color: #0f3460;
            border: 1px solid #e94560;
            border-radius: 6px;
            color: #00ffaa;
            font-family: Consolas;
        }
        QLabel {
            color: #cccccc;
        }
        QProgressBar {
            border: 2px solid #0f3460;
            border-radius: 5px;
            text-align: center;
            color: white;
        }
        QProgressBar::chunk {
            background-color: #00ffaa;
            border-radius: 3px;
        }
    )");
}

void MainWindow::setupUI()
{
    QWidget* central = new QWidget;
    setCentralWidget(central);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    // Title
    QLabel* title = new QLabel("🚀 DSA Compression System");
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #e94560; padding: 10px;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);

    // Status label
    statusLabel = new QLabel("✅ Ready");
    statusLabel->setStyleSheet("background-color: #0f3460; padding: 5px; border-radius: 4px;");
    mainLayout->addWidget(statusLabel);

    // Tab widget
    tabWidget = new QTabWidget;

    // Tab 1: Compression
    QWidget* compressTab = new QWidget;
    QVBoxLayout* compressLayout = new QVBoxLayout(compressTab);

    QGroupBox* compressGroup = new QGroupBox("📦 Compression");
    QFormLayout* compressForm = new QFormLayout(compressGroup);

    QLineEdit* filenameInput = new QLineEdit;
    filenameInput->setPlaceholderText("file.txt");
    QLineEdit* contentInput = new QLineEdit;
    contentInput->setPlaceholderText("Text to compress...");

    QPushButton* compressBtn = new QPushButton("🔒 Compress");
    QPushButton* diskBtn = new QPushButton("💾 Compress from Disk");

    compressForm->addRow("Filename:", filenameInput);
    compressForm->addRow("Content:", contentInput);
    compressForm->addRow(compressBtn);
    compressForm->addRow(diskBtn);

    compressLayout->addWidget(compressGroup);
    compressLayout->addStretch();

    // Tab 2: File Graph
    QWidget* graphTab = new QWidget;
    QVBoxLayout* graphLayout = new QVBoxLayout(graphTab);

    QGroupBox* graphGroup = new QGroupBox("📁 File Graph");
    QFormLayout* graphForm = new QFormLayout(graphGroup);

    filePathInput = new QLineEdit;
    filePathInput->setPlaceholderText("/path/to/file");
    fileContentInput = new QLineEdit;
    fileContentInput->setPlaceholderText("Content...");

    QPushButton* addFileBtn = new QPushButton("📄 Add File");

    graphForm->addRow("Path:", filePathInput);
    graphForm->addRow("Content:", fileContentInput);
    graphForm->addRow(addFileBtn);

    graphLayout->addWidget(graphGroup);
    graphLayout->addStretch();

    // Tab 3: Chunk Store
    QWidget* chunkTab = new QWidget;
    QVBoxLayout* chunkLayout = new QVBoxLayout(chunkTab);

    QGroupBox* chunkGroup = new QGroupBox("🧩 Chunk Store");
    QFormLayout* chunkForm = new QFormLayout(chunkGroup);

    chunkDataInput = new QLineEdit;
    chunkDataInput->setPlaceholderText("Data to chunk...");

    QPushButton* addChunkBtn = new QPushButton("➕ Add Chunk");

    chunkForm->addRow("Data:", chunkDataInput);
    chunkForm->addRow(addChunkBtn);

    chunkLayout->addWidget(chunkGroup);
    chunkLayout->addStretch();

    // Tab 4: Controls
    QWidget* controlTab = new QWidget;
    QVBoxLayout* controlLayout = new QVBoxLayout(controlTab);

    QGroupBox* controlGroup = new QGroupBox("⚙️ Controls");
    QHBoxLayout* controlForm = new QHBoxLayout(controlGroup);

    QPushButton* statsBtn = new QPushButton("📊 Stats");
    QPushButton* undoBtn = new QPushButton("↩️ Undo");
    QPushButton* redoBtn = new QPushButton("↪️ Redo");

    controlForm->addWidget(statsBtn);
    controlForm->addWidget(undoBtn);
    controlForm->addWidget(redoBtn);

    controlLayout->addWidget(controlGroup);
    controlLayout->addStretch();

    // Add tabs
    tabWidget->addTab(compressTab, "Compression");
    tabWidget->addTab(graphTab, "File Graph");
    tabWidget->addTab(chunkTab, "Chunk Store");
    tabWidget->addTab(controlTab, "Controls");

    // Output area
    outputArea = new QTextEdit;
    outputArea->setReadOnly(true);
    outputArea->setMinimumHeight(200);

    QPushButton* clearBtn = new QPushButton("Clear Output");
    clearBtn->setMaximumWidth(100);

    progressBar = new QProgressBar;
    progressBar->setVisible(false);

    // Layout
    mainLayout->addWidget(tabWidget);
    mainLayout->addWidget(outputArea);

    QHBoxLayout* bottomLayout = new QHBoxLayout;
    bottomLayout->addWidget(clearBtn);
    bottomLayout->addStretch();
    bottomLayout->addWidget(progressBar);
    mainLayout->addLayout(bottomLayout);

    // Connections
    connect(compressBtn, &QPushButton::clicked, this, [this, filenameInput, contentInput]() {
        if (!filenameInput->text().isEmpty() && !contentInput->text().isEmpty()) {
            compressionSystem.compressFile(
                filenameInput->text().toStdString().c_str(),
                contentInput->text().toStdString().c_str()
            );
            appendSuccess("Compressed: " + filenameInput->text());
        }
        else {
            appendError("Enter filename and content");
        }
        });

    connect(diskBtn, &QPushButton::clicked, this, &MainWindow::onCompressFromDisk);
    connect(addFileBtn, &QPushButton::clicked, this, &MainWindow::onAddFile);
    connect(addChunkBtn, &QPushButton::clicked, this, &MainWindow::onAddChunk);
    connect(statsBtn, &QPushButton::clicked, this, &MainWindow::onShowStats);
    connect(undoBtn, &QPushButton::clicked, this, &MainWindow::onUndo);
    connect(redoBtn, &QPushButton::clicked, this, &MainWindow::onRedo);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::onClearOutput);
}

void MainWindow::appendOutput(const QString& text)
{
    outputArea->append(text);
}

void MainWindow::appendError(const QString& text)
{
    outputArea->append("❌ ERROR: " + text);
    statusLabel->setText("❌ " + text);
}

void MainWindow::appendSuccess(const QString& text)
{
    outputArea->append("✅ " + text);
    statusLabel->setText("✅ " + text);
}

void MainWindow::onCompressFromDisk()
{
    QString input = QFileDialog::getOpenFileName(this, "Select File");
    if (input.isEmpty()) return;

    QString output = QFileDialog::getSaveFileName(this, "Save As");
    if (output.isEmpty()) return;

    compressionSystem.compressFileFromDisk(input.toStdString().c_str(), output.toStdString().c_str());
    appendSuccess("Compressed: " + input);
}

void MainWindow::onAddFile()
{
    QString path = filePathInput->text();
    QString content = fileContentInput->text();

    if (path.isEmpty()) {
        appendError("Enter file path");
        return;
    }

    compressionSystem.addFile(path.toStdString().c_str(), content.toStdString().c_str());
    appendSuccess("Added file: " + path);
}

void MainWindow::onAddChunk()
{
    QString data = chunkDataInput->text();

    if (data.isEmpty()) {
        appendError("Enter data");
        return;
    }

    char* hash = chunkStore->putChunk(data.toStdString().c_str(), data.length());
    appendSuccess("Chunk added! Hash: " + QString(hash));
    delete[] hash;
}

void MainWindow::onShowStats()
{
    appendOutput("\n=== SYSTEM STATS ===");
    compressionSystem.showStats();
}

void MainWindow::onUndo()
{
    compressionSystem.undo();
    appendSuccess("Undo performed");
}

void MainWindow::onRedo()
{
    compressionSystem.redo();
    appendSuccess("Redo performed");
}

void MainWindow::onClearOutput()
{
    outputArea->clear();
    appendSuccess("Console cleared");
}