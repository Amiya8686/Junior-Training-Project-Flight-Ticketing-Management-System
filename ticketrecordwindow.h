#ifndef TICKETRECORDWINDOW_H
#define TICKETRECORDWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>

#include <QCloseEvent>  //关闭事件，用于实现上级窗口互动


#include <QSqlTableModel>            //数据表内容加载
#include <QSqlQuery>
#include <QStandardItemModel>
#include <QTableView>
#include <QSqlRecord>                //记录类

#include <QSqlError>                 //错误类

#include <QDateTime>                 //时间类型

#include <QMessageBox>               //对话框

#include <severicehallpaywindow.h>   //支付窗口
#include <ui_severicehallpaywindow.h>

namespace Ui {
class TicketRecordWindow;
}

class TicketRecordWindow : public QMainWindow
{
    Q_OBJECT

/*基础构建模块*/
public:
    Ui::TicketRecordWindow *ui;
    QSqlDatabase db;
    explicit TicketRecordWindow(QWidget *parent = nullptr,QSqlDatabase db=QSqlDatabase());
    ~TicketRecordWindow();

/*用户信息模块*/
public:
    QString account="";

/*上级窗口互动模块*/
protected:
    void closeEvent(QCloseEvent *event) override;  //重写窗口关闭函数
signals:
    void closeSignal();                            //关闭信号

/*票务信息窗口模块*/
public slots:
    void ticketWindowInitialize();                  //根据账号从数据库中给三个表加载信息
    void detailsLord(QString ticketNumber);         //根据票的编号将详细的信息加载到详细信息模块
public:
    QStandardItemModel unusedTicketModel;           //三个数据模型
    QStandardItemModel unpaidTicketModel;           //分别为未使用、未支付、已使用机票表的模型
    QStandardItemModel usedTicketModel;
protected slots:
    void unusedTicket_indexChange();                //三张表的选中项目改变槽
    void unpaiedTicket_indexChange();
    void usedTicket_indexChange();

/*支付窗口模块*/
public:
    SevericeHallPayWindow payWindow;                //支付窗口

private slots:
    void on_tableView_UnusedTicket_clicked(const QModelIndex &index);
    void on_tableView_UnpaiedTicket_clicked(const QModelIndex &index);
    void on_tableView_UsedTicket_clicked(const QModelIndex &index);
    void on_btn__Fresh_clicked();
    void on_btn_CancelOrder_clicked();
    void on_btn_Pay_clicked();
    void on_btn_CancelTicket_clicked();
};





#endif // TICKETRECORDWINDOW_H
