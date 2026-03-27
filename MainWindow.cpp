#include "MainWindow.h"
#include "ui_MainWindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QDateTime>
#include <QtConcurrent>
#include <QThread>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_timer(new QTimer(this))
    , m_processor(new FileProcessor(this))
    , m_watcher(new QFutureWatcher<void>(this))
{
    ui->setupUi(this);
    setupConnections();
    loadSettings();
    updateUIState();
}

MainWindow::~MainWindow()
{
    stopProcessing();
    saveSettings();
    delete ui;
}

void MainWindow::setupConnections()
{
    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::onStartProcessing);
    connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::onStopProcessing);
    connect(ui->browseInputMaskButton, &QPushButton::clicked, this, &MainWindow::onBrowseInputMask);
    connect(ui->browseOutputPathButton, &QPushButton::clicked, this, &MainWindow::onBrowseOutputPath);
    connect(m_timer, &QTimer::timeout, this, &MainWindow::onTimerTimeout);
    connect(m_processor, &FileProcessor::progressUpdated, this, &MainWindow::onProgressUpdated);
    connect(m_processor, &FileProcessor::fileProcessed, this, &MainWindow::onFileProcessed);
    connect(m_processor, &FileProcessor::processingFinished, this, &MainWindow::onProcessingFinished);
    connect(m_watcher, &QFutureWatcher<void>::finished, this, &MainWindow::onProcessingFinished);
    connect(ui->inputMaskEdit, &QLineEdit::textChanged, this, &MainWindow::updateUIState);
    connect(ui->outputPathEdit, &QLineEdit::textChanged, this, &MainWindow::updateUIState);
    connect(ui->xorValueEdit, &QLineEdit::textChanged, this, &MainWindow::updateUIState);
    connect(ui->timerRadio, &QRadioButton::toggled, this, &MainWindow::updateUIState);
    connect(ui->singleRunRadio, &QRadioButton::toggled, this, &MainWindow::updateUIState);
    connect(ui->pollIntervalSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::updateUIState);
}

void MainWindow::onBrowseInputMask()
{
    QString mask = QFileDialog::getOpenFileName(this,
                                                tr("Выберите файл или маску"),
                                                QString(),
                                                tr("Все файлы (*.*)"));

    if (!mask.isEmpty()) {
        ui->inputMaskEdit->setText(mask);
    }
}

void MainWindow::onBrowseOutputPath()
{
    QString path = QFileDialog::getExistingDirectory(this,
                                                     tr("Выберите папку для сохранения результатов"),
                                                     ui->outputPathEdit->text());

    if (!path.isEmpty()) {
        ui->outputPathEdit->setText(path);
    }
}

bool MainWindow::validateSettings()
{
    if (ui->inputMaskEdit->text().isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Укажите маску входных файлов!"));
        return false;
    }

    if (ui->outputPathEdit->text().isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Укажите путь для сохранения результатов!"));
        return false;
    }

    QString xorStr = ui->xorValueEdit->text();
    if (xorStr.isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Введите 8-байтное значение для XOR операции!"));
        return false;
    }

    QByteArray xorBytes = QByteArray::fromHex(xorStr.toUtf8());
    if (xorBytes.size() != 8) {
        QMessageBox::warning(this, tr("Ошибка"),
                             tr("XOR значение должно быть 8 байт (16 hex символов)!\n"
                                "Пример: 0123456789ABCDEF"));
        return false;
    }

    QDir outputDir(ui->outputPathEdit->text());
    if (!outputDir.exists()) {
        if (!outputDir.mkpath(".")) {
            QMessageBox::warning(this, tr("Ошибка"), tr("Не удалось создать папку для выходных файлов!"));
            return false;
        }
    }

    return true;
}

void MainWindow::onStartProcessing()
{
    if (!validateSettings()) {
        return;
    }

    startProcessing();
}

void MainWindow::startProcessing()
{
    ui->logTextEdit->clear();

    FileProcessor::Settings settings;
    settings.inputMask = ui->inputMaskEdit->text();
    settings.outputPath = ui->outputPathEdit->text();
    settings.deleteInput = ui->deleteInputCheckBox->isChecked();
    settings.overwriteMode = ui->overwriteRadio->isChecked() ?
                                 FileProcessor::Overwrite : FileProcessor::AddCounter;

    QByteArray xorValue = QByteArray::fromHex(ui->xorValueEdit->text().toUtf8());
    if (xorValue.size() != 8) {
        xorValue = QByteArray(8, 0);
    }
    settings.xorValue = xorValue;

    m_processor->setSettings(settings);

    if (ui->singleRunRadio->isChecked()) {
        QFuture<void> future = QtConcurrent::run([this]() {
            m_processor->processFiles();
        });
        m_watcher->setFuture(future);

        ui->statusLabel->setText(tr("Статус: Выполняется разовая обработка..."));
        logMessage(tr("Начата разовая обработка файлов"));
    } else {
        int interval = ui->pollIntervalSpinBox->value() * 1000;
        m_timer->start(interval);

        ui->statusLabel->setText(tr("Статус: Ожидание файлов (таймер)..."));
        logMessage(tr("Запущен режим ожидания файлов, интервал: %1 сек").arg(interval/1000));

        QTimer::singleShot(100, this, &MainWindow::onTimerTimeout);
    }

    updateUIState();
}

void MainWindow::onStopProcessing()
{
    stopProcessing();
}

void MainWindow::stopProcessing()
{
    if (m_timer->isActive()) {
        m_timer->stop();
        logMessage(tr("Режим ожидания остановлен"));
    }

    if (m_processor->isProcessing()) {
        m_processor->stopProcessing();
        logMessage(tr("Остановка обработки..."));
        ui->statusLabel->setText(tr("Статус: Остановка..."));
    }

    updateUIState();
}

void MainWindow::onTimerTimeout()
{
    if (!m_processor->isProcessing()) {
        logMessage(tr("Таймер: проверка наличия файлов..."));
        m_processor->processFiles();
    }
}

void MainWindow::onProcessingFinished()
{
    if (m_timer->isActive()) {
        ui->statusLabel->setText(tr("Статус: Ожидание файлов (таймер)..."));
    } else {
        ui->statusLabel->setText(tr("Статус: Готов"));
        logMessage(tr("Обработка завершена"));
    }
    updateUIState();
}

void MainWindow::onProgressUpdated(int current, int total, const QString& currentFile)
{
    if (total > 0) {
        int percent = (current * 100) / total;
        ui->progressBar->setValue(percent);
        ui->progressBar->setFormat(QString("Обработано: %1/%2 (%3%)").arg(current).arg(total).arg(percent));
    }

    ui->currentFileLabel->setText(tr("Текущий файл: %1").arg(currentFile));
}

void MainWindow::onFileProcessed(const QString& filename, bool success, const QString& error)
{
    if (success) {
        logMessage(tr("Обработан: %1").arg(filename));
    } else {
        logMessage(tr("Ошибка при обработке %1: %2").arg(filename, error), true);
    }
}

void MainWindow::logMessage(const QString& message, bool isError)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString formattedMsg = QString("[%1] %2").arg(timestamp, message);

    if (isError) {
        // Используем setTextColor вместо appendHtml
        ui->logTextEdit->setTextColor(Qt::red);
        ui->logTextEdit->append(formattedMsg);
        ui->logTextEdit->setTextColor(Qt::black);
    } else {
        ui->logTextEdit->append(formattedMsg);
    }
}

void MainWindow::updateUIState()
{
    bool isProcessing = m_processor->isProcessing() || m_timer->isActive();
    bool settingsValid = !ui->inputMaskEdit->text().isEmpty() &&
                         !ui->outputPathEdit->text().isEmpty() &&
                         !ui->xorValueEdit->text().isEmpty();

    ui->startButton->setEnabled(!isProcessing && settingsValid);
    ui->stopButton->setEnabled(isProcessing);
    ui->inputMaskEdit->setEnabled(!isProcessing);
    ui->browseInputMaskButton->setEnabled(!isProcessing);
    ui->outputPathEdit->setEnabled(!isProcessing);
    ui->browseOutputPathButton->setEnabled(!isProcessing);
    ui->deleteInputCheckBox->setEnabled(!isProcessing);
    ui->overwriteRadio->setEnabled(!isProcessing);
    ui->addCounterRadio->setEnabled(!isProcessing);
    ui->singleRunRadio->setEnabled(!isProcessing);
    ui->timerRadio->setEnabled(!isProcessing);
    ui->pollIntervalSpinBox->setEnabled(!isProcessing && ui->timerRadio->isChecked());
    ui->xorValueEdit->setEnabled(!isProcessing);

    if (!isProcessing) {
        ui->progressBar->setValue(0);
        ui->progressBar->setFormat("%p%");
        ui->currentFileLabel->setText(tr("Текущий файл: -"));
    }
}

void MainWindow::saveSettings()
{
    QSettings settings("MyCompany", "FileModifier");
    settings.setValue("inputMask", ui->inputMaskEdit->text());
    settings.setValue("outputPath", ui->outputPathEdit->text());
    settings.setValue("deleteInput", ui->deleteInputCheckBox->isChecked());
    settings.setValue("overwriteMode", ui->overwriteRadio->isChecked());
    settings.setValue("singleRunMode", ui->singleRunRadio->isChecked());
    settings.setValue("pollInterval", ui->pollIntervalSpinBox->value());
    settings.setValue("xorValue", ui->xorValueEdit->text());
}

void MainWindow::loadSettings()
{
    QSettings settings("MyCompany", "FileModifier");
    ui->inputMaskEdit->setText(settings.value("inputMask", "").toString());
    ui->outputPathEdit->setText(settings.value("outputPath", "").toString());
    ui->deleteInputCheckBox->setChecked(settings.value("deleteInput", false).toBool());
    ui->overwriteRadio->setChecked(settings.value("overwriteMode", true).toBool());
    ui->addCounterRadio->setChecked(!settings.value("overwriteMode", true).toBool());
    ui->singleRunRadio->setChecked(settings.value("singleRunMode", true).toBool());
    ui->timerRadio->setChecked(!settings.value("singleRunMode", true).toBool());
    ui->pollIntervalSpinBox->setValue(settings.value("pollInterval", 5).toInt());
    ui->xorValueEdit->setText(settings.value("xorValue", "0123456789ABCDEF").toString());
}