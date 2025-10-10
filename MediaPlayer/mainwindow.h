#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "ElaWindow.h"  // 假设 ElaWindow 是基类的头文件
#include "T_TableViewModel.h"
#include "T_Home.h"
#include "T_BottomWidget.h"  // 包含 T_BottomWidget 的头文件
#include "ElaSlider.h"
class ExitConfirmDialog;
class T_Volume;

class MainWindow : public ElaWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    bool eventFilter(QObject *watched, QEvent *event) override;
private:
    void initWindow();
    void initEdgeLayout();
    void initContent();
    void setVolume(int volume);
    T_Home* _homePage;
    T_TableViewModel* model;
    T_BottomWidget* _bottomWidget;
    ExitConfirmDialog* _closeDialog{nullptr};
    T_Volume* _volumeWidget{nullptr};
    QWidget* volumeWidgetAbove;
    QWidget* progressSliderWidget;
    ElaSlider* volumeSlider;
    ElaText* volumeLabel;
    ElaSlider* progressSlider;
    bool userInteracting = false;
    bool hasHovered = false;//鼠标是否悬停在音量滑动条上
    double curVolume;//滑动条滑动之前的音量
    double lastVolume;//静音之前的音量
    void updateProgress(qint64 position);

    void setProgressRange(qint64 duration);
    QTimer* hideTimer;
protected:
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
private slots:
    void onImportAudioClicked();
    void showVolumeWidgetAbove();
    void hideVolumeWidgetAbove();
    void onVolumeButtonClicked();
};

#endif // MAINWINDOW_H
