#ifndef TICKETINFOFILLINGWINDOW_H
#define TICKETINFOFILLINGWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QCloseEvent>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>

#include "TicketPayWindow.h"
#include "ui_TicketPayWindow.h"

namespace Ui {
class TicketInfoFillingWindow;
}

class TicketInfoFillingWindow : public QMainWindow
{
    Q_OBJECT

public:
    QString account;
    QString ticketNumber;
    QSqlDatabase db;

    TicketPayWindow ticketpaywindow;

    explicit TicketInfoFillingWindow(QWidget *parent = nullptr,QSqlDatabase db=QSqlDatabase());
    ~TicketInfoFillingWindow();

public:
    Ui::TicketInfoFillingWindow *ui;

protected:
    void closeEvent(QCloseEvent *event)override;

signals:
    void closeSignal();

private slots:
    void on_payButton_clicked();
    void on_calendarWidget_selectionChanged();
    void on_calendarWidget_clicked(const QDate &date);
    void on_pushButton_clicked();
    void on_calendarButton_clicked();
};

#endif // TICKETINFOFILLINGWINDOW_H
