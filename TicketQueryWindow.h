#ifndef TICKETQUERYWINDOW_H
#define TICKETQUERYWINDOW_H

#include <QMainWindow>
#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QToolButton>
#include <QCalendarWidget>
#include <QPushButton>
#include <QTableView>
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QMessageBox>
#include <QDate>
#include <QCloseEvent>
#include <QStandardItemModel>

#include "TicketInfoFillingWindow.h"
#include "ui_TicketInfoFillingWindow.h"



QT_BEGIN_NAMESPACE
namespace Ui {
class TicketQueryWindow;
}
QT_END_NAMESPACE

class TicketQueryWindow : public QMainWindow
{
    Q_OBJECT

public:
    TicketQueryWindow(QWidget *parent = nullptr,QSqlDatabase db= QSqlDatabase());
    ~TicketQueryWindow();

public:
    QString accountNum="12332";

    bool query=false;

    QSqlDatabase db;
    QToolButton *calendarButton;
    QPushButton *queryButton;
    QTableView *tableView;
    QLabel *resultLabel;
    QPushButton *purchaseButton;
    QCalendarWidget *calendarWidget;

    QStandardItemModel *sModel=NULL;

    TicketInfoFillingWindow ticketinfofillingwindow;

private slots:
    void on_calendarWidget_selectionChanged();

    void on_calendarButton_clicked();

    void on_queryButton_clicked();

    void on_pushButton_clicked();

    void on_purchaseButton_clicked();

private:
    Ui::TicketQueryWindow *ui;

protected:
    void closeEvent(QCloseEvent* event) override;
signals:
    void closeSignal();
};
#endif // TICKETQUERYWINDOW_H
