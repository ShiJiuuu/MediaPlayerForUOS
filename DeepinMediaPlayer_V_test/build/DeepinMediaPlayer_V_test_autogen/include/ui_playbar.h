/********************************************************************************
** Form generated from reading UI file 'playbar.ui'
**
** Created by: Qt User Interface Compiler version 6.2.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYBAR_H
#define UI_PLAYBAR_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PlayBar
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout_3;
    QWidget *widget_3;
    QHBoxLayout *horizontalLayout_2;
    QLabel *playedProgressLabel;
    QSlider *progressSlider;
    QLabel *totalProgressLabel;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QPushButton *soundButton;
    QSlider *volumeSlider;
    QSpacerItem *horizontalSpacer;
    QPushButton *randomButton;
    QPushButton *prevButton;
    QPushButton *playButton;
    QPushButton *nextButton;
    QPushButton *repeatButton;
    QDoubleSpinBox *speedSpin;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *feelingButton;
    QPushButton *settingButton;
    QPushButton *playlistButton;

    void setupUi(QWidget *PlayBar)
    {
        if (PlayBar->objectName().isEmpty())
            PlayBar->setObjectName(QString::fromUtf8("PlayBar"));
        PlayBar->resize(647, 105);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(PlayBar->sizePolicy().hasHeightForWidth());
        PlayBar->setSizePolicy(sizePolicy);
        PlayBar->setMinimumSize(QSize(0, 105));
        PlayBar->setMaximumSize(QSize(16777215, 105));
        PlayBar->setWindowOpacity(0.800000000000000);
        verticalLayout = new QVBoxLayout(PlayBar);
        verticalLayout->setSpacing(2);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        widget_2 = new QWidget(PlayBar);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Minimum);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(widget_2->sizePolicy().hasHeightForWidth());
        widget_2->setSizePolicy(sizePolicy1);
        horizontalLayout_3 = new QHBoxLayout(widget_2);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        widget_3 = new QWidget(widget_2);
        widget_3->setObjectName(QString::fromUtf8("widget_3"));
        horizontalLayout_2 = new QHBoxLayout(widget_3);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);

        horizontalLayout_3->addWidget(widget_3);

        playedProgressLabel = new QLabel(widget_2);
        playedProgressLabel->setObjectName(QString::fromUtf8("playedProgressLabel"));
        QSizePolicy sizePolicy2(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(playedProgressLabel->sizePolicy().hasHeightForWidth());
        playedProgressLabel->setSizePolicy(sizePolicy2);
        playedProgressLabel->setTextFormat(Qt::TextFormat::PlainText);
        playedProgressLabel->setScaledContents(false);
        playedProgressLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);
        playedProgressLabel->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        horizontalLayout_3->addWidget(playedProgressLabel);

        progressSlider = new QSlider(widget_2);
        progressSlider->setObjectName(QString::fromUtf8("progressSlider"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Minimum);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(progressSlider->sizePolicy().hasHeightForWidth());
        progressSlider->setSizePolicy(sizePolicy3);
        progressSlider->setMouseTracking(true);
        progressSlider->setMinimum(0);
        progressSlider->setMaximum(0);
        progressSlider->setPageStep(10);
        progressSlider->setOrientation(Qt::Orientation::Horizontal);

        horizontalLayout_3->addWidget(progressSlider);

        totalProgressLabel = new QLabel(widget_2);
        totalProgressLabel->setObjectName(QString::fromUtf8("totalProgressLabel"));
        sizePolicy2.setHeightForWidth(totalProgressLabel->sizePolicy().hasHeightForWidth());
        totalProgressLabel->setSizePolicy(sizePolicy2);
        totalProgressLabel->setTextFormat(Qt::TextFormat::PlainText);
        totalProgressLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);
        totalProgressLabel->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);

        horizontalLayout_3->addWidget(totalProgressLabel);


        verticalLayout->addWidget(widget_2);

        widget = new QWidget(PlayBar);
        widget->setObjectName(QString::fromUtf8("widget"));
        sizePolicy1.setHeightForWidth(widget->sizePolicy().hasHeightForWidth());
        widget->setSizePolicy(sizePolicy1);
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        soundButton = new QPushButton(widget);
        soundButton->setObjectName(QString::fromUtf8("soundButton"));
        QSizePolicy sizePolicy4(QSizePolicy::Minimum, QSizePolicy::Fixed);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(soundButton->sizePolicy().hasHeightForWidth());
        soundButton->setSizePolicy(sizePolicy4);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/images/sound_2.svg"), QSize(), QIcon::Normal, QIcon::Off);
        soundButton->setIcon(icon);
        soundButton->setCheckable(true);

        horizontalLayout->addWidget(soundButton);

        volumeSlider = new QSlider(widget);
        volumeSlider->setObjectName(QString::fromUtf8("volumeSlider"));
        sizePolicy2.setHeightForWidth(volumeSlider->sizePolicy().hasHeightForWidth());
        volumeSlider->setSizePolicy(sizePolicy2);
        volumeSlider->setMinimumSize(QSize(40, 0));
        volumeSlider->setBaseSize(QSize(0, 0));
        volumeSlider->setMouseTracking(true);
        volumeSlider->setMaximum(100);
        volumeSlider->setSingleStep(1);
        volumeSlider->setPageStep(10);
        volumeSlider->setValue(33);
        volumeSlider->setOrientation(Qt::Orientation::Horizontal);

        horizontalLayout->addWidget(volumeSlider);

        horizontalSpacer = new QSpacerItem(30, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        randomButton = new QPushButton(widget);
        randomButton->setObjectName(QString::fromUtf8("randomButton"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/images/shuffle.svg"), QSize(), QIcon::Normal, QIcon::Off);
        randomButton->setIcon(icon1);
        randomButton->setCheckable(true);

        horizontalLayout->addWidget(randomButton);

        prevButton = new QPushButton(widget);
        prevButton->setObjectName(QString::fromUtf8("prevButton"));
        sizePolicy2.setHeightForWidth(prevButton->sizePolicy().hasHeightForWidth());
        prevButton->setSizePolicy(sizePolicy2);
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/images/rewind.svg"), QSize(), QIcon::Normal, QIcon::Off);
        prevButton->setIcon(icon2);

        horizontalLayout->addWidget(prevButton);

        playButton = new QPushButton(widget);
        playButton->setObjectName(QString::fromUtf8("playButton"));
        sizePolicy2.setHeightForWidth(playButton->sizePolicy().hasHeightForWidth());
        playButton->setSizePolicy(sizePolicy2);
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/images/play.svg"), QSize(), QIcon::Normal, QIcon::Off);
        playButton->setIcon(icon3);

        horizontalLayout->addWidget(playButton);

        nextButton = new QPushButton(widget);
        nextButton->setObjectName(QString::fromUtf8("nextButton"));
        sizePolicy2.setHeightForWidth(nextButton->sizePolicy().hasHeightForWidth());
        nextButton->setSizePolicy(sizePolicy2);
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/images/forward.svg"), QSize(), QIcon::Normal, QIcon::Off);
        nextButton->setIcon(icon4);

        horizontalLayout->addWidget(nextButton);

        repeatButton = new QPushButton(widget);
        repeatButton->setObjectName(QString::fromUtf8("repeatButton"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/images/repeat.svg"), QSize(), QIcon::Normal, QIcon::Off);
        repeatButton->setIcon(icon5);
        repeatButton->setCheckable(true);

        horizontalLayout->addWidget(repeatButton);

        speedSpin = new QDoubleSpinBox(widget);
        speedSpin->setObjectName(QString::fromUtf8("speedSpin"));
        speedSpin->setMinimumSize(QSize(0, 0));
        speedSpin->setMaximumSize(QSize(16777215, 16777215));
        speedSpin->setWrapping(false);
        speedSpin->setFrame(false);
        speedSpin->setAlignment(Qt::AlignmentFlag::AlignCenter);
        speedSpin->setReadOnly(false);
        speedSpin->setButtonSymbols(QAbstractSpinBox::ButtonSymbols::NoButtons);
        speedSpin->setKeyboardTracking(false);
        speedSpin->setDecimals(1);
        speedSpin->setMinimum(0.500000000000000);
        speedSpin->setMaximum(4.000000000000000);
        speedSpin->setSingleStep(0.500000000000000);

        horizontalLayout->addWidget(speedSpin);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        feelingButton = new QPushButton(widget);
        feelingButton->setObjectName(QString::fromUtf8("feelingButton"));
        sizePolicy2.setHeightForWidth(feelingButton->sizePolicy().hasHeightForWidth());
        feelingButton->setSizePolicy(sizePolicy2);
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/images/robot.svg"), QSize(), QIcon::Normal, QIcon::Off);
        feelingButton->setIcon(icon6);

        horizontalLayout->addWidget(feelingButton);

        settingButton = new QPushButton(widget);
        settingButton->setObjectName(QString::fromUtf8("settingButton"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/images/setting.svg"), QSize(), QIcon::Normal, QIcon::Off);
        settingButton->setIcon(icon7);
        settingButton->setCheckable(false);

        horizontalLayout->addWidget(settingButton);

        playlistButton = new QPushButton(widget);
        playlistButton->setObjectName(QString::fromUtf8("playlistButton"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/images/playlist.svg"), QSize(), QIcon::Normal, QIcon::Off);
        playlistButton->setIcon(icon8);
        playlistButton->setCheckable(true);

        horizontalLayout->addWidget(playlistButton);


        verticalLayout->addWidget(widget);


        retranslateUi(PlayBar);

        QMetaObject::connectSlotsByName(PlayBar);
    } // setupUi

    void retranslateUi(QWidget *PlayBar)
    {
        PlayBar->setWindowTitle(QCoreApplication::translate("PlayBar", "Form", nullptr));
        playedProgressLabel->setText(QCoreApplication::translate("PlayBar", "--:--:--", nullptr));
        totalProgressLabel->setText(QCoreApplication::translate("PlayBar", "--:--:--", nullptr));
        soundButton->setText(QString());
        randomButton->setText(QString());
        prevButton->setText(QString());
        playButton->setText(QString());
        nextButton->setText(QString());
        repeatButton->setText(QString());
        speedSpin->setSuffix(QCoreApplication::translate("PlayBar", "x", nullptr));
        feelingButton->setText(QString());
        settingButton->setText(QString());
        playlistButton->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class PlayBar: public Ui_PlayBar {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYBAR_H
