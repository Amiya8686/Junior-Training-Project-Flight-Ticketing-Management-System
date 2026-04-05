#include "severicehallpaywindow.h"
#include "ui_severicehallpaywindow.h"

SevericeHallPayWindow::SevericeHallPayWindow(QWidget *parent,QSqlDatabase db)
    : QMainWindow(parent)
    , ui(new Ui::SevericeHallPayWindow)
    , db(db)
{
    ui->setupUi(this);
}

SevericeHallPayWindow::~SevericeHallPayWindow()
{
    delete ui;
}


/*窗口互动模块*/
void SevericeHallPayWindow::closeEvent(QCloseEvent *event){
    emit closeSignal();
    event->accept();
}

void SevericeHallPayWindow::on_btn_Pay_clicked()
{
    //先查一查库里面有没有这张票
    QSqlQuery query(db);
    QString queryStr =QString("select Ticket_FlightId from ticket_info "
                               "where TicketId=%1;").arg(ticketNumber);
    db.open();
    if(query.exec(queryStr)&&query.next()){
        //修改这张票的支付状态
        queryStr=QString("update ticket_info set TicketPayState='1' where TicketId=%1;").arg(ticketNumber);
        query.exec(queryStr);
        //支付成功
        QMessageBox::information(nullptr,"提醒","支付成功");
        emit closeSignal();   //关闭该窗口并向上级窗口发出关闭信号
        this->hide();


    }else{
        //这张票已经找不到了
        QMessageBox::information(nullptr,"提醒","订单状态异常，请退出后重试");
    }
    db.close();
}

