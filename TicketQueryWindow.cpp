#include "TicketQueryWindow.h"
#include "ui_TicketQueryWindow.h"
#include "TicketInfoFillingWindow.h"
#include <QStandardItemModel>
#include <QSqlRecord>
#include <QSqlError>

TicketQueryWindow::TicketQueryWindow(QWidget *parent,QSqlDatabase db)
    : QMainWindow(parent)
    , ui(new Ui::TicketQueryWindow)
    , db(db)
    , ticketinfofillingwindow(NULL, db)
{
    ui->setupUi(this);
    ui->calendarWidget->hide();

    connect(&ticketinfofillingwindow,&TicketInfoFillingWindow::closeSignal,this,[&]()->void{
        this->show();
    });

    connect(&ticketinfofillingwindow.ticketpaywindow,&TicketPayWindow::closeSignal,this,[&]()->void{
        this->show();
    });
}

TicketQueryWindow::~TicketQueryWindow()
{
    delete ui;
}

void TicketQueryWindow::on_calendarWidget_selectionChanged()
{
    ui->dateEdit->setText(ui->calendarWidget->selectedDate().toString("yyyy-MM-dd"));
}

void TicketQueryWindow::on_calendarButton_clicked()
{
    query=true;
    if(ui->calendarWidget->isHidden()){
        ui->calendarWidget->show();
    }else{
        ui->calendarWidget->hide();
    }
}

void TicketQueryWindow::on_queryButton_clicked()
{
    QString from = ui->fromEdit->text();
    QString to = ui->toEdit->text();
    QString date = ui->dateEdit->text();

    // 构建查询条件部分的SQL语句片段
    QString condition = "";
    if (!from.isEmpty()) {
        condition += QString("FlightDeparture = '%1'").arg(from);
    }
    if (!to.isEmpty()) {
        if (!condition.isEmpty()) {
            condition += " AND ";
        }
        condition += QString("FlightDestination = '%1'").arg(to);
    }
    if (!date.isEmpty()) {
        if (!condition.isEmpty()) {
            condition += " AND ";
        }
        condition += QString("FlightLeaveTime = '%1'").arg(date);
    }
    if (condition!="") {
        condition += " AND ";
    }
    // 添加只查询未起飞航班的条件（假设航班状态字段名为FlightState，0表示未起飞，根据实际调整）
    condition += QString("FlightState = 0");

    // 构建完整的查询语句，并为列指定别名以对应新的表头
    QString sql = "SELECT FlightID AS '航班id', FlightCode AS '航班code', FlightLeaveTime AS '航班起飞时间', "
                  "FlightArriveTime AS '航班到达时间', FlightDeparture AS '航班始发地', FlightDestination AS '航班目的地', "
                  "FlightEconomyClass AS '经济舱余票', FlightEconomyPrice AS '经济舱票价', "
                  "FlightBusinessClass AS '商务仓余票', FlightBusinessPrice AS '商务舱票价', FlightState AS '起飞状态' "
                  "FROM flight_info";
    if (!condition.isEmpty()) {
        sql += " WHERE " + condition;
    }

    QSqlQueryModel model;
    db.open();
    // 使用构建好的查询语句进行查询
    model.setQuery(sql);
    if (model.lastError().isValid()) {
        qDebug() << "查询错误: " << model.lastError().text();
    }

    // 将数据转移到QStandardItemModel
    if (sModel!= NULL) {
        delete sModel;
        sModel = NULL;
    }
    sModel = new QStandardItemModel(model.rowCount(), model.columnCount());

    // 设置字段（使用自定义的表头列表）
    QStringList list;
    list << "航班id" << "航班code" << "航班起飞时间" << "航班到达时间" << "航班始发地" << "航班目的地"
         << "经济舱余票" << "经济舱票价" << "商务舱余票" << "商务舱票价" << "起飞状态";
    sModel->setHorizontalHeaderLabels(list);

    // 设置记录，对航班状态列的值进行转换
    for (int i = 0; i < model.rowCount(); i++) {
        for (int j = 0; j < model.columnCount(); j++) {
            if (j == 10) {
                int stateValue = model.record(i).value(j).toInt();
                QString stateText;
                switch (stateValue) {
                case 0:
                    stateText = "未起飞";
                    break;
                case 1:
                    stateText = "飞行中";
                    break;
                case 2:
                    stateText = "已降落";
                    break;
                case -1:
                    stateText = "已取消";
                    break;
                default:
                    stateText = QString::number(stateValue);  // 若遇到其他值，直接显示数值，可根据需求调整处理方式
                    break;
                }
                if(stateValue == 0){
                    sModel->setItem(i, j, new QStandardItem(stateText));
                }
            } else if (j == 2 || j == 3) {
                QDateTime dateTime = QDateTime::fromString(model.record(i).value(j).toString(), Qt::ISODate);
                QString formattedDateTime = dateTime.toString("yyyy-MM-dd hh:mm:ss");
                sModel->setItem(i, j, new QStandardItem(formattedDateTime));
            } else {
                sModel->setItem(i, j, new QStandardItem(model.record(i).value(j).toString()));
            }
        }
    }
    db.close();

    // 将数据显示到tableview上
    ui->tableView->setModel(sModel);
    //动态调整列宽
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
}

void TicketQueryWindow::on_pushButton_clicked()
{
    ui->dateEdit->setText("");
}


void TicketQueryWindow::on_purchaseButton_clicked()
{
    QModelIndex currentIndex = ui->tableView->currentIndex();
    if(currentIndex.isValid()){
        //获取所选航班的id和code
        QString str=sModel->item(ui->tableView->currentIndex().row(),0)->text();
        QString str1=sModel->item(ui->tableView->currentIndex().row(),1)->text();

        // 显示新窗口
        ticketinfofillingwindow.ui->flightEdit->setText(str);
        ticketinfofillingwindow.ui->codeEdit->setText((str1));
        ticketinfofillingwindow.account = accountNum;
        ticketinfofillingwindow.show();

        // 关闭当前TicketQueryWindow窗口
        this->hide();
    }else{
        ui->resultLabel->setText("请选择一张机票");
    }
}

//上级窗口互动模块
void TicketQueryWindow::closeEvent(QCloseEvent* event){
    emit closeSignal();
    event->accept();
}

