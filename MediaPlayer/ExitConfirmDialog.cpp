#include "ExitConfirmDialog.h"
#include <QPalette>
#include <QSpacerItem>
#include <QLinearGradient>
#include <QDebug>
#include <QEasingCurve>
#include <QMouseEvent>

ExitConfirmDialog::ExitConfirmDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("确认退出");

    // 创建提示信息标签
    messageLabel = new QLabel("确定要退出应用程序吗？", this);
    messageLabel->setAlignment(Qt::AlignHCenter);
    QFont font = messageLabel->font();
    font.setPointSize(18);
    messageLabel->setFont(font);
    messageLabel->setAttribute(Qt::WA_TransparentForMouseEvents); // 设置鼠标穿透

    // 创建按钮
    rightButton = new QPushButton("确认退出", this);
    cancelButton = new QPushButton("取消", this);

    // 连接按钮点击信号到相应槽函数
    connect(rightButton, &QPushButton::clicked, this, &ExitConfirmDialog::onRightButtonClicked);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);

    // 创建圆形部件
    circleWidget = new ColorCircleWidget(this);
    circleWidget->setFixedSize(150, 150);
    circleWidget->setAttribute(Qt::WA_TransparentForMouseEvents); // 设置鼠标穿透

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(messageLabel, 0, Qt::AlignTop | Qt::AlignHCenter);

    // 创建圆形布局
    QVBoxLayout *circleLayout = new QVBoxLayout;
    circleLayout->addStretch();
    circleLayout->addWidget(circleWidget, 0, Qt::AlignHCenter);
    circleLayout->addStretch();
    mainLayout->addLayout(circleLayout);

    // 创建按钮布局
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(rightButton);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);

    // 设置鼠标跟踪
    setMouseTracking(true);
    rightButton->setMouseTracking(true);
    cancelButton->setMouseTracking(true);
    circleWidget->setMouseTracking(true);
}

ExitConfirmDialog::~ExitConfirmDialog()
{
    // 析构函数，这里没有动态分配的资源需要手动释放，Qt会自动处理
}

// 从渐变中获取指定位置的颜色
QColor ExitConfirmDialog::getColorFromGradient(const QLinearGradient& gradient, double position)
{
    position = qBound(0.0, position, 1.0);
    QGradientStops stops = gradient.stops();
    for (int i = 0; i < stops.size() - 1; ++i) {
        if (position >= stops[i].first && position < stops[i + 1].first) {
            double ratio = (position - stops[i].first) / (stops[i + 1].first - stops[i].first);
            QColor startColor = stops[i].second;
            QColor endColor = stops[i + 1].second;
            int red = static_cast<int>(startColor.red() + (endColor.red() - startColor.red()) * ratio);
            int green = static_cast<int>(startColor.green() + (endColor.green() - startColor.green()) * ratio);
            int blue = static_cast<int>(startColor.blue() + (endColor.blue() - startColor.blue()) * ratio);
            return QColor(red, green, blue);
        }
    }
    return stops.back().second;
}

// 鼠标移动事件处理
void ExitConfirmDialog::mouseMoveEvent(QMouseEvent *event)
{
    updateCircleGradientBasedOnMouse();
    QPointF localPos = circleWidget->mapFromGlobal(QCursor::pos());
    circleWidget->updatePupilPosition(localPos);
    QDialog::mouseMoveEvent(event);
}

// 鼠标进入事件处理
void ExitConfirmDialog::enterEvent(QEnterEvent *event)
{
    updateCircleGradientBasedOnMouse();
    QPointF localPos = circleWidget->mapFromGlobal(QCursor::pos());
    circleWidget->updatePupilPosition(localPos);
    QDialog::enterEvent(event);
}

// 鼠标离开事件处理
void ExitConfirmDialog::leaveEvent(QEvent *event)
{
    QLinearGradient yellowGradient(0, 0, 0, circleWidget->height());
    yellowGradient.setColorAt(0, QColor(243, 203, 130));
    yellowGradient.setColorAt(1, QColor(243, 203, 130));
    circleWidget->setGradient(yellowGradient);
    circleWidget->setMouthExpression(1);
    circleWidget->resetPupilPosition(); // 眼珠复原
    QDialog::leaveEvent(event);
}

// 根据鼠标位置更新圆形部件的渐变
void ExitConfirmDialog::updateCircleGradientBasedOnMouse()
{
    // 检查鼠标是否在对话框内，如果不在则直接返回
    if (!underMouse()) {
        return;
    }

    // 获取鼠标在对话框内的全局位置
    QPoint mousePos = mapFromGlobal(QCursor::pos());
    // 获取取消按钮的中心点位置
    QPoint cancelCenter = cancelButton->geometry().center();
    // 获取确认退出按钮的中心点位置
    QPoint rightCenter = rightButton->geometry().center();

    // 计算鼠标位置到取消按钮中心点的距离
    double distToCancel = QLineF(mousePos, cancelCenter).length();
    // 计算鼠标位置到确认退出按钮中心点的距离
    double distToRight = QLineF(mousePos, rightCenter).length();

    // 计算对话框对角线的长度，作为最大距离
    double maxDist = std::sqrt(std::pow(width(), 2) + std::pow(height(), 2));

    // 对鼠标到取消按钮的距离进行归一化处理，确保值在 0 到 1 之间
    double normalizedDistToCancel = qMin(distToCancel / maxDist, 1.0);
    // 对鼠标到确认退出按钮的距离进行归一化处理，确保值在 0 到 1 之间
    double normalizedDistToRight = qMin(distToRight / maxDist, 1.0);

    // 计算取消按钮的权重，距离越近权重越大
    double weightCancel = 0.70 - normalizedDistToCancel;
    // 计算确认退出按钮的权重，距离越近权重越大
    double weightRight = 0.70 - normalizedDistToRight;

    // 计算总权重
    double totalWeight = weightCancel + weightRight;
    // 如果总权重大于 0，则对两个按钮的权重进行归一化处理
    if (totalWeight > 0) {
        weightCancel /= totalWeight;
        weightRight /= totalWeight;
    }

    // 使用 InOutQuad 曲线对取消按钮的权重进行平滑处理
    QEasingCurve easing(QEasingCurve::InOutQuad);
    double smoothWeightCancel = easing.valueForProgress(weightCancel);

    // 根据平滑后的取消按钮权重设置圆形部件的嘴巴表情
    circleWidget->setMouthExpression(smoothWeightCancel);

    // 如果平滑后的取消按钮权重超过 0.8，则将圆形部件的渐变设置为纯黄色
    if (smoothWeightCancel > 0.80) {
        QLinearGradient yellowGradient(0, 0, 0, circleWidget->height());
        yellowGradient.setColorAt(0, QColor(243, 203, 130));
        yellowGradient.setColorAt(1, QColor(243, 203, 130));
        circleWidget->setGradient(yellowGradient);
        return;
    }

    // 创建一个绿黄渐变对象
    QLinearGradient greenYellowGradient(0, 0, 0, circleWidget->height());
    greenYellowGradient.setColorAt(0, QColor(118, 174, 141));
    greenYellowGradient.setColorAt(0.8, QColor(243, 203, 130));
    greenYellowGradient.setColorAt(1, QColor(243, 203, 130));

    // 创建一个混合渐变对象，用于存储最终的渐变
    QLinearGradient mixedGradient(0, 0, 0, circleWidget->height());
    // 遍历渐变的起始和结束位置（0 到 1）
    for (int y = 0; y <= 1; y += 1) {
        // 定义左侧颜色为黄色
        QColor leftColor = QColor(243, 203, 130);
        // 从绿黄渐变中获取指定位置的颜色
        QColor rightColor = getColorFromGradient(greenYellowGradient, y);
        // 根据平滑后的取消按钮权重对左右颜色进行混合
        QColor mixedColor(
            qBound(0, int(leftColor.red() * smoothWeightCancel + rightColor.red() * (1 - smoothWeightCancel)), 255),
            qBound(0, int(leftColor.green() * smoothWeightCancel + rightColor.green() * (1 - smoothWeightCancel)), 255),
            qBound(0, int(leftColor.blue() * smoothWeightCancel + rightColor.blue() * (1 - smoothWeightCancel)), 255)
            );
        // 将混合后的颜色设置到混合渐变对象的指定位置
        mixedGradient.setColorAt(y, mixedColor);
    }

    // 将最终的混合渐变设置到圆形部件上
    circleWidget->setGradient(mixedGradient);
}

// 确认退出按钮点击事件处理
void ExitConfirmDialog::onRightButtonClicked()
{
    emit rightButtonClicked();
    accept();
}
