#include "ticketrecordwindow.h"
#include "ui_ticketrecordwindow.h"

TicketRecordWindow::TicketRecordWindow(QWidget *parent,QSqlDatabase db)
    : QMainWindow(parent)
    , ui(new Ui::TicketRecordWindow)
    , db(db)
    , payWindow(nullptr,db)
{
    ui->setupUi(this);

    /*票务信息模块*/
    ticketWindowInitialize();   //载入信息
    // QObject::connect(ui->tableView_UnusedTicket->selectionModel(),&QItemSelectionModel::selectionChanged,this,&TicketRecordWindow::unusedTicket_indexChange);
    // QObject::connect(ui->tableView_UnpaiedTicket->selectionModel(),&QItemSelectionModel::selectionChanged,this,&TicketRecordWindow::unpaiedTicket_indexChange);
    // QObject::connect(ui->tableView_UsedTicket->selectionModel(),&QItemSelectionModel::selectionChanged,this,&TicketRecordWindow::usedTicket_indexChange);
    ui->tableView_UnpaiedTicket->setFocusPolicy(Qt::NoFocus);
    ui->tableView_UnusedTicket->setFocusPolicy(Qt::NoFocus);
    ui->tableView_UsedTicket->setFocusPolicy(Qt::NoFocus);

    /*支付窗口模块*/
    //连接互动槽(子窗口关闭，上级窗口显示)
    QObject::connect(&payWindow,&SevericeHallPayWindow::closeSignal,this,[&]()->void{
        this->show();
        this->ticketWindowInitialize(); //更新表的信息
    });
}

TicketRecordWindow::~TicketRecordWindow()
{
    delete ui;
}

/*上级窗口互动模块*/
void TicketRecordWindow::closeEvent(QCloseEvent *event){
    emit closeSignal();  //发送关闭信号
    this->hide();
    event->accept();
}

/*票务信息模块*/
//三个窗口加载信息的函数
void TicketRecordWindow::ticketWindowInitialize(){
    //对每张表进行操作
    //先设置表头
    QStringList headTitle;
    headTitle << "机票编号"  << "航班编号" << "航班号" << "始发地" << "目的地" << "起飞时间" << "降落时间";
    unusedTicketModel.setHorizontalHeaderLabels(headTitle);
    unpaidTicketModel.setHorizontalHeaderLabels(headTitle);
    usedTicketModel.setHorizontalHeaderLabels(headTitle);
    //设置列宽
    QList<int> headTitleWidth;
    headTitleWidth << 100 << 100 << 200 << 100 << 100 << 150 << 150;
    int titleNumber=0;         //列编号
    for(QList<int>::Iterator it=headTitleWidth.begin();it!=headTitleWidth.end();it++,titleNumber++){
        ui->tableView_UnusedTicket->setColumnWidth(titleNumber,*it);
        ui->tableView_UnpaiedTicket->setColumnWidth(titleNumber,*it);
        ui->tableView_UsedTicket->setColumnWidth(titleNumber,*it);
    }
    //用户可以拖动列宽，极端情况下显示不完全就交给用户拖动改变列宽来解决了


/*****************************************************************************************************/
    /*载入记录(已支付未起飞机票）*/
    db.open();                                           //打开数据库连接

    QSqlQueryModel queryModel;                           //查询模型
    QString queryStr = QString("select "                 //查询语句（对应账号的已支付的未起飞航班的机票)
                               "TicketID, Ticket_FlightID,Ticket_FlightCode "
                               "from ticket_info "
                               "where Ticket_CustomerAccount=%1 "
                               "and Ticket_FlightState=0 "
                               "and TicketPayState=1; ").arg(account);
    queryModel.setQuery(queryStr);                       //查询


    if(!queryModel.lastError().isValid()){

        //查询成功
        //清空模型的行
        while(unusedTicketModel.rowCount()) unusedTicketModel.removeRow(0);
        for(int i=0;i<queryModel.rowCount();i++){
            /*载入这一行的字符串*/
            QSqlRecord rcd=queryModel.record();             //获得空记录（方便找对应字段的索引）

            queryStr = QString("select FlightDeparture, "   //查找始发地，目的地，起飞时间，降落时间
                               "FlightDestination, "
                               "FlightLeaveTime, "
                               "FlightArriveTime "
                               "from flight_info "
                               "where "
                               "FlightID=%1;")
                           .arg(queryModel.record(i).value(rcd.indexOf("Ticket_FlightID")).toString());
            QSqlQuery query;


            if(query.exec(queryStr)&&query.next()){


                //查找成功并存在该数据
                QStringList strList;     //存储每个字段信息的字符串链表
                strList                  //载入机票编号，航班编号，航班号,始发地、目的地、起飞时间、降落时间
                    << queryModel.record(i).value(rcd.indexOf("TicketID")).toString()
                    << queryModel.record(i).value(rcd.indexOf("Ticket_FlightID")).toString()
                    << queryModel.record(i).value(rcd.indexOf("Ticket_FlightCode")).toString()
                    << query.value(query.record().indexOf("FlightDeparture")).toString()
                    << query.value(query.record().indexOf("FlightDestination")).toString()
                    << query.value(query.record().indexOf("FlightLeaveTime")).toDateTime().toString("yyyy年MM月dd日 hh:mm:ss")
                    << query.value(query.record().indexOf("FlightArriveTime")).toDateTime().toString("yyyy年MM月dd日 hh:mm:ss");
                //创建StandItem表
                QList<QStandardItem*>  itmes;
                for(QString& str : strList) itmes << new QStandardItem(str);
                //给模型加入一行
                unusedTicketModel.appendRow(itmes);
            }
        }
    }

    /*载入记录（未支付未起飞机票）*/
    queryStr = QString("select "                 //查询语句（对应账号的未支付的未起飞航班的机票)
                               "TicketID, Ticket_FlightID,Ticket_FlightCode "
                               "from ticket_info "
                               "where Ticket_CustomerAccount=%1 "
                               "and Ticket_FlightState=0 "
                               "and TicketPayState=0; ").arg(account);
    queryModel.setQuery(queryStr);               //查询
    if(!queryModel.lastError().isValid()){
        //查询成功
        //清空模型的行
        while(unpaidTicketModel.rowCount()) unpaidTicketModel.removeRow(0);
        for(int i=0;i<queryModel.rowCount();i++){
            /*载入这一行的字符串*/
            QSqlRecord rcd=queryModel.record();             //获得空记录（方便找对应字段的索引）

            queryStr = QString("select FlightDeparture, "   //查找始发地，目的地，起飞时间，降落时间
                               "FlightDestination, "
                               "FlightLeaveTime, "
                               "FlightArriveTime "
                               "from flight_info "
                               "where "
                               "FlightID=%1;")
                           .arg(queryModel.record(i).value(rcd.indexOf("Ticket_FlightID")).toString());
            QSqlQuery query;


            if(query.exec(queryStr)&&query.next()){
                //查找成功并存在该数据
                QStringList strList;     //存储每个字段信息的字符串链表
                strList                  //载入机票编号，航班编号，航班号,始发地、目的地、起飞时间、降落时间
                    << queryModel.record(i).value(rcd.indexOf("TicketID")).toString()
                    << queryModel.record(i).value(rcd.indexOf("Ticket_FlightID")).toString()
                    << queryModel.record(i).value(rcd.indexOf("Ticket_FlightCode")).toString()
                    << query.value(query.record().indexOf("FlightDeparture")).toString()
                    << query.value(query.record().indexOf("FlightDestination")).toString()
                    << query.value(query.record().indexOf("FlightLeaveTime")).toDateTime().toString("yyyy年MM月dd日 hh:mm:ss")
                    << query.value(query.record().indexOf("FlightArriveTime")).toDateTime().toString("yyyy年MM月dd日 hh:mm:ss");
                //创建StandItem表
                QList<QStandardItem*>  itmes;
                for(QString& str : strList) itmes << new QStandardItem(str);
                //给模型加入一行
                unpaidTicketModel.appendRow(itmes);
            }
        }
    }


    /*载入记录（历史机票)*/
    queryStr = QString("select "                         //查询语句（对应账号的已支付的已起飞航班的机票)
                               "TicketID, Ticket_FlightID,Ticket_FlightCode "
                               "from ticket_info "
                               "where Ticket_CustomerAccount=%1 "
                               "and Ticket_FlightState=2 "
                               "and TicketPayState=1; ").arg(account);
    queryModel.setQuery(queryStr);                       //查询


    if(!queryModel.lastError().isValid()){
        //查询成功
        //清空模型的行
        while(usedTicketModel.rowCount()) usedTicketModel.removeRow(0);
        for(int i=0;i<queryModel.rowCount();i++){
            /*载入这一行的字符串*/
            QSqlRecord rcd=queryModel.record();             //获得空记录（方便找对应字段的索引）

            queryStr = QString("select FlightDeparture, "   //查找始发地，目的地，起飞时间，降落时间
                               "FlightDestination, "
                               "FlightLeaveTime, "
                               "FlightArriveTime "
                               "from flight_info "
                               "where "
                               "FlightID=%1;")
                           .arg(queryModel.record(i).value(rcd.indexOf("Ticket_FlightID")).toString());
            QSqlQuery query;


            if(query.exec(queryStr)&&query.next()){
                //查找成功并存在该数据
                QStringList strList;     //存储每个字段信息的字符串链表
                strList                  //载入机票编号，航班编号，航班号,始发地、目的地、起飞时间、降落时间
                    << queryModel.record(i).value(rcd.indexOf("TicketID")).toString()
                    << queryModel.record(i).value(rcd.indexOf("Ticket_FlightID")).toString()
                    << queryModel.record(i).value(rcd.indexOf("Ticket_FlightCode")).toString()
                    << query.value(query.record().indexOf("FlightDeparture")).toString()
                    << query.value(query.record().indexOf("FlightDestination")).toString()
                    << query.value(query.record().indexOf("FlightLeaveTime")).toDateTime().toString("yyyy年MM月dd日 hh:mm:ss")
                    << query.value(query.record().indexOf("FlightArriveTime")).toDateTime().toString("yyyy年MM月dd日 hh:mm:ss");
                //创建StandItem表
                QList<QStandardItem*>  itmes;
                for(QString& str : strList) itmes << new QStandardItem(str);
                //给模型加入一行
                usedTicketModel.appendRow(itmes);
            }
        }
    }
    db.close();

/******************************************************************************/
    //将模型载入视图
    ui->tableView_UnusedTicket->setModel(&unusedTicketModel);
    ui->tableView_UnpaiedTicket->setModel(&unpaidTicketModel);
    ui->tableView_UsedTicket->setModel(&usedTicketModel);
}
//将选中票的详细信息加载到详情模块的函数
void TicketRecordWindow::detailsLord(QString ticketNumber){
    QSqlQuery query(db);
    QString queryStr=QString("select * from ticket_info where TicketID=%1;").arg(ticketNumber);
    db.open();
    if(query.exec(queryStr)&&query.next()){
        //查询成功，将数据载入对应文本框
        QSqlRecord rcd=query.record();   //空记录，方便获取字段索引
        ui->lineEdit_Name->setText(query.value(rcd.indexOf("TicketOwnerName")).toString());
        ui->lineEdit_IDnumber->setText(query.value(rcd.indexOf("TicketOwnerIdentityNumber")).toString());
        ui->lineEdit_Birthday->setText(query.value(rcd.indexOf("TicketOwnerBirthday")).toString());
        ui->lineEdit_TelephoneNumber->setText(query.value(rcd.indexOf("TicketOwnerTelephone")).toString());
        ui->lineEdit_Emial->setText(query.value(rcd.indexOf("TicketOwnerTelephone")).toString());
        ui->lineEdit_SeatNumber->setText(query.value(rcd.indexOf("TicketSeatNumber")).toString());
        ui->lineEdit_SeatType->setText(query.value(rcd.indexOf("TicketSeatType")).toString()=="0"?"经济舱":"商务仓");
        QString PassengerType;
        if(query.value(rcd.indexOf("TicketOwnerType")).toString()=="0") PassengerType="儿童";
        else if(query.value(rcd.indexOf("TicketOwnerType")).toString()=="1") PassengerType="成人";
        else if(query.value(rcd.indexOf("TicketOwnerType")).toString()=="2") PassengerType="老人";
        ui->lineEdit_PassengerType->setText(PassengerType);

        //我们还要载入机票的价格
        QString flightNumber = query.value(rcd.indexOf("Ticket_FlightId")).toString();
        QString seatType=query.value(rcd.indexOf("TicketSeatType")).toString();
        if(seatType=="0") queryStr=QString("select FlightEconomyPrice from flight_info where FlightID=%1;").arg(flightNumber);
        else queryStr=QString("select FlightBusinessPrice from flight_info where FlightID=%1;").arg(flightNumber);

        if(query.exec(queryStr)&&query.next()){
            //查询到了价格
            QString priceStr = QString::number(query.value(0).toDouble(),'f',3);
            ui->lineEdit_TicketPrice->setText(priceStr);
        }

    }else{
        //查询不到，说明数据库被更改了，要重新读取
        ticketWindowInitialize();
    }
    db.close();
}

void TicketRecordWindow::on_tableView_UnusedTicket_clicked(const QModelIndex &index)
{
    QString ticketNumber;
    ticketNumber=unusedTicketModel.item(index.row(),0)->text();
    detailsLord(ticketNumber);
}
void TicketRecordWindow::on_tableView_UnpaiedTicket_clicked(const QModelIndex &index)
{
    QString ticketNumber;
    ticketNumber=unpaidTicketModel.item(index.row(),0)->text();
    detailsLord(ticketNumber);
}
void TicketRecordWindow::on_tableView_UsedTicket_clicked(const QModelIndex &index)
{
    QString ticketNumber;
    ticketNumber=usedTicketModel.item(index.row(),0)->text();
    detailsLord(ticketNumber);
}
void TicketRecordWindow::unusedTicket_indexChange(){
    // QString ticketNumber;
    // QModelIndex index=ui->tableView_UnusedTicket->selectionModel()->currentIndex();
    // ticketNumber=unusedTicketModel.item(index.row(),0)->text();
    // detailsLord(ticketNumber);
}
void TicketRecordWindow::unpaiedTicket_indexChange(){
    // QString ticketNumber;
    // QModelIndex index=ui->tableView_UnpaiedTicket->selectionModel()->currentIndex();
    // ticketNumber=unpaidTicketModel.item(index.row(),0)->text();
    // detailsLord(ticketNumber);
}
void TicketRecordWindow::usedTicket_indexChange(){
    // QString ticketNumber;
    // QModelIndex index=ui->tableView_UsedTicket->selectionModel()->currentIndex();
    // ticketNumber=usedTicketModel.item(index.row(),0)->text();
    // detailsLord(ticketNumber);
}





void TicketRecordWindow::on_btn__Fresh_clicked()
{
    ticketWindowInitialize();
}




void TicketRecordWindow::on_btn_CancelOrder_clicked()
{
    if((ui->tableView_UnpaiedTicket->selectionModel()->selectedRows()).empty()){
        //没有订单被选中
        ui->lab_note->setText("请先选择待取消的订单");
        ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
    }else{
        //询问用户是否确定取消订单
        QMessageBox::StandardButton button=QMessageBox::information(nullptr,"提醒","请问确定要取消该订单吗",
                                                                      QMessageBox::Yes|QMessageBox::No);
        if(button==QMessageBox::StandardButton::Yes){
            //用户确定删除改订单
            QString ticketNumber = unpaidTicketModel.item(ui->tableView_UnpaiedTicket->currentIndex().row(),0)->text();
            QString flightNumber = unpaidTicketModel.item(ui->tableView_UnpaiedTicket->currentIndex().row(),1)->text();
            QSqlQuery query(db);
            QString queryStr=QString("update ticket_info set Ticket_CustomerAccount='0', "
                                       "TicketOwnerEmail='0', "
                                       "TicketPayTime=null, "
                                       "TicketPayState=0 "
                                       "where TicketID=%1;").arg(ticketNumber);
            db.open();
            if(query.exec(queryStr)){
                //执行成功，顺便在航班表里票的数目加一

                //我们要查一查这张票的机舱类型
                queryStr=QString("select TicketSeatType from ticket_info where TicketID=%1;").arg(ticketNumber);
                if(query.exec(queryStr)&&query.next()){
                    //查询到了该机票
                    //获取机票类型
                    QString seatType=query.value(0).toString();
                    if(seatType=="0"){
                        queryStr=QString("update flight_info set "
                                           "FlightEconomyClass = FlightEconomyClass+1 "
                                           "where FlightID=%1;").arg(flightNumber);
                    }else{
                        queryStr=QString("update flight_info set "
                                           "FlightBusinessClass = FlightBusinessClass+1 "
                                           "where FlightID=%1;").arg(flightNumber);
                    }

                    //使对应航班剩余机票加一
                    if(query.exec(queryStr)){
                        //执行成功
                        ui->lab_note->setText("取消订单成功");
                        ui->lab_note->setStyleSheet("QLabel{color:green;background-color:transparent;font-size:20px;font-weight:bold;}");
                    }else{
                        //执行失败
                        ui->lab_note->setText("取消失败，找不到航班信息");
                        ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
                    }



                }else{
                    //执行失败，找不到航班
                    ui->lab_note->setText("取消失败，找不到航班信息");
                    ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
                }
            }else{
                //执行失败，找不到订单
                ui->lab_note->setText("取消失败订单已过期");
                ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
            }


            ticketWindowInitialize();  //更新表的信息
            db.close();



        }else if(button==QMessageBox::StandardButton::No){
            //用户点击的取消
        }
    }


}


void TicketRecordWindow::on_btn_Pay_clicked()
{
    if((ui->tableView_UnpaiedTicket->selectionModel()->selectedRows()).empty()){
        //没有订单被选中
        ui->lab_note->setText("请先选择待支付订单");
        ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
    }else{
        //获取票编号
        QString ticketNumber = unpaidTicketModel.item(ui->tableView_UnpaiedTicket->currentIndex().row(),0)->text();
        QString flightNumber = unpaidTicketModel.item(ui->tableView_UnpaiedTicket->currentIndex().row(),1)->text();
        QString ticketPrice; //机票价格

        //获取机票的价格
        //先获取机票的类型
        QSqlQuery query(db);
        QString queryStr= QString("select TicketSeatType from ticket_info where TicketId=%1").arg(ticketNumber);
        db.open();
        if(query.exec(queryStr)&&query.next()){
            QString seatType = query.value(0).toString();
            if(seatType=="0"){
                queryStr=QString("select FlightEconomyPrice from flight_info where FlightID =%1;").arg(flightNumber);
            }else{
                queryStr=QString("select FlightBusinessPrice from flight_info where FlightId =%1;").arg(flightNumber);
            }
            //查询机票的价格
            if(query.exec(queryStr)&&query.next()){
                ticketPrice=query.value(0).toString();
            }else{
                //查询票失败了，说明航班的信息已经被更改了
                ui->lab_note->setText("航班信息已被更改");
                ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
                ticketWindowInitialize();
                return;
            }
        }else{
            //查询票失败了，说明票的信息已经被更改了
            ui->lab_note->setText("机票信息已被更改");
            ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
            ticketWindowInitialize();
            return;
        }



        //打开支付窗口
        payWindow.ticketNumber=ticketNumber;   //传输订单信息
        payWindow.account=this->account;       //传输账号信息
        payWindow.ticketPrice=ticketPrice;     //传输票的价格
        payWindow.ui->lab_TicketPrice->setText(ticketPrice+"元");
        this->hide();                          //隐藏窗口
        payWindow.show();                      //显示支付窗口
    }
}


void TicketRecordWindow::on_btn_CancelTicket_clicked()
{
    if((ui->tableView_UnusedTicket->selectionModel()->selectedRows()).empty()){
        //没有订单被选中
        ui->lab_note->setText("请先选择待退除的票");
        ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
    }else{
        //询问用户是否确定退票
        QMessageBox::StandardButton button=QMessageBox::information(nullptr,"提醒","请问确定退除该机票吗",
                                                                      QMessageBox::Yes|QMessageBox::No);
        if(button==QMessageBox::StandardButton::Yes){
            //用户确定删除改订单
            QString ticketNumber = unusedTicketModel.item(ui->tableView_UnusedTicket->currentIndex().row(),0)->text();
            QString flightNumber = unusedTicketModel.item(ui->tableView_UnusedTicket->currentIndex().row(),1)->text();
            QSqlQuery query(db);
            QString queryStr=QString("update ticket_info set Ticket_CustomerAccount='0', "
                                       "TicketOwnerEmail='0', "
                                       "TicketPayTime=null, "
                                       "TicketPayState=0 "
                                       "where TicketID=%1;").arg(ticketNumber);



            db.open();
            if(query.exec(queryStr)){
                //执行成功，能够查到机票

                //现在要让航班里面对应类型的机票数目减一

                //我们要查一查这张票的机舱类型
                queryStr=QString("select TicketSeatType from ticket_info where TicketID=%1;").arg(ticketNumber);
                if(query.exec(queryStr)&&query.next()){    
                    //找到了机票
                    //获取机票类型
                    QString seatType=query.value(0).toString();
                    if(seatType=="0"){
                        queryStr=QString("update flight_info set "
                                           "FlightEconomyClass = FlightEconomyClass+1 "
                                           "where FlightID=%1;").arg(flightNumber);
                    }else{
                        queryStr=QString("update flight_info set "
                                           "FlightBusinessClass = FlightBusinessClass+1 "
                                           "where FlightID=%1;").arg(flightNumber);
                    }



                    //使对应航班剩余机票加一
                    if(!query.exec(queryStr)){
                        //执行失败,无法修改航班
                        ui->lab_note->setText("退票失败，航班信息已更改");
                        ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
                        ticketWindowInitialize();
                    }else{
                        //执行成功，已修改航班
                        ui->lab_note->setText("退票成功，票款预计两个工作日内退回支付账户");
                        ui->lab_note->setStyleSheet("QLabel{color:green;background-color:transparent;font-size:20px;font-weight:bold;}");
                        ticketWindowInitialize();
                    }



                }else{
                    //执行失败查不到机票
                    ui->lab_note->setText("退票失败，机票信息已更改");
                    ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
                    ticketWindowInitialize();
                }


            }else{
                //执行失败查不到机票
                ui->lab_note->setText("退票失败，机票信息已更改");
                ui->lab_note->setStyleSheet("QLabel{color:red;background-color:transparent;font-size:20px;font-weight:bold;}");
                ticketWindowInitialize();
            }

            db.close();
        }else if(button==QMessageBox::StandardButton::No){
            //用户点击的取消
        }
    }
}

