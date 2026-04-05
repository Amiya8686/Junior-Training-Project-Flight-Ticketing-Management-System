#include "TicketInfoFillingWindow.h"
#include "ui_TicketInfoFillingWindow.h"

TicketInfoFillingWindow::TicketInfoFillingWindow(QWidget *parent, QSqlDatabase db)
    : QMainWindow(parent)
    , db(db)
    , ticketpaywindow(NULL,db)
    , ui(new Ui::TicketInfoFillingWindow)
{
    ui->setupUi(this);
    ui->calendarWidget->hide();
}

TicketInfoFillingWindow::~TicketInfoFillingWindow()
{
    delete ui;
}

void TicketInfoFillingWindow::closeEvent(QCloseEvent *event){
    emit closeSignal();
    event->accept();
}

void TicketInfoFillingWindow::on_payButton_clicked()
{
    //输入各项信息
    QString name = ui->nameEdit->text();
    QString id = ui->idEdit->text();
    QString birthday=ui->birthdayEdit->text();
    QString flightid=ui->flightEdit->text();
    QString flightcode=ui->codeEdit->text();
    QString price="-1";
    bool alr=true;

    int passengertype = -1;
    if(ui->childButton->isChecked()){
        passengertype = 0;
    }else if(ui->adultButton->isChecked()){
        passengertype = 1;
    }else if(ui->oldButton->isChecked()){
        passengertype = 2;
    }

    QString telephon = ui->telephonEdit->text();

    QString email = ui->emailEdit->text();
    int cabintype = -1;
    if(ui->economicButton->isChecked()){
        cabintype = 0;
    }else if(ui->businessButton->isChecked()){
        cabintype = 1;
    }

    //检查输入是否合法
    bool allow=true;
    if(name == ""){
        ui->promptlabel->setText("请输入乘机人姓名");
        allow=false;
    }else if(id == ""){
        ui->promptlabel->setText("请输入乘机人身份证号");
        allow=false;
    }else if(birthday == ""){
        ui->promptlabel->setText("请输入乘机人生日");
        allow=false;
    }else if(passengertype == -1){
        ui->promptlabel->setText("请选择乘机人类型");
        allow=false;
    }else if(telephon == ""){
        ui->promptlabel->setText("请输入乘机人联系电话");
        allow=false;
    }else if(email == ""){
        ui->promptlabel->setText("请输入乘机人邮箱地址");
        allow=false;
    }else if(cabintype == -1){
        ui->promptlabel->setText("请选择机舱类型");
        allow=false;
    }

    if(allow){
        //查询是否有余票
        QString classes = "";
        int ticket_count=-1;
        QSqlQuery findClasses(db);
        if (!db.open()) {
            qDebug() << "数据库连接失败: " << db.lastError().text();
            ui->promptlabel->setText("数据库连接失败，请稍后尝试");
            return;
        }
        if(cabintype == 0){
            classes = QString("SELECT FlightEconomyClass FROM flight_info WHERE FlightID = '%1' AND FlightState = 0").arg(flightid);
            if(findClasses.exec(classes)&&findClasses.next()){
                ticket_count = findClasses.value(0).toInt();
            }
            if(ticket_count<=0){
                ui->promptlabel->setText("所选航班无经济舱余票");
                alr=false;
            }else{
                QString findprice = QString("SELECT FlightEconomyPrice FROM flight_info WHERE FlightID = '%1' AND FlightState = 0").arg(flightid);
                ticketpaywindow.cabintype=0;
                QSqlQuery findpri(db);
                if(findpri.exec(findprice)&&findpri.next()){
                    price = findpri.value(0).toString();
                }
            }
        }else if(cabintype == 1){
            classes = QString("SELECT FlightBusinessClass FROM flight_info WHERE FlightID = '%1' AND FlightState = 0").arg(flightid);
            if(findClasses.exec(classes)&&findClasses.next()){
                ticket_count = findClasses.value(0).toInt();
            }
            if(ticket_count<=0){
                ui->promptlabel->setText("所选航班无商务舱余票");
                alr=false;
            }else{
                QString findprice = QString("SELECT FlightBusinessPrice FROM flight_info WHERE FlightID = '%1' AND FlightState = 0").arg(flightid);
                ticketpaywindow.cabintype=1;
                QSqlQuery findpri(db);
                if(findpri.exec(findprice)&&findpri.next()){
                    price = findpri.value(0).toString();
                }
            }
        }
        //qDebug() << price;

        //生成订单
        int preaccount=-1;
        QString findTicket = QString("SELECT TicketId FROM ticket_info WHERE Ticket_FlightId = %1 AND Ticket_CustomerAccount = 0 AND TicketSeatType = %2")
                                 .arg(flightid).arg(cabintype);
        QSqlQuery findQuery(db);
        if (!db.open()) {
            qDebug() << "数据库连接失败: " << db.lastError().text();
            ui->promptlabel->setText("连接失败，请稍后尝试");
            return;
        }
        int ticketId=-1;
        if(findQuery.exec(findTicket)&&findQuery.next()){
            ticketId = findQuery.value(0).toInt();
        }
        if (ticketId == -1) {
            qDebug() << "未找到对应的TicketId";
            ui->promptlabel->setText("未找到对应的订单，请确认信息后尝试");
            return;
        }else{
            QString findOwner = QString("SELECT Ticket_CustomerAccount FROM ticket_info WHERE TicketId = %1").arg(ticketId);
            QSqlQuery owner(db);
            if (!db.open()) {
                qDebug() << "数据库连接失败: " << db.lastError().text();
                ui->promptlabel->setText("连接失败，请稍后尝试");
                return;
            }
            if(owner.exec(findOwner)&&owner.next()){
                preaccount = owner.value(0).toInt();
            }
            if(preaccount != 0){
                ui->promptlabel->setText("无可用余票");
            }
        }

        // 获取当前日期和时间
        QDateTime currentDateTime = QDateTime::currentDateTime();
        QString dateTimeString = currentDateTime.toString("yyyy-MM-dd hh:mm:ss");

        QString insertQueryStr = QString("UPDATE ticket_info SET "
                                         "TicketOwnerName='%1',"
                                         "TicketOwnerIdentityNumber='%2',"
                                         "TicketOwnerBirthday='%3',"
                                         "TicketOwnerType=%4,"
                                         "TicketOwnerTelephone ='%5',"
                                         "TicketOwnerEmail ='%6',"
                                         "TicketPayState=%7, "
                                         "Ticket_CustomerAccount=%8, "
                                         "TicketPayTime='%9' "
                                         "WHERE TicketId=%10")
                                     .arg(name).arg(id).arg(birthday).arg(passengertype)
                                     .arg(telephon).arg(email).arg(0).arg(account).arg(dateTimeString).arg(ticketId);
        QSqlQuery insertQuery(db);
        if(!insertQuery.exec(insertQueryStr)){
            ui->promptlabel->setText("订单生成失败，请稍后尝试");
        }

        if(price=="-1"&&alr){
            ui->promptlabel->setText("订单价获取失败，请稍后尝试");
        }else if(alr==false){
            ui->promptlabel->setText("当前订单无余票");
        }

        if(alr){
            if(cabintype==0){
                QString setClasses = QString("UPDATE flight_info SET FlightEconomyClass = FlightEconomyClass - 1 WHERE FlightID = %1").arg(flightid);
                QSqlQuery setnum(db);
                if(!db.open()){
                    qDebug()<<"数据库打开失败";
                    return;
                }
                if(!setnum.exec(setClasses)){
                    qDebug()<<"机票数量删减失败";
                }
            }else if(cabintype==1){
                QString setClasses = QString("UPDATE flight_info SET FlightBusinessClass = FlightBusinessClass - 1 WHERE FlightID = %1").arg(flightid);
                QSqlQuery setnum(db);
                if(!db.open()){
                    qDebug()<<"数据库打开失败";
                    return;
                }
                if(!setnum.exec(setClasses)){
                    qDebug()<<"机票数量删减失败";
                }
            }
        }

        //弹出支付窗口
        if(allow&&preaccount==0&&ticketId!=-1&&price!="-1"&&alr){
            ticketpaywindow.ticketid = ticketId;
            ticketpaywindow.ui->pricelabel->setText(price);
            ticketpaywindow.flightid = flightid.toInt();
            ticketpaywindow.show();

            // 关闭当前TicketInfoFillingWindow窗口
            this->hide();
        }
    }
}

void TicketInfoFillingWindow::on_calendarWidget_selectionChanged()
{
    ui->birthdayEdit->setText(ui->calendarWidget->selectedDate().toString("yyyy-MM-dd"));
}

void TicketInfoFillingWindow::on_calendarWidget_clicked(const QDate &date)
{
    if(ui->calendarWidget->isHidden()){
        ui->calendarWidget->show();
    }else{
        ui->calendarWidget->hide();
    }
}

void TicketInfoFillingWindow::on_pushButton_clicked()
{
    ui->birthdayEdit->setText("");
}

void TicketInfoFillingWindow::on_calendarButton_clicked()
{
    if(ui->calendarWidget->isHidden()){
        ui->calendarWidget->show();
    }else{
        ui->calendarWidget->hide();
    }
}

