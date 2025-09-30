#ifndef T_HOME_H
#define T_HOME_H

#include <QWidget>  // 引入 QWidget 头文件
#include <QMouseEvent>  // 如果需要处理鼠标事件，保留此头文件
#include <QModelIndex>  // 引入 QModelIndex 头文件，用于处理表格索引

class ElaMenu;
class ElaTableView;
class T_TableViewModel;
class T_BottomWidget;
class ElaLineEdit;
class T_Home : public QWidget  // 改为继承自 QWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE explicit T_Home(QWidget* parent = nullptr);
    ~T_Home();

    // 添加 setTableModel 方法声明
    void setTableModel(T_TableViewModel* model);

    // 添加 refreshTableView 方法声明
    void refreshTableView();

Q_SIGNALS:
    Q_SIGNAL void elaScreenNavigation();
    Q_SIGNAL void elaBaseComponentNavigation();
    Q_SIGNAL void elaSceneNavigation();
    Q_SIGNAL void elaCardNavigation();
    Q_SIGNAL void elaIconNavigation();
signals:
    void tableDoubleClicked(const QModelIndex& index);
protected:
    virtual void mouseReleaseEvent(QMouseEvent* event);

private:
    ElaMenu* _homeMenu{nullptr};
    ElaTableView* _tableView{nullptr};
    T_TableViewModel* _model{nullptr};
    T_BottomWidget* _bottomWidget{nullptr};  // 新增：添加 T_BottomWidget 成员变量
    ElaLineEdit* _searchEdit{nullptr};
private slots:
    void onTableDoubleClicked(const QModelIndex& index);
public slots:
    void selectTableRow(int index);
};

#endif // T_HOME_H
