#include "T_Home.h"
#include <QHBoxLayout>
#include <QHeaderView>
#include <QVBoxLayout>
#include "ElaTableView.h"
#include "ElaText.h"
#include "T_TableViewModel.h"
#include "ElaLineEdit.h"

T_Home::T_Home(QWidget* parent)
    : QWidget(parent)  // 调用 QWidget 的构造函数
{
    // 设置内容边距
    setContentsMargins(2, 2, 0, 0);

    // 创建标题文本部件
    ElaText* titleText = new ElaText("播放列表", this);
    // 设置标题文本的像素大小为 35
    titleText->setTextPixelSize(35);

    // 创建垂直布局
    QHBoxLayout* titleLayout = new QHBoxLayout();
    // 设置布局边距
    titleLayout->setContentsMargins(30, 0, 40, 0);
    // 将标题文本部件添加到布局中
    titleLayout->addWidget(titleText);

    // 创建搜索框
    _searchEdit = new ElaLineEdit(this);
    _searchEdit->setPlaceholderText("搜索");
    _searchEdit->setFixedSize(200, 35);
    // 将搜索框添加到布局中
    titleLayout->addWidget(_searchEdit);

    // 创建中央窗口部件
    QWidget* centralWidget = new QWidget(this);
    // 设置中央窗口部件的标题
    centralWidget->setWindowTitle("Home");

    // 创建中央窗口部件的垂直布局
    QVBoxLayout* centerVLayout = new QVBoxLayout(centralWidget);
    // 设置布局间距为 0
    centerVLayout->setSpacing(0);
    // 设置布局边距为 0
    centerVLayout->setContentsMargins(0, 0, 0, 0);
    // 将标题布局添加到中央窗口部件的布局中
    centerVLayout->addLayout(titleLayout);

    _tableView = new ElaTableView(this);
    QFont tableHeaderFont = _tableView->horizontalHeader()->font();
    tableHeaderFont.setPixelSize(16);
    // 设置表格水平表头的字体为之前定义的字体（tableHeaderFont）
    _tableView->horizontalHeader()->setFont(tableHeaderFont);

    // 为表格视图设置数据模型，这里创建了一个新的 T_TableViewModel 实例
    // 并将其设置为 tableView 的数据模型，this 表示该模型的父对象为当前对象
    _tableView->setModel(new T_TableViewModel(this));

    // 关闭表格的交替行颜色功能，即相邻行使用不同的背景颜色
    _tableView->setAlternatingRowColors(false);

    // 设置表格中图标（如预览列的图标）的显示大小为 38x38 像素
    _tableView->setIconSize(QSize(38, 38));

    // 隐藏表格的垂直表头，垂直表头通常显示行号等信息
    _tableView->verticalHeader()->setHidden(true);

    // 设置表格的选择行为为选择整行
    _tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    // 无法多选
    _tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    // 设置表格水平表头中每一列的最小宽度为 60 像素
    _tableView->horizontalHeader()->setMinimumSectionSize(40);

    // 设置表格垂直表头中每一行的最小高度为 46 像素
    _tableView->verticalHeader()->setMinimumSectionSize(46);

    // 设置表格视图的最小高度为 450 像素
    _tableView->setMinimumHeight(450);
    connect(_tableView, &ElaTableView::tableViewShow, this, [=]() {
        _tableView->setColumnWidth(0, 40);
        _tableView->setColumnWidth(1, 60);
    });

    QHBoxLayout* tableViewLayout = new QHBoxLayout();
    tableViewLayout->setContentsMargins(10, 0, 10, 0);
    // 设置表格布局的伸缩系数，让表格在垂直方向上自适应拉伸
    tableViewLayout->addWidget(_tableView, 1);

    centerVLayout->addSpacing(10);
    centerVLayout->addLayout(tableViewLayout, 1);

    // 获取水平表头
    QHeaderView* horizontalHeader = _tableView->horizontalHeader();
    QHeaderView* verticalHeader = _tableView->verticalHeader();
    // 设置前两列不拉伸，宽度固定
    horizontalHeader->setSectionResizeMode(0, QHeaderView::Fixed);
    horizontalHeader->setSectionResizeMode(1, QHeaderView::Fixed);
    // 设置其他列自适应拉伸
    for (int i = 2; i < horizontalHeader->count(); ++i) {
        horizontalHeader->setSectionResizeMode(i, QHeaderView::Stretch);
    }

    // 设置表格垂直表头的拉伸模式，让行自适应拉伸
    verticalHeader->setSectionResizeMode(QHeaderView::Stretch);

    // 添加伸缩项
    centerVLayout->addStretch();

    // 创建一个主布局
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(centralWidget);

    connect(_tableView, &QTableView::doubleClicked, this, &T_Home::onTableDoubleClicked); // 连接表格双击某一行事件
}

T_Home::~T_Home()
{
}

void T_Home::mouseReleaseEvent(QMouseEvent* event)
{
    QWidget::mouseReleaseEvent(event);  // 调用 QWidget 的鼠标释放事件处理函数
}

void T_Home::setTableModel(T_TableViewModel* model)
{
    _model = model;
    if (_tableView) {
        _tableView->setModel(model);
    }
}

void T_Home::refreshTableView()
{
    if (_model && _tableView) {
        _model->layoutChanged(); // 通知视图数据布局可能已更改
        _tableView->viewport()->update(); // 更新视图
    }
}

void T_Home::onTableDoubleClicked(const QModelIndex& index)
{
    if (!index.isValid() || !_model)
        return;

    QString filePath = _model->getFilePath(index.row());

    qDebug() << "播放:" << filePath;
    // 发出自定义信号，传递双击的索引
    emit tableDoubleClicked(index);
}

void T_Home::selectTableRow(int index)
{
    if (_model && _tableView) {
        QModelIndex modelIndex = _model->index(index, 0); // 假设第一列是需要选中的列
        _tableView->selectRow(index);
        _tableView->scrollTo(modelIndex, QAbstractItemView::PositionAtCenter); // 滚动到选中行
    }
}
