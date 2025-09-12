/********************************************************************************
** Form generated from reading UI file 'shortcutkeyedititem.ui'
**
** Created by: Qt User Interface Compiler version 6.2.4
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SHORTCUTKEYEDITITEM_H
#define UI_SHORTCUTKEYEDITITEM_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QKeySequenceEdit>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ShortcutKeyEditItem
{
public:
    QHBoxLayout *horizontalLayout;
    QLabel *shortcutNameLabel;
    QSpacerItem *horizontalSpacer;
    QKeySequenceEdit *keySequenceEdit;
    QPushButton *resetButton;
    QPushButton *clearButton;

    void setupUi(QWidget *ShortcutKeyEditItem)
    {
        if (ShortcutKeyEditItem->objectName().isEmpty())
            ShortcutKeyEditItem->setObjectName(QString::fromUtf8("ShortcutKeyEditItem"));
        ShortcutKeyEditItem->resize(458, 45);
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(ShortcutKeyEditItem->sizePolicy().hasHeightForWidth());
        ShortcutKeyEditItem->setSizePolicy(sizePolicy);
        horizontalLayout = new QHBoxLayout(ShortcutKeyEditItem);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        shortcutNameLabel = new QLabel(ShortcutKeyEditItem);
        shortcutNameLabel->setObjectName(QString::fromUtf8("shortcutNameLabel"));
        shortcutNameLabel->setTextFormat(Qt::TextFormat::RichText);

        horizontalLayout->addWidget(shortcutNameLabel);

        horizontalSpacer = new QSpacerItem(87, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        keySequenceEdit = new QKeySequenceEdit(ShortcutKeyEditItem);
        keySequenceEdit->setObjectName(QString::fromUtf8("keySequenceEdit"));

        horizontalLayout->addWidget(keySequenceEdit);

        resetButton = new QPushButton(ShortcutKeyEditItem);
        resetButton->setObjectName(QString::fromUtf8("resetButton"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(resetButton->sizePolicy().hasHeightForWidth());
        resetButton->setSizePolicy(sizePolicy1);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/images/refresh.svg"), QSize(), QIcon::Normal, QIcon::Off);
        resetButton->setIcon(icon);

        horizontalLayout->addWidget(resetButton);

        clearButton = new QPushButton(ShortcutKeyEditItem);
        clearButton->setObjectName(QString::fromUtf8("clearButton"));
        sizePolicy1.setHeightForWidth(clearButton->sizePolicy().hasHeightForWidth());
        clearButton->setSizePolicy(sizePolicy1);
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/images/edit_clear.svg"), QSize(), QIcon::Normal, QIcon::Off);
        clearButton->setIcon(icon1);

        horizontalLayout->addWidget(clearButton);


        retranslateUi(ShortcutKeyEditItem);

        QMetaObject::connectSlotsByName(ShortcutKeyEditItem);
    } // setupUi

    void retranslateUi(QWidget *ShortcutKeyEditItem)
    {
        ShortcutKeyEditItem->setWindowTitle(QCoreApplication::translate("ShortcutKeyEditItem", "Form", nullptr));
        shortcutNameLabel->setText(QCoreApplication::translate("ShortcutKeyEditItem", "ShortcutName", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ShortcutKeyEditItem: public Ui_ShortcutKeyEditItem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SHORTCUTKEYEDITITEM_H
