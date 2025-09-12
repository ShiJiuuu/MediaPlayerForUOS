/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.2.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionOpen_File;
    QAction *actionPlay;
    QAction *actionStop;
    QAction *actionPrevious;
    QAction *actionNext;
    QAction *actionIncreace_Volume;
    QAction *actionDecrease_Volume;
    QAction *actionMute;
    QAction *actionHelp;
    QAction *actionAbout;
    QAction *actionPreference;
    QAction *actionFullscreen;
    QAction *actionPlaylist;
    QAction *actionLoopStatus;
    QAction *actionRandom;
    QAction *actionBackward;
    QAction *actionForward;
    QAction *actionFeeling;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QMenuBar *menubar;
    QMenu *menu;
    QMenu *menu_2;
    QMenu *menuAudio_Track;
    QMenu *menuAudio_Device;
    QMenu *menu_3;
    QMenu *menuVideo_Track;
    QMenu *menu_4;
    QMenu *menuPlayBack;
    QMenu *menuSubtitle;
    QMenu *menuSubtitle_Track;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(800, 560);
        MainWindow->setMinimumSize(QSize(700, 500));
        MainWindow->setBaseSize(QSize(800, 520));
        MainWindow->setMouseTracking(false);
        actionOpen_File = new QAction(MainWindow);
        actionOpen_File->setObjectName(QString::fromUtf8("actionOpen_File"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/images/file_folder.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionOpen_File->setIcon(icon);
        actionPlay = new QAction(MainWindow);
        actionPlay->setObjectName(QString::fromUtf8("actionPlay"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/images/play.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionPlay->setIcon(icon1);
        actionStop = new QAction(MainWindow);
        actionStop->setObjectName(QString::fromUtf8("actionStop"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/images/pause.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionStop->setIcon(icon2);
        actionPrevious = new QAction(MainWindow);
        actionPrevious->setObjectName(QString::fromUtf8("actionPrevious"));
        QIcon icon3(QIcon::fromTheme(QString::fromUtf8("QIcon::ThemeIcon::MediaSkipBackward")));
        actionPrevious->setIcon(icon3);
        actionNext = new QAction(MainWindow);
        actionNext->setObjectName(QString::fromUtf8("actionNext"));
        QIcon icon4(QIcon::fromTheme(QString::fromUtf8("QIcon::ThemeIcon::MediaSkipForward")));
        actionNext->setIcon(icon4);
        actionIncreace_Volume = new QAction(MainWindow);
        actionIncreace_Volume->setObjectName(QString::fromUtf8("actionIncreace_Volume"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/images/sound_3.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionIncreace_Volume->setIcon(icon5);
        actionDecrease_Volume = new QAction(MainWindow);
        actionDecrease_Volume->setObjectName(QString::fromUtf8("actionDecrease_Volume"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/images/sound_1.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionDecrease_Volume->setIcon(icon6);
        actionMute = new QAction(MainWindow);
        actionMute->setObjectName(QString::fromUtf8("actionMute"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/images/sound_mute.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionMute->setIcon(icon7);
        actionHelp = new QAction(MainWindow);
        actionHelp->setObjectName(QString::fromUtf8("actionHelp"));
        QIcon icon8(QIcon::fromTheme(QString::fromUtf8("QIcon::ThemeIcon::HelpFaq")));
        actionHelp->setIcon(icon8);
        actionAbout = new QAction(MainWindow);
        actionAbout->setObjectName(QString::fromUtf8("actionAbout"));
        QIcon icon9(QIcon::fromTheme(QString::fromUtf8("QIcon::ThemeIcon::HelpAbout")));
        actionAbout->setIcon(icon9);
        actionPreference = new QAction(MainWindow);
        actionPreference->setObjectName(QString::fromUtf8("actionPreference"));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/images/setting.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionPreference->setIcon(icon10);
        actionFullscreen = new QAction(MainWindow);
        actionFullscreen->setObjectName(QString::fromUtf8("actionFullscreen"));
        actionPlaylist = new QAction(MainWindow);
        actionPlaylist->setObjectName(QString::fromUtf8("actionPlaylist"));
        QIcon icon11;
        icon11.addFile(QString::fromUtf8(":/images/playlist.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionPlaylist->setIcon(icon11);
        actionLoopStatus = new QAction(MainWindow);
        actionLoopStatus->setObjectName(QString::fromUtf8("actionLoopStatus"));
        QIcon icon12;
        icon12.addFile(QString::fromUtf8(":/images/repeat.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionLoopStatus->setIcon(icon12);
        actionRandom = new QAction(MainWindow);
        actionRandom->setObjectName(QString::fromUtf8("actionRandom"));
        QIcon icon13;
        icon13.addFile(QString::fromUtf8(":/images/shuffle.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionRandom->setIcon(icon13);
        actionBackward = new QAction(MainWindow);
        actionBackward->setObjectName(QString::fromUtf8("actionBackward"));
        QIcon icon14;
        icon14.addFile(QString::fromUtf8(":/images/rewind.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionBackward->setIcon(icon14);
        actionForward = new QAction(MainWindow);
        actionForward->setObjectName(QString::fromUtf8("actionForward"));
        QIcon icon15;
        icon15.addFile(QString::fromUtf8(":/images/forward.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionForward->setIcon(icon15);
        actionFeeling = new QAction(MainWindow);
        actionFeeling->setObjectName(QString::fromUtf8("actionFeeling"));
        QIcon icon16;
        icon16.addFile(QString::fromUtf8(":/images/robot.svg"), QSize(), QIcon::Normal, QIcon::Off);
        actionFeeling->setIcon(icon16);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));

        verticalLayout_2->addLayout(verticalLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 25));
        menu = new QMenu(menubar);
        menu->setObjectName(QString::fromUtf8("menu"));
        menu_2 = new QMenu(menubar);
        menu_2->setObjectName(QString::fromUtf8("menu_2"));
        menuAudio_Track = new QMenu(menu_2);
        menuAudio_Track->setObjectName(QString::fromUtf8("menuAudio_Track"));
        menuAudio_Device = new QMenu(menu_2);
        menuAudio_Device->setObjectName(QString::fromUtf8("menuAudio_Device"));
        menu_3 = new QMenu(menubar);
        menu_3->setObjectName(QString::fromUtf8("menu_3"));
        menuVideo_Track = new QMenu(menu_3);
        menuVideo_Track->setObjectName(QString::fromUtf8("menuVideo_Track"));
        menu_4 = new QMenu(menubar);
        menu_4->setObjectName(QString::fromUtf8("menu_4"));
        menuPlayBack = new QMenu(menubar);
        menuPlayBack->setObjectName(QString::fromUtf8("menuPlayBack"));
        menuSubtitle = new QMenu(menubar);
        menuSubtitle->setObjectName(QString::fromUtf8("menuSubtitle"));
        menuSubtitle_Track = new QMenu(menuSubtitle);
        menuSubtitle_Track->setObjectName(QString::fromUtf8("menuSubtitle_Track"));
        MainWindow->setMenuBar(menubar);

        menubar->addAction(menu->menuAction());
        menubar->addAction(menuPlayBack->menuAction());
        menubar->addAction(menu_2->menuAction());
        menubar->addAction(menu_3->menuAction());
        menubar->addAction(menuSubtitle->menuAction());
        menubar->addAction(menu_4->menuAction());
        menu->addAction(actionOpen_File);
        menu_2->addAction(menuAudio_Track->menuAction());
        menu_2->addAction(menuAudio_Device->menuAction());
        menu_2->addSeparator();
        menu_2->addSeparator();
        menu_2->addAction(actionIncreace_Volume);
        menu_2->addAction(actionDecrease_Volume);
        menu_2->addAction(actionMute);
        menu_3->addAction(menuVideo_Track->menuAction());
        menu_3->addAction(actionFullscreen);
        menu_4->addAction(actionPreference);
        menu_4->addAction(actionFeeling);
        menuPlayBack->addAction(actionPlay);
        menuPlayBack->addAction(actionStop);
        menuPlayBack->addAction(actionPrevious);
        menuPlayBack->addAction(actionNext);
        menuPlayBack->addAction(actionBackward);
        menuPlayBack->addAction(actionForward);
        menuPlayBack->addSeparator();
        menuPlayBack->addAction(actionPlaylist);
        menuPlayBack->addAction(actionLoopStatus);
        menuPlayBack->addAction(actionRandom);
        menuSubtitle->addAction(menuSubtitle_Track->menuAction());

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\346\222\255\346\224\276\345\231\250", nullptr));
        actionOpen_File->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\346\226\207\344\273\266...", nullptr));
        actionPlay->setText(QCoreApplication::translate("MainWindow", "\346\222\255\346\224\276", nullptr));
        actionStop->setText(QCoreApplication::translate("MainWindow", "\345\201\234\346\255\242", nullptr));
        actionPrevious->setText(QCoreApplication::translate("MainWindow", "\344\270\212\344\270\200\351\246\226", nullptr));
        actionNext->setText(QCoreApplication::translate("MainWindow", "\344\270\213\344\270\200\351\246\226", nullptr));
        actionIncreace_Volume->setText(QCoreApplication::translate("MainWindow", "\345\242\236\345\212\240\351\237\263\351\207\217", nullptr));
        actionDecrease_Volume->setText(QCoreApplication::translate("MainWindow", "\345\207\217\345\260\217\351\237\263\351\207\217", nullptr));
        actionMute->setText(QCoreApplication::translate("MainWindow", "\351\235\231\351\237\263", nullptr));
        actionHelp->setText(QCoreApplication::translate("MainWindow", "\345\270\256\345\212\251", nullptr));
        actionAbout->setText(QCoreApplication::translate("MainWindow", "\345\205\263\344\272\216", nullptr));
        actionPreference->setText(QCoreApplication::translate("MainWindow", "\350\256\276\347\275\256", nullptr));
        actionFullscreen->setText(QCoreApplication::translate("MainWindow", "\345\205\250\345\261\217", nullptr));
        actionPlaylist->setText(QCoreApplication::translate("MainWindow", "\346\222\255\346\224\276\345\210\227\350\241\250", nullptr));
        actionLoopStatus->setText(QCoreApplication::translate("MainWindow", "\345\276\252\347\216\257", nullptr));
        actionRandom->setText(QCoreApplication::translate("MainWindow", "\351\232\217\346\234\272", nullptr));
        actionBackward->setText(QCoreApplication::translate("MainWindow", "\345\220\216\350\277\233", nullptr));
        actionForward->setText(QCoreApplication::translate("MainWindow", "\345\211\215\350\277\233", nullptr));
        actionFeeling->setText(QCoreApplication::translate("MainWindow", "\345\206\205\345\256\271\346\204\237\347\237\245", nullptr));
        menu->setTitle(QCoreApplication::translate("MainWindow", "\346\226\207\344\273\266", nullptr));
        menu_2->setTitle(QCoreApplication::translate("MainWindow", "\351\237\263\351\242\221", nullptr));
        menuAudio_Track->setTitle(QCoreApplication::translate("MainWindow", "\350\275\250\351\201\223", nullptr));
        menuAudio_Device->setTitle(QCoreApplication::translate("MainWindow", "\350\256\276\345\244\207", nullptr));
        menu_3->setTitle(QCoreApplication::translate("MainWindow", "\350\247\206\351\242\221", nullptr));
        menuVideo_Track->setTitle(QCoreApplication::translate("MainWindow", "\350\275\250\351\201\223", nullptr));
        menu_4->setTitle(QCoreApplication::translate("MainWindow", "\345\267\245\345\205\267", nullptr));
        menuPlayBack->setTitle(QCoreApplication::translate("MainWindow", "\351\237\263\350\275\250", nullptr));
        menuSubtitle->setTitle(QCoreApplication::translate("MainWindow", "\345\255\227\345\271\225", nullptr));
        menuSubtitle_Track->setTitle(QCoreApplication::translate("MainWindow", "\350\275\250\351\201\223", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
