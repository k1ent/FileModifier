#ifndef FILEPROCESSOR_H
#define FILEPROCESSOR_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QAtomicInt>
#include <QMutex>
#include <QStringList>
#include <QDir>
#include <QFileInfo>

class FileProcessor : public QObject
{
    Q_OBJECT

public:
    enum OverwriteMode {
        Overwrite,
        AddCounter
    };

    struct Settings {
        QString inputMask;
        QString outputPath;
        bool deleteInput = false;
        OverwriteMode overwriteMode = Overwrite;
        QByteArray xorValue;
    };

    explicit FileProcessor(QObject *parent = nullptr);
    ~FileProcessor();

    void setSettings(const Settings& settings);
    void processFiles();
    void stopProcessing();
    bool isProcessing() const { return m_isProcessing; }

signals:
    void progressUpdated(int current, int total, const QString& currentFile);
    void fileProcessed(const QString& filename, bool success, const QString& error);
    void processingFinished();

private:
    Settings m_settings;
    QAtomicInt m_stopRequested;
    QAtomicInt m_isProcessing;
    QMutex m_mutex;

    QStringList findFiles(const QString& mask);
    QString generateOutputPath(const QString& inputPath, const QString& outputDir,
                               const QString& filename);
    bool processFile(const QString& inputPath, const QString& outputPath);
    QByteArray xorWithValue(const QByteArray& data);
    bool deleteFile(const QString& path);
};

#endif // FILEPROCESSOR_H