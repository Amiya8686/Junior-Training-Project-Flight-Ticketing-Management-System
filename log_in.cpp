#include "log_in.h"
#include "ui_log_in.h"

Log_in::Log_in(QWidget *parent,QSqlDatabase db)
    : QMainWindow(parent)
    , ui(new Ui::Log_in)
    , db(db)
    , signin(nullptr,db)
{
    ui->setupUi(this);
    connect(&signin,&Sign_in::closesignal,this,[&]()->void{
        this->show();
        ui->Txt_Account->setText(signin.lastsignin);
        if(closeconfirm==1)this->close();
    });
    if(closeconfirm)this->close();
}

Log_in::~Log_in()
{
    delete ui;
}

void Log_in::on_btn_signin_clicked()
{
    this->hide();
    signin.show();
}

void Log_in::closeEvent(QCloseEvent* closeevent){
    emit closesignal();
    if(closeconfirm)
    closeevent->accept();
}

void Log_in::on_btn_Login_clicked()
{
    int confirm=1;
    ui->Linform->setText("");
    QString styleSheet="QLabel { color: red; font-size: 18px;}";

    ui->Linform->setStyleSheet(styleSheet);
    if(ui->Txt_Account->text()==""){
        ui->Linform->setText("账户不能为空！");confirm=0;
    }
    else if(ui->Txt_Pwd->text()==""){
        ui->Linform->setText("密码不能为空！");confirm=0;
    }
    else{
        db.open();
        QSqlQuery query(db);
        QString temp ="select * from Customer_Info where CustomerAccount = ?";
        query.prepare(temp);
        query.addBindValue(ui->Txt_Account->text());
        query.exec();
        if(query.next()){
            int count=query.value(0).toInt();
            if(count>0){
                QString str=query.value(1).toString();
                if(str!=ui->Txt_Pwd->text()){
                    ui->Linform->setText("密码错误！");
                    confirm=0;
                }
                else{
                    sendData=ui->Txt_Account->text();
                    db.close();
                }
            }
        }
        else{
            ui->Linform->setText("用户不存在！");
            confirm=0;
            db.close();
        }
    }
    if(confirm){
        db.close();
        closeconfirm=1;
        // this->close();           //不是关闭，是隐藏，关闭即退出系统了

        this->hide();               //隐藏登陆窗口
        emit logInSuccessfully();   //发送登陆成功的信号
    }

    db.close();  //确保数据库关闭2024，12，22加上
}

