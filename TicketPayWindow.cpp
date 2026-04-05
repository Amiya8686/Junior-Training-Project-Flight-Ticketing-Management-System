#include "TicketPayWindow.h"
#include "ui_TicketPayWindow.h"

TicketPayWindow::TicketPayWindow(QWidget *parent, QSqlDatabase db)
    : QMainWindow(parent)
    , ui(new Ui::TicketPayWindow)
    , db(db)
{
    ui->setupUi(this);
}

TicketPayWindow::~TicketPayWindow()
{
    delete ui;
}

void TicketPayWindow::closeEvent(QCloseEvent *event){
    emit closeSignal();
    event->accept();
}

void TicketPayWindow::on_pushButton_clicked()
{
    QString setState = QString("UPDATE ticket_info SET TicketPayState = 1 WHERE TicketId=%1").arg(ticketid);
    QSqlQuery sucpay(db);
    if (!db.open()) {
        ui->resultlabel->setText("支付失败");
        qDebug()<<"数据库打开失败";
        return;
    }
    if(!sucpay.exec(setState)){
        QMessageBox::critical(NULL, "支付结果", "支付失败，请稍后重试");
    }else{
        QMessageBox::information(NULL, "支付结果", "支付成功");
        // if(cabintype==0){
        //     QString setClasses = QString("UPDATE flight_info SET FlightEconomyClass = FlightEconomyClass - 1 WHERE FlightID = %1").arg(flightid);
        //     QSqlQuery setnum(db);
        //     if(!db.open()){
        //         qDebug()<<"数据库打开失败";
        //         return;
        //     }
        //     if(!setnum.exec(setClasses)){
        //         qDebug()<<"机票数量删减失败";
        //     }
        // }else if(cabintype==1){
        //     QString setClasses = QString("UPDATE flight_info SET FlightBusinessClass = FlightBusinessClass - 1 WHERE FlightID = %1").arg(flightid);
        //     QSqlQuery setnum(db);
        //     if(!db.open()){
        //         qDebug()<<"数据库打开失败";
        //         return;
        //     }
        //     if(!setnum.exec(setClasses)){
        //         qDebug()<<"机票数量删减失败";
        //     }
        // }
        emit closeSignal();
        this->hide();
    }
}

