#include "window.hpp"

#include <QComboBox>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QProcess>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    auto* form = new QGridLayout();

    inputEdit_ = new QLineEdit(this);
    auto* inBrowse = new QPushButton(tr("Browse..."), this);
    form->addWidget(new QLabel(tr("Input:"), this), 0, 0);
    form->addWidget(inputEdit_, 0, 1);
    form->addWidget(inBrowse, 0, 2);

    modeCombo_ = new QComboBox(this);
    modeCombo_->addItem(tr("Copy a NIfTI file"));
    modeCombo_->addItem(tr("DICOM Dir -> NIfTI (dcm2niix)"));
    form->addWidget(new QLabel(tr("Transform:"), this), 1, 0);
    form->addWidget(modeCombo_, 1, 1, 1, 2);

    outputEdit_ = new QLineEdit(this);
    auto* outBrowse = new QPushButton(tr("Browse..."), this);
    form->addWidget(new QLabel(tr("Output:"), this), 2, 0);
    form->addWidget(outputEdit_, 2, 1);
    form->addWidget(outBrowse, 2, 2);

    runBtn_ = new QPushButton(tr("Run"), this);
    logView_ = new QPlainTextEdit(this);
    logView_->setReadOnly(true);

    root->addLayout(form);
    root->addWidget(runBtn_);
    root->addWidget(logView_, 1);
    setCentralWidget(central);
    setWindowTitle(tr("QUARMI"));
    resize(640, 380);

    connect(inBrowse, &QPushButton::clicked, this, &MainWindow::browseInput);
    connect(outBrowse, &QPushButton::clicked, this, &MainWindow::browseOutput);
    connect(runBtn_, &QPushButton::clicked, this, &MainWindow::runTransform);
}

void MainWindow::browseInput() {
    //const QString startDir = QStringLiteral("/mnt/c/Miscellaneous/Ongoing/etests/quarmi");
    const QString path = (modeCombo_->currentIndex() == 1)
        ? QFileDialog::getExistingDirectory(this, tr("Select DICOM Folder") /*, startDir */)
        : QFileDialog::getOpenFileName(this, tr("Select Input File") /*, startDir */);
    if (!path.isEmpty()) {
        inputEdit_->setText(path.trimmed());
    }
}

void MainWindow::browseOutput() {
    const QString path = (modeCombo_->currentIndex() == 1)
        ? QFileDialog::getExistingDirectory(this, tr("Select Output Folder"))
        : QFileDialog::getSaveFileName(this, tr("Save Output File"));
    if (!path.isEmpty()) {
        outputEdit_->setText(path.trimmed());
    }
}

void MainWindow::runTransform() {
    const QString inPath = inputEdit_->text().trimmed();
    const QString outPath = outputEdit_->text().trimmed();

    if (inPath.isEmpty() || outPath.isEmpty()) {
        appendLog(tr("*ERROR: Input and output paths are required..."));
        return;
    }
    if (!QFileInfo::exists(inPath)) {
        appendLog(tr("*ERROR: Input path does not exist: %1...").arg(inPath));
        return;
    }

    if (modeCombo_->currentIndex() == 0) {
        if (QFile::exists(outPath) && !QFile::remove(outPath)) {
            appendLog(tr("*ERROR: Could not overwrite existing output: %1...").arg(outPath));
            return;
        }
        if (QFile::copy(inPath, outPath)) {
            appendLog(tr("*SUCCESS: Wrote %1!").arg(outPath));
        }
        else {
            appendLog(tr("*ERROR: Copy failed from %1 to %2...").arg(inPath, outPath));
        }
        return;
    }

    runBtn_->setEnabled(false);
    proc_ = new QProcess(this);
    connect(proc_, &QProcess::readyReadStandardOutput, this, [this]() {
        appendLog(QString::fromLocal8Bit(proc_->readAllStandardOutput()).trimmed());
        });
    connect(proc_, &QProcess::readyReadStandardError, this, [this]() {
        appendLog(QString::fromLocal8Bit(proc_->readAllStandardError()).trimmed());
        });
    connect(proc_, &QProcess::errorOccurred, this, [this](QProcess::ProcessError err) {
        appendLog(tr("Process error (%1): %2").arg(err).arg(proc_->errorString()));
        runBtn_->setEnabled(true);
        });
    connect(proc_, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
        this, [this](int code, QProcess::ExitStatus) { onProcessFinished(code); });

    QFileInfo outInfo(outPath);
    if (outInfo.exists() && !outInfo.isDir()) {
        appendLog(tr("Error: dcm2niix output must be a directory, not a file: %1").arg(outPath));
        return;
    }
    if (!outInfo.exists() && !QDir().mkpath(outPath)) {
        appendLog(tr("Error: Could not create output directory: %1").arg(outPath));
        return;
    }

    appendLog(tr("Running dcm2niix..."));
    proc_->start(QStringLiteral("dcm2niix"), { QStringLiteral("-o"), outPath, inPath });
}

void MainWindow::onProcessFinished(int exitCode) {
    runBtn_->setEnabled(true);
    appendLog(tr("Finished with exit code %1").arg(exitCode));
    if (proc_) {
        proc_->deleteLater();
        proc_ = nullptr;
    }
}

void MainWindow::appendLog(const QString& line) {
    if (!line.isEmpty()) {
        logView_->appendPlainText(line);
    }
}