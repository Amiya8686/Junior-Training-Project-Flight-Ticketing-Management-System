#include "servicehall.h"

#include <QApplication>
#include <QSqlDatabase>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //建立数据库连接
    // QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");  // ODBC 驱动                                // 端口号，默认
    // db.setDatabaseName("flightmanagementsystem");



    //建立数据库连接
    QSqlDatabase db;
    db=QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("persondb");
    db.setHostName("127.0.0.1");
    db.setPort(3306);




    //测试数据库是否连接成功
    if(!db.open()){
        QMessageBox::information(nullptr,"提醒","数据库连接失败");
    }

    //实例化窗口
    ServiceHall w(nullptr,db);
    //打开登陆窗口
    w.log_in_window.show();
    return a.exec();
}
