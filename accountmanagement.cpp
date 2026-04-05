#include "accountmanagement.h"
#include "ui_accountmanagement.h"

AccountManagement::AccountManagement(QWidget *parent,QSqlDatabase db)
    : QWidget(parent)
    , ui(new Ui::AccountManagement)
    , db(db)
{
    ui->setupUi(this);

}

AccountManagement::~AccountManagement()
{
    delete ui;
}

void AccountManagement::on_btn_Close_clicked()
{
    this->close();
}

void AccountManagement::on_btn_Change_clicked()
{
    db.open();
    QSqlQuery query2(db);
    QString temp2 ="update Customer_Info set CustomerUserName = ? , CustomerTelephone = ? , CustomerEmail = ? , CustomerAddress = ? , CustomerAvatar = ? where CustomerAccount = ?";
    query2.prepare(temp2);
    query2.addBindValue(ui->Txt_UAccount->text());
    query2.addBindValue(ui->Txt_UTele->text());
    query2.addBindValue(ui->Txt_UEmail->text());
    query2.addBindValue(ui->Txt_UAdd->text());
    query2.addBindValue(head);
    query2.addBindValue(str);
    query2.exec();
    QString OJBK;
    while(query2.next()){
        OJBK=query2.value(0).toString();
    }
    if(OJBK==nullptr){
        // QString styleSheet="QLabel {color: red;font-size: 18px;}";
        // ui->Note->setStyleSheet(styleSheet);
        ui->Note->setText("修改成功");
    }
}




//上级窗口互动模块
void AccountManagement::closeEvent(QCloseEvent* event){
    emit closeSignal();
    event->accept();
}

//更新函数
void AccountManagement::refreshInfo(){
    //显示头像
    switch(iconNumber){
    case 1:on_btn_Avatar1_clicked();break;
    case 2:on_btn_Avatar2_clicked();break;
    case 3:on_btn_Avatar3_clicked();break;
    case 4:on_btn_Avatar4_clicked();break;
    default:on_btn_Avatar1_clicked();break;
    }

    //清空提示标签
    ui->Note->setText("");

    // QString styleSheet="QLabel {font-size: 18px;}";
    // ui->Note->setStyleSheet(styleSheet);
    // ui->Txt_Name->setStyleSheet(styleSheet);
    // ui->Txt_Sex->setStyleSheet(styleSheet);
    // ui->Txt_Idnum->setStyleSheet(styleSheet);
    // ui->Txt_UTele->setStyleSheet(styleSheet);
    // ui->Txt_UEmail->setStyleSheet(styleSheet);
    // ui->Txt_UAdd->setStyleSheet(styleSheet);
    // ui->Txt_UAccount->setStyleSheet(styleSheet);
    // ui->Txt_Level->setStyleSheet(styleSheet);
    // ui->Txt_Year->setStyleSheet(styleSheet);
    // ui->Txt_SYear->setStyleSheet(styleSheet);
    db.open();
    QSqlQuery query1(db);
    QString temp1 ="select * from Customer_Info where CustomerAccount = ?";
    query1.prepare(temp1);
    query1.addBindValue(str);
    query1.exec();
    while (query1.next()) {
        ui->Txt_Name->setText(query1.value(2).toString());
        ui->Txt_Sex->setText(query1.value(3).toString()="1"?"男":("2"?"女":"保密"));
        ui->Txt_Year->setText(query1.value(4).toString());
        ui->Txt_Idnum->setText(query1.value(5).toString());
        ui->Txt_UTele->setText(query1.value(6).toString());
        ui->Txt_UEmail->setText(query1.value(7).toString());
        ui->Txt_UAdd->setText(query1.value(8).toString());
        ui->Txt_UAccount->setText(query1.value(9).toString());
        head=query1.value(10).toInt();
        ui->Txt_Level->setText(query1.value(11).toString());
        ui->Txt_SYear->setText(query1.value(12).toString());
    }
}


void AccountManagement::on_btn_Avatar1_clicked()
{
    head=1;
    QPixmap map(":/ServiceHall/resource/HeadPotrait/486.png");
    ui->graph->setPixmap(map);
}


void AccountManagement::on_btn_Avatar2_clicked()
{
    head=2;
    QPixmap map(":/ServiceHall/resource/HeadPotrait/GuRa.png");
    ui->graph->setPixmap(map);
}


void AccountManagement::on_btn_Avatar3_clicked()
{
    head=3;
    QPixmap map(":/ServiceHall/resource/HeadPotrait/YeShouXianBei.png");
    ui->graph->setPixmap(map);
}


void AccountManagement::on_btn_Avatar4_clicked()
{
    head=4;
    QPixmap map(":/ServiceHall/resource/HeadPotrait/TeLeiXiYa.png");
    ui->graph->setPixmap(map);
}

