#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QFutureWatcher>
#include "FileProcessor.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartProcessing();
    void onStopProcessing();
    void onBrowseInputMask();
    void onBrowseOutputPath();
    void onProcessingFinished();
    void onProgressUpdated(int current, int total, const QString& currentFile);
    void onFileProcessed(const QString& filename, bool success, const QString& error);
    void onTimerTimeout();
    void updateUIState();

private:
    Ui::MainWindow *ui;
    QTimer *m_timer;
    FileProcessor *m_processor;
    QFutureWatcher<void> *m_watcher;

    void setupConnections();
    void startProcessing();
    void stopProcessing();
    void logMessage(const QString& message, bool isError = false);
    bool validateSettings();
    void saveSettings();
    void loadSettings();
};

#endif