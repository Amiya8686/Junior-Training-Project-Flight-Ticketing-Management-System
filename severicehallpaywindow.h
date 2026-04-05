#ifndef SEVERICEHALLPAYWINDOW_H
#define SEVERICEHALLPAYWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>  //数据库类
#include <QSqlQuery>

#include <QCloseEvent>   //关闭事件
#include <QMessageBox>


namespace Ui {
class SevericeHallPayWindow;
}

class SevericeHallPayWindow : public QMainWindow
{
    Q_OBJECT

/*基础组件模块*/
public:
    Ui::SevericeHallPayWindow *ui;
    QSqlDatabase db;
    explicit SevericeHallPayWindow(QWidget *parent = nullptr,QSqlDatabase db = QSqlDatabase());
    ~SevericeHallPayWindow();

/*基础信息模块*/
    QString account="123";    //用户账号
    QString ticketNumber="-1";//待支付的票的编号
    QString ticketPrice="";   //机票的价格

/*上级窗口互动模块*/
protected:
    void closeEvent(QCloseEvent *event) override; //重写关闭事件函数，向上级窗口发出信号
signals:
    void closeSignal();                           //关闭信号


private slots:
    void on_btn_Pay_clicked();

private:

};

#endif // SEVERICEHALLPAYWINDOW_H
