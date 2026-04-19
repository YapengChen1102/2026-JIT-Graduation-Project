/********************************************************************************
** Form generated from reading UI file 'integrated_mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_INTEGRATED_MAINWINDOW_H
#define UI_INTEGRATED_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QGroupBox *cameraGroup;
    QVBoxLayout *verticalLayout_2;
    QWidget *cameraWidget;
    QHBoxLayout *cameraControlLayout;
    QPushButton *startCameraButton;
    QPushButton *stopCameraButton;
    QSpacerItem *horizontalSpacer;
    QGroupBox *weightGroup;
    QVBoxLayout *verticalLayout_3;
    QLabel *weightLabel;
    QHBoxLayout *weightControlLayout;
    QPushButton *weightButton;
    QSpacerItem *horizontalSpacer_2;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(800, 1000);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        cameraGroup = new QGroupBox(centralwidget);
        cameraGroup->setObjectName(QString::fromUtf8("cameraGroup"));
        verticalLayout_2 = new QVBoxLayout(cameraGroup);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        cameraWidget = new QWidget(cameraGroup);
        cameraWidget->setObjectName(QString::fromUtf8("cameraWidget"));
        cameraWidget->setEnabled(false);
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(cameraWidget->sizePolicy().hasHeightForWidth());
        cameraWidget->setSizePolicy(sizePolicy);
        cameraWidget->setSizeIncrement(QSize(640, 480));

        verticalLayout_2->addWidget(cameraWidget);

        cameraControlLayout = new QHBoxLayout();
        cameraControlLayout->setObjectName(QString::fromUtf8("cameraControlLayout"));
        startCameraButton = new QPushButton(cameraGroup);
        startCameraButton->setObjectName(QString::fromUtf8("startCameraButton"));

        cameraControlLayout->addWidget(startCameraButton);

        stopCameraButton = new QPushButton(cameraGroup);
        stopCameraButton->setObjectName(QString::fromUtf8("stopCameraButton"));

        cameraControlLayout->addWidget(stopCameraButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        cameraControlLayout->addItem(horizontalSpacer);


        verticalLayout_2->addLayout(cameraControlLayout);


        verticalLayout->addWidget(cameraGroup);

        weightGroup = new QGroupBox(centralwidget);
        weightGroup->setObjectName(QString::fromUtf8("weightGroup"));
        verticalLayout_3 = new QVBoxLayout(weightGroup);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        weightLabel = new QLabel(weightGroup);
        weightLabel->setObjectName(QString::fromUtf8("weightLabel"));
        QFont font;
        font.setPointSize(24);
        font.setBold(true);
        weightLabel->setFont(font);
        weightLabel->setFrameShape(QFrame::Box);
        weightLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_3->addWidget(weightLabel);

        weightControlLayout = new QHBoxLayout();
        weightControlLayout->setObjectName(QString::fromUtf8("weightControlLayout"));
        weightButton = new QPushButton(weightGroup);
        weightButton->setObjectName(QString::fromUtf8("weightButton"));

        weightControlLayout->addWidget(weightButton);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        weightControlLayout->addItem(horizontalSpacer_2);


        verticalLayout_3->addLayout(weightControlLayout);


        verticalLayout->addWidget(weightGroup);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 23));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Integrated Camera and Weight Display", nullptr));
        cameraGroup->setTitle(QCoreApplication::translate("MainWindow", "Camera Display", nullptr));
        startCameraButton->setText(QCoreApplication::translate("MainWindow", "Start Camera", nullptr));
        stopCameraButton->setText(QCoreApplication::translate("MainWindow", "Stop Camera", nullptr));
        weightGroup->setTitle(QCoreApplication::translate("MainWindow", "Weight Display", nullptr));
        weightLabel->setText(QCoreApplication::translate("MainWindow", "0.00 Kg", nullptr));
        weightButton->setText(QCoreApplication::translate("MainWindow", "Measure Weight", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_INTEGRATED_MAINWINDOW_H
