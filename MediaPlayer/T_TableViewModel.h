#ifndef T_TABLEVIEWMODEL_H
#define T_TABLEVIEWMODEL_H

#include <QAbstractTableModel>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMediaMetaData>

class T_TableViewModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit T_TableViewModel(QObject* parent = nullptr);
    ~T_TableViewModel();
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    void setPlayingRow(int row);
    QVariant data(const QModelIndex& index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    QString getFilePath(int row) const;
    QStringList getSongInfo(int row) const;

    QIcon getAlbumCover(int row) const;
public slots:
    void loadMusicFiles(const QString& path);


private:
    QStringList _header;
    QList<QStringList> _dataList;
    QList<QIcon> _iconList;
    QStringList _filePaths;  // 添加存储文件路径的列表
    int _currentPlayingRow = -1;  // 记录当前播放的行号

};

#endif // T_TABLEVIEWMODEL_H
