#include "T_BottomWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QFontMetrics>
#include <QEnterEvent>
#include "ElaText.h"
#include "ElaIconButton.h"
#include "ElaImageCard.h"

    T_BottomWidget::T_BottomWidget(QWidget* parent)
    : QWidget{parent}
{
    mediaPlayer = new QMediaPlayer(this);
    // 设置音频输出
    QAudioOutput *audioOutput = new QAudioOutput(this);
    mediaPlayer->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.3);



    //歌曲封面
    songImage = new ElaImageCard(this);
    songImage->setFixedSize(60,60);
    songImage->setIsPreserveAspectCrop(false);
    songImage->setCardImage(QImage(":/Resource/Image/DefaultIcon.jpg"));

    // 歌曲信息
    QVBoxLayout* songInfoLayout = new QVBoxLayout();
    songNameLabel = new ElaText("歌曲名");
    artistLabel = new ElaText("");

    songInfoLayout->addWidget(songNameLabel);
    songInfoLayout->addWidget(artistLabel);
    songInfoLayout->setContentsMargins(20,0,0,0);
    // 创建一个 QWidget 来包含 songInfoLayout
    QWidget* songInfoWidget = new QWidget(this);
    songInfoWidget->setLayout(songInfoLayout);
    // 设置固定宽度，可根据实际情况调整
    songInfoWidget->setFixedWidth(200);


    // 播放按钮，切歌按钮
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setContentsMargins(0, 5, 0, 5); // 设置按钮布局的边距
    forwardButton = new ElaIconButton(ElaIconType::ForwardStep, 30, this);
    playButton = new ElaIconButton(ElaIconType::CirclePlay, 40, this);
    backwardButton = new ElaIconButton(ElaIconType::BackwardStep, 30, this);
    playButton->setFixedSize(40, 40);
    forwardButton->setFixedSize(40, 40);
    backwardButton->setFixedSize(40, 40);
    playButton->setBorderRadius(20);
    forwardButton->setBorderRadius(20);
    backwardButton->setBorderRadius(20);
    buttonLayout->addStretch();
    buttonLayout->addWidget(backwardButton);
    buttonLayout->addWidget(playButton);
    buttonLayout->addWidget(forwardButton);
    buttonLayout->addStretch();
    buttonLayout->setSpacing(20);

    connect(playButton, &ElaIconButton::clicked, this, &T_BottomWidget::onPlayButtonClicked);
    connect(forwardButton, &ElaIconButton::clicked, this, &T_BottomWidget::onForwardButtonClicked);
    connect(backwardButton, &ElaIconButton::clicked, this, &T_BottomWidget::onBackwardButtonClicked);


    connect(mediaPlayer, &QMediaPlayer::mediaStatusChanged, this, &T_BottomWidget::autoNextSong);

    // 时间标签
    curTimeLabel = new ElaText("00:00");
    durTimeLabel = new ElaText("/00:00");
    curTimeLabel->setTextPixelSize(15);
    durTimeLabel->setTextPixelSize(15);



    QHBoxLayout* timeLabelLayout = new QHBoxLayout();
    timeLabelLayout->addStretch();
    timeLabelLayout->addWidget(curTimeLabel);
    timeLabelLayout->addWidget(durTimeLabel);
    timeLabelLayout->setSpacing(1);
    // 将滑动条和按钮布局放在一个垂直布局中
    QVBoxLayout* controlsLayout = new QVBoxLayout();
    controlsLayout->addLayout(buttonLayout);


    //音量按钮，播放模式按钮
    QHBoxLayout* funcBtnLayout = new QHBoxLayout();
    volumeButton = new ElaIconButton(ElaIconType::VolumeLow, 20, this);
    playModeButton = new ElaIconButton(ElaIconType::ArrowsRepeat, 20, this);
    volumeButton->setFixedSize(30,30);
    playModeButton->setFixedSize(30,30);
    volumeButton->setBorderRadius(15);
    playModeButton->setBorderRadius(15);
    funcBtnLayout->addLayout(timeLabelLayout);
    funcBtnLayout->addWidget(volumeButton);
    funcBtnLayout->addWidget(playModeButton);
    funcBtnLayout->setSpacing(30);
    funcBtnLayout->setContentsMargins(0,45,10,0);

    connect(volumeButton, &ElaIconButton::clicked, this, &T_BottomWidget::onVolumeButtonClicked);
    volumeButton->installEventFilter(this);
    // 创建一个水平布局，将歌曲信息和控制布局放入其中
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->addWidget(songImage);
    mainLayout->addWidget(songInfoWidget);
    mainLayout->addStretch();
    mainLayout->addLayout(controlsLayout);
    mainLayout->addStretch();
    mainLayout->addLayout(funcBtnLayout);

}

T_BottomWidget::~T_BottomWidget()
{

}

void T_BottomWidget::setModel(T_TableViewModel* model)
{
    _model = model;
}

void T_BottomWidget::playMusicAtIndex(const QModelIndex& index)
{
    if (!index.isValid() || !_model)
        return;
    currentIndex = index.row();
    playMusic();
}

void T_BottomWidget::playMusic()
{
    if (!_model || currentIndex < 0) {
        return;
    }
    QString filePath = _model->getFilePath(currentIndex);
    if (filePath.isEmpty())
        return;
    mediaPlayer->setSource(QUrl::fromLocalFile(filePath));
    mediaPlayer->play();
    playButton->setAwesome(ElaIconType::CirclePause);
    _model->setPlayingRow(currentIndex);
    setSongInfoLabel();

}

void T_BottomWidget::pauseMusic()
{
    if (mediaPlayer->playbackState() == QMediaPlayer::PlayingState) {
        mediaPlayer->pause();
        playButton->setAwesome(ElaIconType::CirclePlay);
    }
}

void T_BottomWidget::onPlayButtonClicked()
{
    if (mediaPlayer->playbackState() == QMediaPlayer::PlayingState) {
        pauseMusic();
    } else if (mediaPlayer->playbackState() == QMediaPlayer::PausedState) {
        // 如果是暂停状态，继续播放
        mediaPlayer->play();
        playButton->setAwesome(ElaIconType::CirclePause);
    } else if (mediaPlayer->playbackState() == QMediaPlayer::StoppedState) {
        if (currentIndex < 0 && _model && _model->rowCount() > 0) {
            // 如果没有正在播放的歌曲，从第一首开始播放
            currentIndex = 0;
        }
        playMusic();
        emit selectTableIndex(currentIndex);
    }
}

void T_BottomWidget::onForwardButtonClicked()
{
    qDebug() << "下一首";
    if (_model && _model->rowCount() > 0) {
        currentIndex = (currentIndex + 1) % _model->rowCount();
        playMusic();
        emit selectTableIndex(currentIndex);
    }
}

void T_BottomWidget::onBackwardButtonClicked()
{
    qDebug() << "上一首";
    if (_model && _model->rowCount() > 0) {
        currentIndex = (currentIndex - 1 + _model->rowCount()) % _model->rowCount();
        playMusic();
        emit selectTableIndex(currentIndex);
    }
}


void T_BottomWidget::onVolumeButtonClicked()
{
    emit volumeButtonClicked();
}
bool T_BottomWidget::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == volumeButton) {
        if (event->type() == QEvent::Enter) {
            // 鼠标进入按钮区域，触发相应操作
            emit volumeButtonHovered();
            return true; // 表示事件已被处理
        }
        if (event->type() == QEvent::Leave) {
            // 鼠标进入按钮区域，触发相应操作
            emit volumeButtonExited();
            return true; // 表示事件已被处理
        }
    }
    return QWidget::eventFilter(watched, event);
}


QString T_BottomWidget::getTime(qint64 duration)
{
    // 计算小时、分钟和秒
    int hh = duration / 1000 / 3600;
    int mm = duration / 1000 % 3600 / 60;
    int ss = duration / 1000 % 60;

    QString durTime;
    if (hh > 0) {
        // 如果小时大于 0，则显示小时部分
        durTime = QString("%1:%2:%3")
                      .arg(hh, 1, 10, QChar('0'))
                      .arg(mm, 2, 10, QChar('0'))
                      .arg(ss, 2, 10, QChar('0'));
    } else {
        // 如果小时等于 0，则只显示分钟和秒部分
        durTime = QString("%1:%2")
                      .arg(mm, 2, 10, QChar('0'))
                      .arg(ss, 2, 10, QChar('0'));
    }
    return durTime;
}



void T_BottomWidget::autoNextSong()
{
    if (mediaPlayer->playbackState() != QMediaPlayer::StoppedState || mediaPlayer->duration() == 0) {
        // 如果不是停止播放状态或者音乐长度还未加载，就退出
        return;
    }

    if (_model && _model->rowCount() > 0) {
        currentIndex = (currentIndex + 1) % _model->rowCount();
        playMusic();
        emit selectTableIndex(currentIndex);

    }
}



void T_BottomWidget::setSongInfoLabel() {
    const int SONG_NAME_MIN_FONT_SIZE = 15;
    const int SONG_NAME_INITIAL_FONT_SIZE = 25; // 歌曲名初始字体大小设置为 25
    const int ARTIST_NAME_MIN_FONT_SIZE = 8;
    const int ARTIST_NAME_INITIAL_FONT_SIZE = 14; // 歌手名初始字体大小设置为 14
    // 更新封面图片
    QIcon albumCover = _model->getAlbumCover(currentIndex);
    if (!albumCover.isNull()) {
        QPixmap pixmap = albumCover.pixmap(songImage->size());
        songImage->setCardImage(pixmap.toImage());
        songImage->update();
    }

    // 获取当前播放歌曲的歌名和歌手名列表
    QStringList songInfoList = _model->getSongInfo(currentIndex);
    QString curSongName = songInfoList[0].trimmed();
    QString curArtistName = songInfoList[1].trimmed();


    // 处理歌曲名标签
    {
        QFont songNameFont = songNameLabel->font();
        songNameFont.setPointSize(SONG_NAME_INITIAL_FONT_SIZE); // 设置歌曲名初始字体大小
        // 设置字体加粗
        songNameFont.setBold(true);

        int songNameLabelWidth = songNameLabel->width();
        int songNameMaxWidth = songNameLabelWidth - 10;

        // 尝试不同的字体大小，直到达到最小字体大小或文本能完整显示
        while (true) {
            QFontMetrics songNameFm(songNameFont);
            int textWidth = songNameFm.horizontalAdvance(curSongName);
            if (textWidth <= songNameMaxWidth || songNameFont.pointSize() <= SONG_NAME_MIN_FONT_SIZE) {
                break;
            }
            songNameFont.setPointSize(songNameFont.pointSize() - 1); // 减小歌曲名字体大小
        }

        // 如果文本还是超出宽度，添加省略号
        QFontMetrics finalSongNameFm(songNameFont);
        QString elidedSongName = finalSongNameFm.elidedText(curSongName, Qt::ElideRight, songNameMaxWidth);
        songNameLabel->setFont(songNameFont);
        songNameLabel->setText(elidedSongName);
    }

    // 处理歌手名标签
    {
        QFont artistNameFont = artistLabel->font();
        artistNameFont.setPointSize(ARTIST_NAME_INITIAL_FONT_SIZE); // 设置歌手名初始字体大小
        int artistNameLabelWidth = artistLabel->width();
        int artistNameMaxWidth = artistNameLabelWidth - 10;

        // 尝试不同的字体大小，直到达到最小字体大小或文本能完整显示
        while (true) {
            QFontMetrics artistNameFm(artistNameFont);
            int textWidth = artistNameFm.horizontalAdvance(curArtistName);
            if (textWidth <= artistNameMaxWidth || artistNameFont.pointSize() <= ARTIST_NAME_MIN_FONT_SIZE) {
                break;
            }
            artistNameFont.setPointSize(artistNameFont.pointSize() - 1); // 减小歌手名字体大小
        }

        // 如果文本还是超出宽度，添加省略号
        QFontMetrics finalArtistNameFm(artistNameFont);
        QString elidedArtistName = finalArtistNameFm.elidedText(curArtistName, Qt::ElideRight, artistNameMaxWidth);
        artistLabel->setFont(artistNameFont);
        artistLabel->setText(elidedArtistName);
    }
}


