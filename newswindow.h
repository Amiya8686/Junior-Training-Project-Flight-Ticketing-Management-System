#ifndef NEWSWINDOW_H
#define NEWSWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>

#include <QCloseEvent>  //关闭事件，用于实现与上级窗口的互动

namespace Ui {
class NewsWindow;
}

class NewsWindow : public QMainWindow
{
    Q_OBJECT



/*基础组件*/
public:
    Ui::NewsWindow *ui;  //公开ui方便操作
    QSqlDatabase db;     //数据库
public:
    explicit NewsWindow(QWidget *parent = nullptr,QSqlDatabase db=QSqlDatabase());
    ~NewsWindow();



/*用户信息模块*/
public:
    QString account="";  //用户账号


/*窗口互动模块*/
protected:
    void closeEvent(QCloseEvent *event) override; //重写关闭事件函数，向上级窗口发出信号
signals:
    void closeSignal();    //关闭信号


};

#endif // NEWSWINDOW_H
