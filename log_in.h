#ifndef LOG_IN_H
#define LOG_IN_H
#include "sign_in.h"
#include "ui_sign_in.h"
#include <QMainWindow>
#include <QPushButton>
#include <QWidget>
QT_BEGIN_NAMESPACE
namespace Ui {
class Log_in;

}
QT_END_NAMESPACE

class Log_in : public QMainWindow
{
    Q_OBJECT

public:
    Log_in(QWidget *parent = nullptr,QSqlDatabase db=QSqlDatabase());
    ~Log_in();
    QString sendData="";
    QSqlDatabase db;
    Ui::Log_in *ui;
private:
    Sign_in signin;

    int closeconfirm=0;

private slots:
    void on_btn_signin_clicked();

    void on_btn_Login_clicked();

protected:
    void closeEvent(QCloseEvent* closeevent) override;
signals:
    void closesignal();
    void logInSuccessfully(); //成功登陆信号

};
#endif // LOG_IN_H
