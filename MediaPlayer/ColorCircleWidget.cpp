#include "ColorCircleWidget.h"
#include <QPainter>

// 构造函数，初始化 ColorCircleWidget 对象
ColorCircleWidget::ColorCircleWidget(QWidget *parent) : QWidget(parent),
    // 初始化嘴巴表情，范围在 0 到 1 之间
    m_mouthExpression(0),
    // 初始化嘴巴宽度
    mouthWidth(0),
    // 初始化嘴巴高度
    mouthHeight(0),
    // 初始化嘴巴原始宽度
    originalMouthWidth(0)
{
    // 创建一个线性渐变对象，渐变方向从顶部到底部
    QLinearGradient gradient(0, 0, 0, height());
    // 设置渐变起始颜色
    gradient.setColorAt(0, QColor(243, 203, 130));
    // 设置渐变结束颜色
    gradient.setColorAt(1, QColor(243, 203, 130));
    // 将渐变对象赋值给成员变量 m_gradient
    m_gradient = gradient;

    // 开启鼠标跟踪功能，以便能够接收鼠标移动事件
    setMouseTracking(true);
}

// 析构函数，由于没有动态分配的资源，这里为空
ColorCircleWidget::~ColorCircleWidget()
{
}

// 设置嘴巴表情的函数
void ColorCircleWidget::setMouthExpression(qreal expression)
{
    // 检查传入的表情值是否与当前表情值不同
    if (m_mouthExpression != expression) {
        // 将表情值限制在 0 到 1 的范围内
        m_mouthExpression = qBound(0.0, expression, 1.0);
        // 如果原始嘴巴宽度还未初始化，则将当前嘴巴宽度赋值给原始嘴巴宽度
        if (originalMouthWidth == 0) {
            originalMouthWidth = mouthWidth;
        }
        // 根据表情值计算新的嘴巴宽度
        mouthWidth = static_cast<int>(originalMouthWidth * (1 - 0.5 * m_mouthExpression));
        // 触发重绘事件，更新界面显示
        update();
    }
}

// 设置渐变的函数
void ColorCircleWidget::setGradient(const QGradient &gradient)
{
    // 检查传入的渐变对象是否与当前渐变对象不同
    if (m_gradient != gradient) {
        // 将传入的渐变对象赋值给成员变量 m_gradient
        m_gradient = gradient;
        // 触发重绘事件，更新界面显示
        update();
    }
}



// 更新眼珠位置的函数，根据鼠标位置计算眼珠的偏移量
void ColorCircleWidget::updatePupilPosition(const QPointF& mousePos)
{
    // 获取窗口宽度和高度中的较小值，作为圆形的边长
    int side = qMin(width(), height());
    // 计算眼睛半径，为边长的 1/8
    eyeRadius = side / 8;
    // 计算眼睛的垂直位置，为边长的 1/3
    int eyeY = side / 3;
    // 计算左眼的水平位置
    int leftEyeX = side / 3 - eyeRadius;
    // 计算右眼的水平位置
    int rightEyeX = 2 * side / 3 - eyeRadius;

    // 计算左眼的中心点位置
    leftEyeCenter = QPointF(leftEyeX + eyeRadius + (width() - side) / 2, eyeY + eyeRadius + (height() - side) / 2);
    // 计算右眼的中心点位置
    rightEyeCenter = QPointF(rightEyeX + eyeRadius + (width() - side) / 2, eyeY + eyeRadius + (height() - side) / 2);

    // 计算鼠标位置相对于左眼中心点的偏移量
    QPointF leftOffset = mousePos - leftEyeCenter;
    // 计算鼠标位置相对于右眼中心点的偏移量
    QPointF rightOffset = mousePos - rightEyeCenter;

    // 计算左眼偏移量的长度
    double leftLength = std::sqrt(leftOffset.x() * leftOffset.x() + leftOffset.y() * leftOffset.y());
    // 计算右眼偏移量的长度
    double rightLength = std::sqrt(rightOffset.x() * rightOffset.x() + rightOffset.y() * rightOffset.y());

    // 定义左眼偏移量的最大长度
    double leftMaxLength = eyeRadius / 2;
    // 定义右眼偏移量的最大长度
    double rightMaxLength = eyeRadius / 2;

    // 如果左眼偏移量的长度超过最大长度，则对偏移量进行缩放
    if (leftLength > leftMaxLength) {
        leftOffset *= leftMaxLength / leftLength;
    }
    // 如果右眼偏移量的长度超过最大长度，则对偏移量进行缩放
    if (rightLength > rightMaxLength) {
        rightOffset *= rightMaxLength / rightLength;
    }

    // 计算左眼眼珠的最终位置
    leftPupilPos = leftEyeCenter + leftOffset;
    // 计算右眼眼珠的最终位置
    rightPupilPos = rightEyeCenter + rightOffset;

    // 触发重绘事件，更新界面显示
    update();
}

// 重置眼珠位置的函数，将眼珠位置恢复到初始状态
void ColorCircleWidget::resetPupilPosition()
{
    // 获取窗口宽度和高度中的较小值，作为圆形的边长
    int side = qMin(width(), height());
    // 计算眼睛半径，为边长的 1/8
    eyeRadius = side / 8;
    // 计算眼睛的垂直位置，为边长的 1/3
    int eyeY = side / 3;
    // 计算左眼的水平位置
    int leftEyeX = side / 3 - eyeRadius;
    // 计算右眼的水平位置
    int rightEyeX = 2 * side / 3 - eyeRadius;

    // 计算左眼的中心点位置
    leftEyeCenter = QPointF(leftEyeX + eyeRadius + (width() - side) / 2, eyeY + eyeRadius + (height() - side) / 2);
    // 计算右眼的中心点位置
    rightEyeCenter = QPointF(rightEyeX + eyeRadius + (width() - side) / 2, eyeY + eyeRadius + (height() - side) / 2);

    // 将左眼眼珠位置重置为左眼中心点位置
    leftPupilPos = leftEyeCenter;
    // 将右眼眼珠位置重置为右眼中心点位置
    rightPupilPos = rightEyeCenter;

    // 触发重绘事件，更新界面显示
    update();
}

// 绘制事件处理函数，当需要重绘界面时调用
void ColorCircleWidget::paintEvent(QPaintEvent *event)
{
    // 忽略事件参数，因为在本函数中不需要使用
    Q_UNUSED(event);
    // 创建一个 QPainter 对象，用于绘制图形
    QPainter painter(this);
    // 开启抗锯齿功能，使绘制的图形更加平滑
    painter.setRenderHint(QPainter::Antialiasing);

    // 获取窗口宽度和高度中的较小值，作为圆形的边长
    int side = qMin(width(), height());
    // 计算圆形的绘制区域
    QRectF rect((width() - side) / 2, (height() - side) / 2, side, side);

    // 创建一个画刷对象，使用当前的渐变填充
    QBrush brush(m_gradient);
    // 设置画刷
    painter.setBrush(brush);
    // 不使用画笔，即绘制的图形没有边框
    painter.setPen(Qt::NoPen);
    // 绘制圆形
    painter.drawEllipse(rect);

    // 创建一个画笔对象，设置颜色和宽度
    QPen pen(QColor(233, 200, 127), 1);
    // 设置画笔
    painter.setPen(pen);
    // 不使用画刷，即绘制的图形没有填充颜色
    painter.setBrush(Qt::NoBrush);
    // 绘制圆形的边框
    painter.drawEllipse(rect.adjusted(0.5, 0.5, -0.5, -0.5));

    // 计算眼睛半径，为边长的 1/8
    eyeRadius = side / 8;
    // 计算眼睛的垂直位置，为边长的 1/3
    int eyeY = side / 3;
    // 计算左眼的水平位置
    int leftEyeX = side / 3 - eyeRadius;
    // 计算右眼的水平位置
    int rightEyeX = 2 * side / 3 - eyeRadius;
    // 如果原始嘴巴宽度还未初始化，则将嘴巴宽度初始化为边长的 1/3，并将其赋值给原始嘴巴宽度
    if (originalMouthWidth == 0) {
        mouthWidth = side / 3;
        originalMouthWidth = mouthWidth;
    }
    // 计算嘴巴的高度，为边长的 1/10
    mouthHeight = side / 10;
    // 计算嘴巴的垂直位置，为边长的 2/3
    int mouthY = 2 * side / 3;
    // 计算嘴巴的水平位置
    int mouthX = side / 2 - mouthWidth / 2;

    // 设置画刷为白色，用于绘制眼睛的白色部分
    painter.setBrush(Qt::white);
    // 不使用画笔，即绘制的图形没有边框
    painter.setPen(Qt::NoPen);
    // 计算左眼的绘制区域
    QRectF leftEyeRect(leftEyeX + (width() - side) / 2, eyeY + (height() - side) / 2, 2 * eyeRadius, 2 * eyeRadius);
    // 绘制左眼的白色部分
    painter.drawEllipse(leftEyeRect);
    // 设置画刷为黑色，用于绘制左眼的眼珠
    painter.setBrush(Qt::black);
    // 如果左眼眼珠位置为空，则将其初始化为左眼中心点位置
    if (leftPupilPos.isNull()) {
        leftPupilPos = QPointF(leftEyeX + eyeRadius + (width() - side) / 2, eyeY + eyeRadius + (height() - side) / 2);
    }
    // 计算左眼眼珠的绘制区域
    QRectF leftPupilRect(leftPupilPos.x() - eyeRadius / 2, leftPupilPos.y() - eyeRadius / 2, eyeRadius, eyeRadius);
    // 绘制左眼的眼珠
    painter.drawEllipse(leftPupilRect);

    // 设置画刷为白色，用于绘制右眼的白色部分
    painter.setBrush(Qt::white);
    // 不使用画笔，即绘制的图形没有边框
    painter.setPen(Qt::NoPen);
    // 计算右眼的绘制区域
    QRectF rightEyeRect(rightEyeX + (width() - side) / 2, eyeY + (height() - side) / 2, 2 * eyeRadius, 2 * eyeRadius);
    // 绘制右眼的白色部分
    painter.drawEllipse(rightEyeRect);
    // 设置画刷为黑色，用于绘制右眼的眼珠
    painter.setBrush(Qt::black);
    // 如果右眼眼珠位置为空，则将其初始化为右眼中心点位置
    if (rightPupilPos.isNull()) {
        rightPupilPos = QPointF(rightEyeX + eyeRadius + (width() - side) / 2, eyeY + eyeRadius + (height() - side) / 2);
    }
    // 计算右眼眼珠的绘制区域
    QRectF rightPupilRect(rightPupilPos.x() - eyeRadius / 2, rightPupilPos.y() - eyeRadius / 2, eyeRadius, eyeRadius);
    // 绘制右眼的眼珠
    painter.drawEllipse(rightPupilRect);

    // 创建一个画笔对象，设置颜色和宽度，用于绘制嘴巴
    QPen mouthPen(QColor(203, 79, 79), 2);
    // 设置画笔
    painter.setPen(mouthPen);
    // 设置画刷为红色，用于填充嘴巴
    painter.setBrush(QColor(254, 100, 100));
    // 计算嘴巴的绘制区域
    QRectF mouthRect(mouthX + (width() - side) / 2, mouthY + (height() - side) / 2, mouthWidth, mouthHeight);
    // 绘制带有圆角的矩形作为嘴巴
    painter.drawRoundedRect(mouthRect, 7, 7);

    // 如果是第一次打开，则设置嘴巴表情为 1，并将标志位设置为 false
    if (isFirstOpen) {
        setMouthExpression(1);
        isFirstOpen = false;
    }
}
