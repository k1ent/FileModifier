#include "FileProcessor.h"
#include <QFile>
#include <QCoreApplication>
#include <QThread>

FileProcessor::FileProcessor(QObject *parent)
    : QObject(parent)
    , m_stopRequested(false)
    , m_isProcessing(false)
{
}

FileProcessor::~FileProcessor()
{
    stopProcessing();
}

void FileProcessor::setSettings(const Settings& settings)
{
    QMutexLocker locker(&m_mutex);
    m_settings = settings;
}

void FileProcessor::processFiles()
{
    if (m_isProcessing.testAndSetAcquire(0, 1)) {
        m_stopRequested = false;

        QMutexLocker locker(&m_mutex);
        QStringList files = findFiles(m_settings.inputMask);

        if (files.isEmpty()) {
            emit progressUpdated(0, 0, "");
            emit processingFinished();
            m_isProcessing = false;
            return;
        }

        int total = files.size();
        int processed = 0;

        for (const QString& inputPath : files) {
            if (m_stopRequested) {
                break;
            }

            QFileInfo fileInfo(inputPath);
            QString filename = fileInfo.fileName();
            QString outputPath = generateOutputPath(inputPath, m_settings.outputPath, filename);

            emit progressUpdated(processed + 1, total, filename);

            bool success = processFile(inputPath, outputPath);

            if (success && m_settings.deleteInput) {
                success = deleteFile(inputPath);
            }

            emit fileProcessed(filename, success, success ? "" : "Ошибка обработки");

            processed++;

            QCoreApplication::processEvents();
        }

        emit progressUpdated(processed, total, "");
        emit processingFinished();
        m_isProcessing = false;
    }
}

void FileProcessor::stopProcessing()
{
    m_stopRequested = true;

    while (m_isProcessing) {
        QThread::msleep(10);
        QCoreApplication::processEvents();
    }
}

QStringList FileProcessor::findFiles(const QString& mask)
{
    QStringList files;
    QFileInfo maskInfo(mask);

    if (maskInfo.isFile() && maskInfo.exists()) {
        files << mask;
    } else {
        QDir dir = maskInfo.dir();
        if (dir.exists()) {
            files = dir.entryList(QStringList() << maskInfo.fileName(),
                                  QDir::Files | QDir::NoDotAndDotDot);

            for (int i = 0; i < files.size(); ++i) {
                files[i] = dir.absoluteFilePath(files[i]);
            }
        }
    }

    return files;
}

QString FileProcessor::generateOutputPath(const QString& inputPath, const QString& outputDir,
                                          const QString& filename)
{
    Q_UNUSED(inputPath);

    QDir dir(outputDir);
    QString outputPath = dir.absoluteFilePath(filename);

    if (m_settings.overwriteMode == AddCounter) {
        QFileInfo fileInfo(outputPath);
        if (fileInfo.exists()) {
            QString baseName = fileInfo.baseName();
            QString suffix = fileInfo.suffix();
            int counter = 1;

            do {
                QString newName = QString("%1_%2").arg(baseName).arg(counter);
                if (!suffix.isEmpty()) {
                    newName += "." + suffix;
                }
                outputPath = dir.absoluteFilePath(newName);
                fileInfo.setFile(outputPath);
                counter++;
            } while (fileInfo.exists());
        }
    }

    return outputPath;
}

bool FileProcessor::processFile(const QString& inputPath, const QString& outputPath)
{
    QFile inputFile(inputPath);
    QFile outputFile(outputPath);

    if (!inputFile.open(QIODevice::ReadOnly)) {
        return false;
    }

    if (!outputFile.open(QIODevice::WriteOnly)) {
        inputFile.close();
        return false;
    }

    const qint64 bufferSize = 64 * 1024;
    QByteArray buffer;
    buffer.resize(bufferSize);

    qint64 bytesRead = 0;

    while ((bytesRead = inputFile.read(buffer.data(), bufferSize)) > 0) {
        if (m_stopRequested) {
            inputFile.close();
            outputFile.close();
            outputFile.remove();
            return false;
        }

        buffer.resize(bytesRead);

        QByteArray processedData = xorWithValue(buffer);

        if (outputFile.write(processedData) != processedData.size()) {
            inputFile.close();
            outputFile.close();
            outputFile.remove();
            return false;
        }

        QCoreApplication::processEvents();
    }

    inputFile.close();
    outputFile.close();

    return true;
}

QByteArray FileProcessor::xorWithValue(const QByteArray& data)
{
    QByteArray result = data;
    int xorSize = m_settings.xorValue.size();

    if (xorSize == 0) {
        return result;
    }

    for (int i = 0; i < result.size(); ++i) {
        result[i] = result[i] ^ m_settings.xorValue[i % xorSize];
    }

    return result;
}

bool FileProcessor::deleteFile(const QString& path)
{
    QFile file(path);
    if (file.exists()) {
        return file.remove();
    }
    return false;
}