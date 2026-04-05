#ifndef TICKETPAYWINDOW_H
#define TICKETPAYWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QCloseEvent>
#include <QSqlQuery>
#include <QMessageBox>

namespace Ui {
class TicketPayWindow;
}

class TicketPayWindow : public QMainWindow
{
    Q_OBJECT

public:
    QSqlDatabase db;

    int ticketid=-1;
    int cabintype=-1;
    int flightid=-1;

    explicit TicketPayWindow(QWidget *parent = nullptr,QSqlDatabase db=QSqlDatabase());
    ~TicketPayWindow();

public:
    Ui::TicketPayWindow *ui;

protected:
    void closeEvent(QCloseEvent *event)override;

signals:
    void closeSignal();

private slots:
    void on_pushButton_clicked();
};

#endif // TICKETPAYWINDOW_H
