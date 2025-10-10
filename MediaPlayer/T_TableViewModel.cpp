#include "T_TableViewModel.h"
#include <QIcon>
#include <QDir>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMediaMetaData>
#include <QCoreApplication>
#include <QStringList>
#include <QIcon>

T_TableViewModel::T_TableViewModel(QObject* parent)
    : QAbstractTableModel{parent}
{
    // 设置表头，添加序号列
    _header << "#"
            << "预览"
            << "歌名"
            << "歌手"
            << "专辑"
            << "时长";
}

T_TableViewModel::~T_TableViewModel()
{
}

// 返回模型的行数
int T_TableViewModel::rowCount(const QModelIndex& parent) const
{
    return _dataList.size();
}

// 返回模型的列数，增加 1 以包含序号列
int T_TableViewModel::columnCount(const QModelIndex& parent) const
{
    return _header.count();
}

// 根据指定的模型索引 index 和角色 role 返回相应的数据
// 模型索引 index 包含了行和列的信息，角色 role 定义了数据的用途（如显示文本、设置图标等）
QVariant T_TableViewModel::data(const QModelIndex& index, int role) const
{
    // 检查索引是否有效以及是否越界
    if (!index.isValid() || index.row() >= _dataList.size())
        return QVariant();

    if (role == Qt::DisplayRole)
    {
        if (index.column() == 0)
        {
            if(index.row() == _currentPlayingRow){
                return QChar(0xeae4);
            }
            // 序号列，显示行号加 1
            return QString::number(index.row() + 1);
        }
        else if (index.column() == 1)
        {
            // 预览列不显示文本，所以返回一个空的 QVariant 对象
            return QVariant();
        }
        else
        {
            // 对于其他列，在数据前添加两个空格
            QString data = _dataList[index.row()][index.column() - 2];
            return "  " + data;
        }
    }
    else if (role == Qt::DecorationRole && index.column() == 1)
    {
        // Qt::DecorationRole 表示用于装饰视图项的数据，通常是图标
        // 仅当列索引为 1（预览列）时，返回对应的图标
        return _iconList[index.row()];
    }
    else if (role == Qt::DecorationPropertyRole)
    {
        // Qt::DecorationPropertyRole 表示装饰属性，这里设置为居中对齐
        // 通常用于设置图标或其他装饰元素的对齐方式
        return Qt::AlignCenter;
    }
    else if (role == Qt::TextAlignmentRole)
    {
        // Qt::TextAlignmentRole 表示文本对齐方式
        // 将所有列的文本内容设置为垂直对齐
        return Qt::AlignVCenter;
    }
    // 如果角色不属于上述任何一种情况，返回一个空的 QVariant 对象
    return QVariant();
}

// 返回表头数据
QVariant T_TableViewModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
    {
        return "  "+_header[section];
    }
    else if (orientation == Qt::Horizontal && role == Qt::TextAlignmentRole)
    {
        return Qt::AlignLeft;

    }
    return QAbstractTableModel::headerData(section, orientation, role);
}

// 加载指定路径下的音乐文件
void T_TableViewModel::loadMusicFiles(const QString& path)
{
    QDir musicDir(path);
    QStringList filters;
    filters << "*.mp3" << "*.wav" << "*.ogg" << "*.m4a" << "*.flac" << "*.aac" << "*.wma";
    QFileInfoList fileList = musicDir.entryInfoList(filters, QDir::Files);

    int newRowCount = 0;
    QList<int> newRows;
    QList<QString> newFilePaths;

    QMediaPlayer player;
    QAudioOutput audioOutput;
    player.setAudioOutput(&audioOutput);

    // 预加载默认封面
    QPixmap defaultPixmap(":/Resource/Image/DefaultIcon.jpg");
    defaultPixmap = defaultPixmap.scaled(200, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    for (const QFileInfo& fileInfo : fileList) {
        QString filePath = fileInfo.absoluteFilePath();
        if (_filePaths.contains(filePath)) {
            continue; // 如果文件已经存在于列表中，跳过该文件
        }

        newFilePaths.append(filePath);
        player.setSource(QUrl::fromLocalFile(filePath));

        // 等待元数据加载
        QEventLoop loop;
        QObject::connect(&player, &QMediaPlayer::mediaStatusChanged, &loop, [&](QMediaPlayer::MediaStatus status) {
            if (status == QMediaPlayer::LoadedMedia || status == QMediaPlayer::InvalidMedia) {
                loop.quit();
            }
        });
        loop.exec();

        // 获取元数据
        QMediaMetaData metaData = player.metaData();

        // 提取封面
        QImage coverImage = metaData.value(QMediaMetaData::ThumbnailImage).value<QImage>();
        QPixmap coverPixmap;
        if (!coverImage.isNull()) {
            coverPixmap = QPixmap::fromImage(coverImage);
            // 缩放封面
            coverPixmap = coverPixmap.scaled(200, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        } else {
            coverPixmap = defaultPixmap;
        }

        // 处理其他元数据
        QString title = metaData.value(QMediaMetaData::Title).toString();
        if (title.isEmpty()) title = fileInfo.baseName();

        QString artist = metaData.value(QMediaMetaData::ContributingArtist).toString();
        if (artist.isEmpty()) artist = "未知";

        QString album = metaData.value(QMediaMetaData::AlbumTitle).toString();
        if (album.isEmpty()) album = "未知";

        qint64 duration = player.duration();
        QString durationStr = QString("%1:%2")
                                  .arg(duration / 60000, 2, 10, QChar('0'))
                                  .arg((duration % 60000) / 1000, 2, 10, QChar('0'));

        _dataList.append({title, artist, album, durationStr});
        _iconList.append(QIcon(coverPixmap));
        newRowCount++;
        newRows.append(_filePaths.size());
        _filePaths.append(filePath);
    }

    if (newRowCount > 0) {
        int startRow = _dataList.size() - newRowCount;
        beginInsertRows(QModelIndex(), startRow, startRow + newRowCount - 1);
        endInsertRows();
    }
}

QString T_TableViewModel::getFilePath(int row) const
{
    if (row >= 0 && row < _filePaths.size())
        return _filePaths.at(row);
    return QString();
}

QStringList T_TableViewModel::getSongInfo(int row) const
{
    QStringList songInfoList;
    if (row >= 0 && row < _dataList.size())
    {
        // 歌名在第 0 列，歌手名在第 1 列
        songInfoList << _dataList[row][0]; // 添加歌名
        songInfoList << _dataList[row][1]; // 添加歌手名
    }
    return songInfoList;
}

QIcon T_TableViewModel::getAlbumCover(int row) const
{
    if (row >= 0 && row < _iconList.size())
        return _iconList.at(row);
    return QIcon();
}

void T_TableViewModel::setPlayingRow(int row)
{
    // 重置原来播放的行
    if (_currentPlayingRow >= 0 && _currentPlayingRow < _dataList.size()) {
        _currentPlayingRow = -1;
        emit dataChanged(index(_currentPlayingRow, 0), index(_currentPlayingRow, 0));
    }

    // 设置新的播放行
    _currentPlayingRow = row;
    if (row >= 0 && row < _dataList.size()) {
        emit dataChanged(index(row, 0), index(row, 0));
    }
}
