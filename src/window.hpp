#pragma once

#include <QMainWindow>

class QComboBox;
class QLineEdit;
class QPlainTextEdit;
class QProcess;
class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void browseInput();
    void browseOutput();
    void runTransform();
    void onProcessFinished(int exitCode);

private:
    void appendLog(const QString& line);

    QLineEdit* inputEdit_ = nullptr;
    QLineEdit* outputEdit_ = nullptr;
    QComboBox* modeCombo_ = nullptr;
    QPushButton* runBtn_ = nullptr;
    QPlainTextEdit* logView_ = nullptr;
    QProcess* proc_ = nullptr;
};