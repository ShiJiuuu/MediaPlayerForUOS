#include "mainwindow.h"
#include "ElaDockWidget.h"
#include "ElaMenu.h"
#include "ElaMenuBar.h"
#include <QVBoxLayout>
#include <QFileDialog>
#include "T_BottomWidget.h"
#include <QDebug>
#include "ElaMessageBar.h"
#include "ExitConfirmDialog.h"
#include <QResizeEvent>
#include "T_BottomWidget.h"
#include <QEnterEvent>
#include <QTimer>
MainWindow::MainWindow(QWidget *parent)
    : ElaWindow(parent)
{
    model = new T_TableViewModel(this);  // 初始化模型指针
    initWindow();
    initEdgeLayout();
    initContent();
    // 拦截默认关闭事件
    _closeDialog = new ExitConfirmDialog(this);
    _closeDialog->setFixedSize(400,300);
    connect(_closeDialog, &ExitConfirmDialog::rightButtonClicked, this, &MainWindow::closeWindow);
    this->setIsDefaultClosed(false);
    connect(this, &MainWindow::closeButtonClicked, this, [=]() {
        _closeDialog->exec();
    });
    lastVolume = _bottomWidget->mediaPlayer->audioOutput()->volume()*100;//初始化静音前音量
    // 确保 _bottomWidget 已经初始化后再进行信号连接
    if (_bottomWidget && _homePage) {
        connect(_homePage, &T_Home::tableDoubleClicked, _bottomWidget, &T_BottomWidget::playMusicAtIndex);
        connect(_bottomWidget, &T_BottomWidget::selectTableIndex, _homePage, &T_Home::selectTableRow);
        connect(_bottomWidget, &T_BottomWidget::volumeButtonHovered, this, &MainWindow::showVolumeWidgetAbove);
        connect(_bottomWidget, &T_BottomWidget::volumeButtonExited, this, &MainWindow::hideVolumeWidgetAbove);
        connect(_bottomWidget, &T_BottomWidget::volumeButtonClicked, this, &MainWindow::onVolumeButtonClicked);
    }
    if (_bottomWidget){
        // 连接 QMediaPlayer 的信号
        connect(_bottomWidget->mediaPlayer, &QMediaPlayer::positionChanged, this, &MainWindow::updateProgress);
        connect(_bottomWidget->mediaPlayer, &QMediaPlayer::durationChanged, this, &MainWindow::setProgressRange);
    }
    hideTimer = new QTimer(this);
    hideTimer->setSingleShot(true);
}

MainWindow::~MainWindow()
{
}

void MainWindow::initEdgeLayout()
{
    // 菜单栏
    ElaMenuBar* menuBar = new ElaMenuBar(this);
    menuBar->setFixedHeight(30);
    menuBar->setMinimumWidth(500);
    QWidget* customWidget = new QWidget(this);
    QVBoxLayout* customLayout = new QVBoxLayout(customWidget);
    customLayout->setContentsMargins(0, 0, 0, 0);
    customLayout->addWidget(menuBar);
    customLayout->addStretch();
    this->setCustomWidget(ElaAppBarType::MiddleArea, customWidget);
    this->setCustomWidgetMaximumWidth(700);

    ElaMenu* fileImportButton = menuBar->addMenu(ElaIconType::FileImport, "导入文件");
    // 直接在 addElaIconAction 调用处进行信号连接
    connect(fileImportButton->addElaIconAction(ElaIconType::FileAudio, "导入音频"), &QAction::triggered, this, &MainWindow::onImportAudioClicked);
    fileImportButton->setMenuItemHeight(27);

    ElaDockWidget* bottomDockWidget = new ElaDockWidget(" ", this);
    // 正确初始化 _bottomWidget
    _bottomWidget = new T_BottomWidget(this);
    bottomDockWidget->setWidget(_bottomWidget);
    bottomDockWidget->setFeatures(QDockWidget::NoDockWidgetFeatures); // 停靠窗口不可移动
    bottomDockWidget->setTitleBarWidget(new QWidget()); // 不要标题栏

    bottomDockWidget->setFixedHeight(100); // 最大高度
    bottomDockWidget->titleBarWidget()->hasHeightForWidth();
    this->addDockWidget(Qt::BottomDockWidgetArea, bottomDockWidget);
    resizeDocks({bottomDockWidget}, {200}, Qt::Horizontal);

    // 将模型设置给 T_BottomWidget
    _bottomWidget->setModel(model);
}

void MainWindow::initWindow()
{
    setWindowIcon(QIcon(":/Resource/Image/shiliu.jpg"));
    setWindowTitle("音乐播放器");
    setUserInfoCardVisible(false);
    setNavigationBarDisplayMode(ElaNavigationType::Compact);
}

void MainWindow::initContent()
{
    _homePage = new T_Home(this);

    // 将模型传递给 T_Home
    if (_homePage) {
        _homePage->setTableModel(model);
    }

    addPageNode("HOME", _homePage, ElaIconType::Music);

    progressSliderWidget = new QWidget(this);
    progressSliderWidget->setStyleSheet("background-color:transparent;"
                            "border: 1px solid transparent;");


    progressSlider = new ElaSlider(this);

    progressSlider->setRange(0, 100);
    progressSlider->setValue(0);
    progressSlider->setFixedHeight(25);

    QHBoxLayout* sliderLayout = new QHBoxLayout();
    sliderLayout->setContentsMargins(0,0,0,0);
    sliderLayout->addWidget(progressSlider);
    progressSliderWidget->setLayout(sliderLayout);


    // 在滑动条交互开始时设置标志
    connect(progressSlider, &QSlider::sliderPressed, this, [this]() {
        userInteracting = true;
        // 获取当前音量
        curVolume = _bottomWidget->mediaPlayer->audioOutput()->volume();
        // 暂时将音量调为 0
        _bottomWidget->mediaPlayer->audioOutput()->setVolume(0);
    });

    // 在交互结束时释放标志并设置位置
    connect(progressSlider, &QSlider::sliderReleased, this,[this]() {
        _bottomWidget-> mediaPlayer->setPosition(progressSlider->value());
        userInteracting = false;
        _bottomWidget->mediaPlayer->audioOutput()->setVolume(curVolume);
    });

    // 创建 volumeWidgetAbove
    volumeWidgetAbove = new QWidget(this);

    volumeWidgetAbove->setProperty("class", "volumeWidget");
    volumeWidgetAbove->setStyleSheet(".volumeWidget {"
                                     "background-color:rgba(255, 255, 255,70);"
                                     "border: 1px solid #a3a3a3;"
                                     "border-radius: 25px;"
                                     "}");
    volumeWidgetAbove->installEventFilter(this);
    volumeWidgetAbove->hide();
    // 直接创建垂直方向的 ElaSlider
    volumeSlider = new ElaSlider(Qt::Vertical, volumeWidgetAbove);
    // 创建垂直布局，并设置布局属性
    QVBoxLayout* layout = new QVBoxLayout(volumeWidgetAbove);
    // 将滑动条添加到布局中，并使其水平居中
    layout->addWidget(volumeSlider, 0, Qt::AlignHCenter);
    // 创建一个用于显示信息的 ElaText
    volumeLabel = new ElaText("30%", volumeWidgetAbove);
    volumeLabel->setTextPixelSize(12);
    // 设置标签的对齐方式，使其水平居中
    volumeLabel->setAlignment(Qt::AlignHCenter);
    volumeSlider->setRange(0,100);
    volumeSlider->setSliderPosition(30);
    // 将标签添加到布局中
    layout->addWidget(volumeLabel);
    // 去除布局的边距
    layout->setContentsMargins(5, 10, 5, 10);
    connect(volumeSlider, &QSlider::valueChanged, this, &MainWindow::setVolume);

}
void MainWindow::setVolume(int volume)
{

    // 设置 label 的值
    volumeLabel->setText(QString::number(volume) + "%");

    // 获取 T_BottomWidget 中的音频输出对象
    QAudioOutput* audioOutput = _bottomWidget->mediaPlayer->audioOutput();
    if (audioOutput) {
        // 设置音量
        audioOutput->setVolume(volume / 100.0);
    }
    if(volume == 0){
        _bottomWidget->volumeButton->setAwesome(ElaIconType::VolumeXmark);
    }
    else if(volume<=34){
        _bottomWidget->volumeButton->setAwesome(ElaIconType::VolumeLow);
    }
    else if(volume<=67){
        _bottomWidget->volumeButton->setAwesome(ElaIconType::Volume);
    }
    else{
        _bottomWidget->volumeButton->setAwesome(ElaIconType::VolumeHigh);
    }
}


void MainWindow::onImportAudioClicked()
{
    QString defaultPath = "D:/zc/音乐";  // 这里可根据需求修改默认路径
    // 打开文件夹选择对话框，并传入默认路径
    QString path = QFileDialog::getExistingDirectory(this, "选择音频文件夹", defaultPath);
    if (!path.isEmpty()) {
        // 显示正在加载的消息栏
        ElaMessageBar::information(ElaMessageBarType::Top, "正在加载", "正在加载音频文件，请稍候...", 2000, this);
        model->loadMusicFiles(path);
        // 确保视图知道模型已经更新
        _homePage->refreshTableView();
        qDebug("已加载");
        // 隐藏正在加载的消息栏（可以通过其他方式实现隐藏，这里简单假设重新显示一个新的消息覆盖）
        ElaMessageBar::success(ElaMessageBarType::Top, "加载完成", "音频文件已成功加载。", 3000, this);
    }
}
void MainWindow::resizeEvent(QResizeEvent *event){
    int x = this->width() - volumeWidgetAbove->width()-70;
    int y = this->height() - volumeWidgetAbove->height()-42;
    volumeWidgetAbove->setGeometry(x,y,50,160);
    volumeWidgetAbove->hide();
    progressSliderWidget->setGeometry(-2,y+90,x+125,25);
    progressSliderWidget->show();
}
void MainWindow::showVolumeWidgetAbove(){

    volumeWidgetAbove->show();
}
void MainWindow::hideVolumeWidgetAbove(){
    qDebug() << "exit";
    // 取消已有的计时器
    if (hideTimer->isActive()) {
        hideTimer->stop();
    }

    // 启动新的计时器
    hideTimer->start(100);
    connect(hideTimer, &QTimer::timeout, [this]() {
        if (!hasHovered) {
            volumeWidgetAbove->hide();
        }
        // 断开连接以避免重复触发
        disconnect(hideTimer, &QTimer::timeout, nullptr, nullptr);
    });

}

void MainWindow::onVolumeButtonClicked(){

    if (_bottomWidget->mediaPlayer->audioOutput()->volume()!=0){
        lastVolume = _bottomWidget->mediaPlayer->audioOutput()->volume()*100;
        setVolume(0);
        volumeSlider->setSliderPosition(0);
    }
    else{
        qDebug()<<lastVolume;
        setVolume(lastVolume);
        volumeSlider->setSliderPosition(lastVolume);
    }

}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (volumeWidgetAbove->isVisible()) {
        // 获取音量条的矩形区域
        QRect volumeSliderRect = volumeWidgetAbove->geometry();
        // 获取点击位置
        QPoint clickPos = event->pos();
        // 判断点击位置是否在音量条区域内
        if (!volumeSliderRect.contains(clickPos)) {
            volumeWidgetAbove->setVisible(false);
        }
    }
}

void MainWindow::updateProgress(qint64 position) // 进度条自动更新
{
    if (!userInteracting) { // 确保用户没有操作
        progressSlider->setValue(position);
        _bottomWidget->curTimeLabel->setText(_bottomWidget->getTime(position));
    }
}

void MainWindow::setProgressRange(qint64 duration) // 初始化进度条
{
    progressSlider->setRange(0, duration);
    _bottomWidget->durTimeLabel->setText('/'+_bottomWidget->getTime(duration));
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == volumeWidgetAbove) {
        if (event->type() == QEvent::Enter) {
            hasHovered = true;
            qDebug()<<"enter";
        }
        if (event->type() == QEvent::Leave) {
            hasHovered = false;
            hideVolumeWidgetAbove();
            return true;
        }
    }
    return QWidget::eventFilter(watched, event);
}
