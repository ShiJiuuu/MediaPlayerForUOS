/********************************************************************************
** Form generated from reading UI file 'setting.ui'
**
** Created by: Qt User Interface Compiler version 6.2.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SETTING_H
#define UI_SETTING_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Setting
{
public:
    QHBoxLayout *horizontalLayout;
    QTabWidget *tabWidget;
    QWidget *shortcut;
    QVBoxLayout *verticalLayout;
    QVBoxLayout *verticalLayout_2;
    QWidget *theme;
    QVBoxLayout *verticalLayout_3;
    QWidget *widget;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QSpacerItem *horizontalSpacer;
    QSlider *themeSlider;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *Setting)
    {
        if (Setting->objectName().isEmpty())
            Setting->setObjectName(QString::fromUtf8("Setting"));
        Setting->resize(570, 600);
        Setting->setMinimumSize(QSize(570, 600));
        Setting->setMaximumSize(QSize(570, 600));
        horizontalLayout = new QHBoxLayout(Setting);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        tabWidget = new QTabWidget(Setting);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setEnabled(true);
        shortcut = new QWidget();
        shortcut->setObjectName(QString::fromUtf8("shortcut"));
        verticalLayout = new QVBoxLayout(shortcut);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));

        verticalLayout->addLayout(verticalLayout_2);

        tabWidget->addTab(shortcut, QString());
        theme = new QWidget();
        theme->setObjectName(QString::fromUtf8("theme"));
        verticalLayout_3 = new QVBoxLayout(theme);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        widget = new QWidget(theme);
        widget->setObjectName(QString::fromUtf8("widget"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(widget->sizePolicy().hasHeightForWidth());
        widget->setSizePolicy(sizePolicy);
        horizontalLayout_2 = new QHBoxLayout(widget);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_2->addWidget(label);

        horizontalSpacer = new QSpacerItem(241, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        themeSlider = new QSlider(widget);
        themeSlider->setObjectName(QString::fromUtf8("themeSlider"));
        sizePolicy.setHeightForWidth(themeSlider->sizePolicy().hasHeightForWidth());
        themeSlider->setSizePolicy(sizePolicy);
        themeSlider->setMaximum(2);
        themeSlider->setPageStep(1);
        themeSlider->setOrientation(Qt::Orientation::Horizontal);

        horizontalLayout_2->addWidget(themeSlider);


        verticalLayout_3->addWidget(widget);

        verticalSpacer = new QSpacerItem(20, 499, QSizePolicy::Expanding, QSizePolicy::Minimum);

        verticalLayout_3->addItem(verticalSpacer);

        tabWidget->addTab(theme, QString());

        horizontalLayout->addWidget(tabWidget);


        retranslateUi(Setting);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(Setting);
    } // setupUi

    void retranslateUi(QWidget *Setting)
    {
        Setting->setWindowTitle(QCoreApplication::translate("Setting", "\350\256\276\347\275\256", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(shortcut), QCoreApplication::translate("Setting", "\345\277\253\346\215\267\351\224\256", nullptr));
        label->setText(QCoreApplication::translate("Setting", "\350\211\262\350\260\203", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(theme), QCoreApplication::translate("Setting", "\344\270\273\351\242\230", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Setting: public Ui_Setting {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SETTING_H
