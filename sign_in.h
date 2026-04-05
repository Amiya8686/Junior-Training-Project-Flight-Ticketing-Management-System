#ifndef SIGN_IN_H
#define SIGN_IN_H

#include <QWidget>
#include <QApplication>
#include <QCloseEvent>
#include <QMessageBox>
#include <Qstring>
#include <QTimer>
#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QDate>
#include <QtSql>
#include <QDebug>
#include <QCloseEvent>
#include <QPixmap>
namespace Ui {
class Sign_in;
}

class Sign_in : public QWidget
{
    Q_OBJECT
public:
    //移动过
    bool isnumber=true;
    int avatar=1;

public:
    explicit Sign_in(QWidget *parent = nullptr,QSqlDatabase db=QSqlDatabase());
    ~Sign_in();
    QSqlDatabase db;
signals:
    void closed();
private slots:
    void on_Sign_Confirm_clicked();

    void on_Head1_clicked();

    void on_Head2_clicked();

    void on_Head3_clicked();

    void on_Head4_clicked();
protected:
    void closeEvent(QCloseEvent* closeevent) override;
signals:
    void closesignal();
private:
    Ui::Sign_in *ui;
public:
    QString lastsignin;
};

#endif // SIGN_IN_H
