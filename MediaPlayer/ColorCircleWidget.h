#ifndef COLORCIRCLEWIDGET_H
#define COLORCIRCLEWIDGET_H

#include <QWidget>
#include <QGradient>
#include <QPointF>

class ColorCircleWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ColorCircleWidget(QWidget *parent = nullptr);
    ~ColorCircleWidget();

    void setMouthExpression(qreal expression);
    void setGradient(const QGradient &gradient);
    void updatePupilPosition(const QPointF& mousePos);
    void resetPupilPosition();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QGradient m_gradient;
    qreal m_mouthExpression;
    int mouthWidth;
    int mouthHeight;
    int originalMouthWidth;
    bool isFirstOpen = true;
    QPointF leftEyeCenter;
    QPointF rightEyeCenter;
    QPointF leftPupilPos;
    QPointF rightPupilPos;
    int eyeRadius;
};

#endif // COLORCIRCLEWIDGET_H
