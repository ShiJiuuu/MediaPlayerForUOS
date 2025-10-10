#ifndef EXITCONFIRMDIALOG_H
#define EXITCONFIRMDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "ColorCircleWidget.h"

class ExitConfirmDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ExitConfirmDialog(QWidget *parent = nullptr);
    ~ExitConfirmDialog();

signals:
    void rightButtonClicked();

protected:
    void mouseMoveEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private slots:
    void onRightButtonClicked();

private:
    QLabel *messageLabel;
    QPushButton *rightButton;
    QPushButton *cancelButton;
    ColorCircleWidget *circleWidget;
    void updateCircleGradientBasedOnMouse();

    QColor getColorFromGradient(const QLinearGradient& gradient, double position);
};

#endif // EXITCONFIRMDIALOG_H
