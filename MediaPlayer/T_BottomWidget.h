#ifndef T_BOTTOMWIDGET_H
#define T_BOTTOMWIDGET_H
#include "ElaIconButton.h"
#include <QWidget>
#include <QMediaPlayer>
#include "ElaText.h"

#include "T_TableViewModel.h"
#include "ElaImageCard.h"
class T_BottomWidget:public QWidget
{
    Q_OBJECT
public:
    explicit T_BottomWidget(QWidget* parent = nullptr);
    ~T_BottomWidget();
    // 设置数据模型
    void setModel(T_TableViewModel* model);
    // 播放指定索引的音乐
    void playMusicAtIndex(const QModelIndex& index);
    bool eventFilter(QObject *watched, QEvent *event) override;
    ElaIconButton* volumeButton;
    ElaIconButton* getVolumeButton() const;
    QWidget* volumeWidgetAbove;
    QMediaPlayer* mediaPlayer;
    ElaText* curTimeLabel;
    ElaText* durTimeLabel;
    QString getTime(qint64 duration);
private slots:
    void onPlayButtonClicked();
    void onForwardButtonClicked();
    void onBackwardButtonClicked();
    void onVolumeButtonClicked();

private:
    void playMusic();
    void pauseMusic();
    void updatePlayButtonIcon();

    void setSongInfoLabel();
    void autoNextSong();

    ElaText* songNameLabel;
    ElaText* artistLabel;


    ElaIconButton* playButton;
    ElaIconButton* forwardButton;
    ElaIconButton* backwardButton;

    ElaIconButton* playModeButton;

    T_TableViewModel* _model = nullptr;
    ElaImageCard* songImage;
    int currentIndex = -1;


signals:
    void selectTableIndex(int index);
    void volumeButtonClicked();
    void volumeButtonExited();
    void volumeButtonHovered();
};


#endif // T_BOTTOMWIDGET_H

