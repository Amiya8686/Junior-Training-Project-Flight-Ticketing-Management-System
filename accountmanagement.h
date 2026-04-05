#ifndef ACCOUNTMANAGEMENT_H
#define ACCOUNTMANAGEMENT_H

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

namespace Ui {
class AccountManagement;
}

class AccountManagement : public QWidget
{
    Q_OBJECT

public:
    explicit AccountManagement(QWidget *parent = nullptr,QSqlDatabase db=QSqlDatabase());
    ~AccountManagement();
    QString str="1000000";
    int iconNumber=1;
    int head=0;
    QSqlDatabase db;

private slots:
    void on_btn_Close_clicked();

    void on_btn_Change_clicked();


    void on_btn_Avatar1_clicked();

    void on_btn_Avatar2_clicked();

    void on_btn_Avatar3_clicked();

    void on_btn_Avatar4_clicked();

private:
    Ui::AccountManagement *ui;
    bool openyet=false;

protected:
    void closeEvent(QCloseEvent* event) override;
signals:
    void closeSignal();

public:
    void refreshInfo();

};

#endif // ACCOUNTMANAGEMENT_H
