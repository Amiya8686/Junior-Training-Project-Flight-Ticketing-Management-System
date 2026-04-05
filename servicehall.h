#ifndef SERVICEHALL_H
#define SERVICEHALL_H

#include <QMainWindow>
#include <QSqlDatabase> //数据库头文件
#include <QSqlQuery>    //查询类
#include <QSqlRecord>   //记录类


#include <QMenu>        //头像菜单
#include <QMessageBox>  //对话框

#include <QTimer>       //计时器
#include <vector>       //存储公告的容器
#include <QScrollBar>   //滚动条，用于显示公告

#include <QIcon>        //图标，用于头像显示

#include <Qpixmap>      //图片地图,用于宣传图轮播
#include <QGraphicsOpacityEffect>    //透明效果

#include <QDateTime>    //实现时钟显示

#include "newswindow.h"    //新闻窗口
#include "ui_newswindow.h" //记得把ui类包含进来才完整

#include "ticketrecordwindow.h"     //票务记录管理窗口
#include "ui_ticketrecordwindow.h"

#include "log_in.h"                 //登陆窗口
#include "ui_log_in.h"

#include "accountmanagement.h";
#include "ui_accountmanagement.h"


#include "TicketQueryWindow.h"
#include "ui_TicketQueryWindow.h"



QT_BEGIN_NAMESPACE
namespace Ui {
class ServiceHall;
}
QT_END_NAMESPACE

class ServiceHall : public QMainWindow
{
    Q_OBJECT


/*用户的信息*/
public:
    QString account="123";           //账号(默认123)


/*基础组件模块*/
public:
    ServiceHall(QWidget *parent = nullptr,QSqlDatabase da= QSqlDatabase());
    ~ServiceHall();
private:
    Ui::ServiceHall *ui;                //ui文件
    QSqlDatabase db;                    //数据库


/*头像状态模块*/
private:
    //更新头像信息
    void headPotraitInitialize();       //(已扩展）
    int iconNumber=1;                   //当前头像的编号(1为默认）

/*滚动公告栏模块*/
private:
    QTimer timer;                       //计时器
    std::vector<QString> announcements;  //公告内容
    int count=-1;                       //当前是第几条公告(-1表示一开始还没有显示公告)
private slots:
    void announceInitialisze();          //滚动公告栏初始化函数（已扩展）
    void announceMoveOn();               //公告向前移动一步的函数(当条信息显示完就显示下一条)


/*时钟模块*/
private:
    QTimer clockTimer;                 //时钟计时器
private slots:
    void clockMoveOn();                //时钟向前走一步的槽函数

/*图片轮播模块*/
private:
    std::vector<QString> publicPictures;    //待轮播图片的地址
    int publicCount=-1;                     //记录当前显示第几张图片（-1表示未显示图片）
    QTimer publicTimer1;                    //减少不透明度的计时器
    QTimer publicTimer2;                    //完全不透明后切换下一张图片的计时器
    int publicTimer1_time=20;               //可见度增加0.01的时间
    int publicTimer2_time=3000;             //可见度到达1是切换下一张图片的时间
private slots:
    void publicInitialize();                //图片轮播模块启动函数
    void reduceTransparency();              //减少透明度的函数
    void swicthPicture();                   //切换图片的函数

/*新闻窗口模块*/
    void on_btn_BuyTicket_clicked();

    void on_act_LogOut_triggered();

protected slots:
    void newsTitleInitialize();             //初始化文章标题的函数（从数据库读文章标题）
    void newsShow(int pos);                 //展示文章的函数(pos为展示哪个位置的文章）
    void on_btn_News1_clicked();            //各个新闻标题按钮的点击槽函数
    void on_btn_News2_clicked();
    void on_btn_News3_clicked();
    void on_btn_News4_clicked();
    void on_btn_News5_clicked();
    void on_btn_News6_clicked();
    void on_btn_News7_clicked();
protected:
    NewsWindow newsWindow;                  //新闻窗口

/*刷新*/
public:
    void refresh();                         //刷新函数，用于同步数据库信息
protected slots:
    void on_btn_refresh_clicked();          //刷新按钮



/*票务记录管理窗口模块*/
protected:
    TicketRecordWindow ticketRecordWindow;  //票务记录管理窗口
protected slots:
    void on_btn_TicketInfo_clicked();

/*登陆窗口模块*/
public:
    Log_in log_in_window;

/*个人信息管理窗口模块*/
public:
    AccountManagement accountmanagement;


/*票务查询窗口*/
public:
    TicketQueryWindow ticketQueryWindow;

/*退出登陆*/
protected slots:
    void on_act_PersonInfo_triggered();
};

#endif // SERVICEHALL_H
