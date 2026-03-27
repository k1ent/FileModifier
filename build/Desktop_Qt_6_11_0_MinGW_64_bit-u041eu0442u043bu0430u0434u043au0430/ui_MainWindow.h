/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label;
    QLineEdit *inputMaskEdit;
    QPushButton *browseInputMaskButton;
    QCheckBox *deleteInputCheckBox;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_2;
    QLabel *label_2;
    QLineEdit *outputPathEdit;
    QPushButton *browseOutputPathButton;
    QHBoxLayout *horizontalLayout;
    QRadioButton *overwriteRadio;
    QRadioButton *addCounterRadio;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout_3;
    QRadioButton *singleRunRadio;
    QRadioButton *timerRadio;
    QLabel *label_3;
    QSpinBox *pollIntervalSpinBox;
    QGroupBox *groupBox_4;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_4;
    QLineEdit *xorValueEdit;
    QGroupBox *groupBox_5;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *startButton;
    QPushButton *stopButton;
    QGroupBox *groupBox_6;
    QVBoxLayout *verticalLayout_2;
    QProgressBar *progressBar;
    QLabel *currentFileLabel;
    QLabel *statusLabel;
    QTextEdit *logTextEdit;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        groupBox = new QGroupBox(centralwidget);
        groupBox->setObjectName("groupBox");
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(groupBox);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        inputMaskEdit = new QLineEdit(groupBox);
        inputMaskEdit->setObjectName("inputMaskEdit");

        gridLayout->addWidget(inputMaskEdit, 0, 1, 1, 1);

        browseInputMaskButton = new QPushButton(groupBox);
        browseInputMaskButton->setObjectName("browseInputMaskButton");

        gridLayout->addWidget(browseInputMaskButton, 0, 2, 1, 1);

        deleteInputCheckBox = new QCheckBox(groupBox);
        deleteInputCheckBox->setObjectName("deleteInputCheckBox");

        gridLayout->addWidget(deleteInputCheckBox, 1, 1, 1, 1);


        verticalLayout->addWidget(groupBox);

        groupBox_2 = new QGroupBox(centralwidget);
        groupBox_2->setObjectName("groupBox_2");
        gridLayout_2 = new QGridLayout(groupBox_2);
        gridLayout_2->setObjectName("gridLayout_2");
        label_2 = new QLabel(groupBox_2);
        label_2->setObjectName("label_2");

        gridLayout_2->addWidget(label_2, 0, 0, 1, 1);

        outputPathEdit = new QLineEdit(groupBox_2);
        outputPathEdit->setObjectName("outputPathEdit");

        gridLayout_2->addWidget(outputPathEdit, 0, 1, 1, 1);

        browseOutputPathButton = new QPushButton(groupBox_2);
        browseOutputPathButton->setObjectName("browseOutputPathButton");

        gridLayout_2->addWidget(browseOutputPathButton, 0, 2, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        overwriteRadio = new QRadioButton(groupBox_2);
        overwriteRadio->setObjectName("overwriteRadio");
        overwriteRadio->setChecked(true);

        horizontalLayout->addWidget(overwriteRadio);

        addCounterRadio = new QRadioButton(groupBox_2);
        addCounterRadio->setObjectName("addCounterRadio");

        horizontalLayout->addWidget(addCounterRadio);


        gridLayout_2->addLayout(horizontalLayout, 1, 1, 1, 1);


        verticalLayout->addWidget(groupBox_2);

        groupBox_3 = new QGroupBox(centralwidget);
        groupBox_3->setObjectName("groupBox_3");
        gridLayout_3 = new QGridLayout(groupBox_3);
        gridLayout_3->setObjectName("gridLayout_3");
        singleRunRadio = new QRadioButton(groupBox_3);
        singleRunRadio->setObjectName("singleRunRadio");
        singleRunRadio->setChecked(true);

        gridLayout_3->addWidget(singleRunRadio, 0, 0, 1, 1);

        timerRadio = new QRadioButton(groupBox_3);
        timerRadio->setObjectName("timerRadio");

        gridLayout_3->addWidget(timerRadio, 0, 1, 1, 1);

        label_3 = new QLabel(groupBox_3);
        label_3->setObjectName("label_3");

        gridLayout_3->addWidget(label_3, 1, 0, 1, 1);

        pollIntervalSpinBox = new QSpinBox(groupBox_3);
        pollIntervalSpinBox->setObjectName("pollIntervalSpinBox");
        pollIntervalSpinBox->setMinimum(1);
        pollIntervalSpinBox->setMaximum(3600);
        pollIntervalSpinBox->setValue(5);

        gridLayout_3->addWidget(pollIntervalSpinBox, 1, 1, 1, 1);


        verticalLayout->addWidget(groupBox_3);

        groupBox_4 = new QGroupBox(centralwidget);
        groupBox_4->setObjectName("groupBox_4");
        horizontalLayout_2 = new QHBoxLayout(groupBox_4);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_4 = new QLabel(groupBox_4);
        label_4->setObjectName("label_4");

        horizontalLayout_2->addWidget(label_4);

        xorValueEdit = new QLineEdit(groupBox_4);
        xorValueEdit->setObjectName("xorValueEdit");
        xorValueEdit->setMaxLength(16);

        horizontalLayout_2->addWidget(xorValueEdit);


        verticalLayout->addWidget(groupBox_4);

        groupBox_5 = new QGroupBox(centralwidget);
        groupBox_5->setObjectName("groupBox_5");
        horizontalLayout_3 = new QHBoxLayout(groupBox_5);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        startButton = new QPushButton(groupBox_5);
        startButton->setObjectName("startButton");
        startButton->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; }"));

        horizontalLayout_3->addWidget(startButton);

        stopButton = new QPushButton(groupBox_5);
        stopButton->setObjectName("stopButton");
        stopButton->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #f44336; color: white; font-weight: bold; }"));

        horizontalLayout_3->addWidget(stopButton);


        verticalLayout->addWidget(groupBox_5);

        groupBox_6 = new QGroupBox(centralwidget);
        groupBox_6->setObjectName("groupBox_6");
        verticalLayout_2 = new QVBoxLayout(groupBox_6);
        verticalLayout_2->setObjectName("verticalLayout_2");
        progressBar = new QProgressBar(groupBox_6);
        progressBar->setObjectName("progressBar");
        progressBar->setValue(0);

        verticalLayout_2->addWidget(progressBar);

        currentFileLabel = new QLabel(groupBox_6);
        currentFileLabel->setObjectName("currentFileLabel");

        verticalLayout_2->addWidget(currentFileLabel);

        statusLabel = new QLabel(groupBox_6);
        statusLabel->setObjectName("statusLabel");

        verticalLayout_2->addWidget(statusLabel);

        logTextEdit = new QTextEdit(groupBox_6);
        logTextEdit->setObjectName("logTextEdit");
        logTextEdit->setReadOnly(true);

        verticalLayout_2->addWidget(logTextEdit);


        verticalLayout->addWidget(groupBox_6);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "File Modifier - \320\221\320\270\320\275\320\260\321\200\320\275\320\260\321\217 \320\274\320\276\320\264\320\270\321\204\320\270\320\272\320\260\321\206\320\270\321\217 \321\204\320\260\320\271\320\273\320\276\320\262", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \320\262\321\205\320\276\320\264\320\275\321\213\321\205 \320\264\320\260\320\275\320\275\321\213\321\205", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\234\320\260\321\201\320\272\320\260 \320\262\321\205\320\276\320\264\320\275\321\213\321\205 \321\204\320\260\320\271\320\273\320\276\320\262:", nullptr));
        inputMaskEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\277\321\200\320\270\320\274\320\265\321\200: *.txt \320\270\320\273\320\270 C:/temp/test.bin", nullptr));
        browseInputMaskButton->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\267\320\276\321\200...", nullptr));
        deleteInputCheckBox->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\321\217\321\202\321\214 \320\262\321\205\320\276\320\264\320\275\321\213\320\265 \321\204\320\260\320\271\320\273\321\213 \320\277\320\276\321\201\320\273\320\265 \320\276\320\261\321\200\320\260\320\261\320\276\321\202\320\272\320\270", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("MainWindow", "\320\235\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270 \320\262\321\213\321\205\320\276\320\264\320\275\321\213\321\205 \320\264\320\260\320\275\320\275\321\213\321\205", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\320\237\321\203\321\202\321\214 \321\201\320\276\321\205\321\200\320\260\320\275\320\265\320\275\320\270\321\217:", nullptr));
        outputPathEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \320\277\320\260\320\277\320\272\321\203 \320\264\320\273\321\217 \321\201\320\276\321\205\321\200\320\260\320\275\320\265\320\275\320\270\321\217", nullptr));
        browseOutputPathButton->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\267\320\276\321\200...", nullptr));
        overwriteRadio->setText(QCoreApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\320\267\320\260\320\277\320\270\321\201\321\213\320\262\320\260\321\202\321\214", nullptr));
        addCounterRadio->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\273\321\217\321\202\321\214 \321\201\321\207\320\265\321\202\321\207\320\270\320\272 \320\272 \320\270\320\274\320\265\320\275\320\270", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\266\320\270\320\274 \321\200\320\260\320\261\320\276\321\202\321\213", nullptr));
        singleRunRadio->setText(QCoreApplication::translate("MainWindow", "\320\240\320\260\320\267\320\276\320\262\321\213\320\271 \320\267\320\260\320\277\321\203\321\201\320\272", nullptr));
        timerRadio->setText(QCoreApplication::translate("MainWindow", "\320\240\320\260\320\261\320\276\321\202\320\260 \320\277\320\276 \321\202\320\260\320\271\320\274\320\265\321\200\321\203", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\320\230\320\275\321\202\320\265\321\200\320\262\320\260\320\273 \320\276\320\277\321\200\320\276\321\201\320\260 (\321\201\320\265\320\272):", nullptr));
        groupBox_4->setTitle(QCoreApplication::translate("MainWindow", "XOR \320\276\320\277\320\265\321\200\320\260\321\206\320\270\321\217", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "8-\320\261\320\260\320\271\321\202\320\275\320\276\320\265 \320\267\320\275\320\260\321\207\320\265\320\275\320\270\320\265 (hex):", nullptr));
        xorValueEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "0123456789ABCDEF", nullptr));
        groupBox_5->setTitle(QCoreApplication::translate("MainWindow", "\320\243\320\277\321\200\320\260\320\262\320\273\320\265\320\275\320\270\320\265", nullptr));
        startButton->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\277\321\203\321\201\321\202\320\270\321\202\321\214 \320\276\320\261\321\200\320\260\320\261\320\276\321\202\320\272\321\203", nullptr));
        stopButton->setText(QCoreApplication::translate("MainWindow", "\320\236\321\201\321\202\320\260\320\275\320\276\320\262\320\270\321\202\321\214", nullptr));
        groupBox_6->setTitle(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\260\321\202\321\203\321\201 \320\270 \320\277\321\200\320\276\320\263\321\200\320\265\321\201\321\201", nullptr));
        progressBar->setFormat(QCoreApplication::translate("MainWindow", "%p%", nullptr));
        currentFileLabel->setText(QCoreApplication::translate("MainWindow", "\320\242\320\265\320\272\321\203\321\211\320\270\320\271 \321\204\320\260\320\271\320\273: -", nullptr));
        statusLabel->setText(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\260\321\202\321\203\321\201: \320\223\320\276\321\202\320\276\320\262", nullptr));
        logTextEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\233\320\276\320\263 \321\200\320\260\320\261\320\276\321\202\321\213 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\321\213...", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
