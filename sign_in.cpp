#include "sign_in.h"
#include "ui_sign_in.h"


Sign_in::Sign_in(QWidget *parent,QSqlDatabase db)
    : QWidget(parent)
    , ui(new Ui::Sign_in)
    , db(db)
{
    ui->setupUi(this);
    ui->Note->setText("");
    QString styleSheet="QLabel {font-size: 18px;}";
    ui->Note->setStyleSheet(styleSheet);

    //设置默认头像
    QPixmap map(":/ServiceHall/resource/HeadPotrait/486.png");
    ui->graph->setPixmap(map);

}
Sign_in::~Sign_in()
{
    delete ui;
}

void Sign_in::closeEvent(QCloseEvent* closeevent){
    emit closesignal();
    closeevent->accept();
}

void Sign_in::on_Sign_Confirm_clicked()
{
    bool signin_success=true;
    ui->Note->setText("");
    QString styleSheet="QLabel {font-size: 18px;color: red}";
    ui->Note->setStyleSheet(styleSheet);
    if(ui->Txt_Uname->text()==""){
        ui->Note->setText("姓名不能为空！");
        ui->Txt_Uname->setFocus();
        signin_success=false;
    }
    else if(ui->Txt_Uname->text()!=""&&signin_success){
        QString str=ui->Txt_Uname->text().toLatin1();
        for(int i=0;i<ui->Txt_Uname->text().length();i++){
            if(str[i]>='0'&&str[i]<='9'){
                ui->Note->setText("姓名不能含有数字！");
                ui->Txt_Uname->setFocus();
                signin_success=false;
                break;
            }
            else{
                continue;
            }
        }
    }
    if(ui->Txt_UId->text()==""&&signin_success){
        ui->Note->setText("身份证号不能为空！");
        ui->Txt_UId->setFocus();
        signin_success=false;
    }
    if(ui->Txt_UId->text().toInt()<=0&&signin_success){
        ui->Note->setText("请输入正确的身份证号");
        ui->Txt_UId->setFocus();
        signin_success=false;
    }
    if((ui->Txt_BirthYear->text()==""||ui->Txt_BirthMonth->text()==""||ui->Txt_BirthDay->text()=="")&&signin_success){
        ui->Note->setText("出生年月日不能为空！");
        ui->Txt_BirthYear->setFocus();
        signin_success=false;
    }
    if((ui->Txt_BirthYear->text().length()<4||ui->Txt_BirthYear->text().toInt()<1900||ui->Txt_BirthYear->text().toInt()>2024)&&signin_success){
        ui->Note->setText("请输入正确的年份！");
        ui->Txt_BirthYear->setFocus();
        signin_success=false;
    }
    if((ui->Txt_BirthMonth->text().toInt()<=0||ui->Txt_BirthMonth->text().toInt()>12)&&signin_success){
        ui->Note->setText("请输入正确的月份！");
        ui->Txt_BirthMonth->setFocus();
        signin_success=false;
    }
    if(ui->Txt_BirthDay->text()!=""&&signin_success){
        if(ui->Txt_BirthDay->text().toInt()<=0||ui->Txt_BirthDay->text().toInt()>31){
            ui->Note->setText("请输入正确的日期！");
            ui->Txt_BirthDay->setFocus();
            signin_success=false;
        }
        else{
            switch(ui->Txt_BirthMonth->text().toInt()){
            case 1: if(ui->Txt_BirthDay->text().toInt()>31){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                    }else break ;
            case 2: if(ui->Txt_BirthDay->text().toInt()>29){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }
                else break;
            case 3: if(ui->Txt_BirthDay->text().toInt()>31){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }else break;
            case 4: if(ui->Txt_BirthDay->text().toInt()>30){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }else break;
            case 5: if(ui->Txt_BirthDay->text().toInt()>31){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }else break;
            case 6: if(ui->Txt_BirthDay->text().toInt()>30){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }else break;
            case 7: if(ui->Txt_BirthDay->text().toInt()>31){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                break;
                }else break;
            case 8: if(ui->Txt_BirthDay->text().toInt()>31){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }else break;
            case 9: if(ui->Txt_BirthDay->text().toInt()>30){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }else break;
            case 10: if(ui->Txt_BirthDay->text().toInt()>31){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }else break;
            case 11: if(ui->Txt_BirthDay->text().toInt()>30){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }else break;
            case 12: if(ui->Txt_BirthDay->text().toInt()>31){
                    ui->Note->setText("请输入正确的日期！");
                    ui->Txt_BirthDay->setFocus();
                    signin_success=false;
                    break;
                }else break;
            default:break;
            }
        }
    }
    if(ui->Txt_UTele->text()==""&&signin_success){
        ui->Note->setText("电话号码不能为空！");
        ui->Txt_UTele->setFocus();
        signin_success=false;
    }
    if(ui->Txt_UTele->text()!=""&&signin_success){
        QString str=ui->Txt_UTele->text().toLatin1();
        for(int i=0;i<ui->Txt_UTele->text().length();i++){
            if(str[i]>='0'&&str[i]<='9'){
                continue;
            }
            else{
                ui->Note->setText("电话号码必须为数字！");
                ui->Txt_UTele->setFocus();
                signin_success=false;
                break;
            }
        }
    }
    if(ui->Txt_UAccount->text()==""&&signin_success){
        ui->Note->setText("账户名不能为空！");
        ui->Txt_UAccount->setFocus();
        signin_success=false;
    }
    if(ui->Txt_Upwd->text()==""&&signin_success){
        ui->Note->setText("密码不能为空！");
        ui->Txt_Upwd->setFocus();
        signin_success=false;
    }
    if(ui->Txt_Upwd->text().length()<6&&signin_success){
        ui->Note->setText("密码长度不能小于6位！");
        ui->Txt_Upwd->setFocus();
        signin_success=false;
    }
    if(ui->Txt_Cpwd->text()!=ui->Txt_Upwd->text()&&signin_success){
        ui->Note->setText("重复密码与输入密码不同！");
        ui->Txt_Cpwd->setFocus();
        signin_success=false;
    }
    if(signin_success){

        db.open();
        QSqlQuery query1(db);
        QString temp1 ="select * from Customer_Info where CustomerIdentityNumber = ?";
        query1.prepare(temp1);
        query1.addBindValue(ui->Txt_UId->text());
        query1.exec();
        QString MultiID;
        while (query1.next())
        {
            MultiID = query1.value(5).toString();
        }
        if(MultiID == nullptr)
        {
            QDate qd=QDate::currentDate();
            int sexual=ui->RB_Male->isChecked()?1:(ui->RB_Female->isChecked()?2:3);
            QString birthday=ui->Txt_BirthYear->text()+"-"+ui->Txt_BirthMonth->text()+"-"+ui->Txt_BirthDay->text();
            QString str="INSERT INTO Customer_Info(CustomerPassword,CustomerName,CustomerSex,CustomerBirthday,CustomerIdentityNumber,CustomerTelephone,CustomerUserName,CustomerAvatar,CustomerRegisterDate)values(?,?,?,?,?,?,?,?,?)";
            QSqlQuery query(db);
            query.prepare(str);
            query.addBindValue(ui->Txt_Upwd->text());
            query.addBindValue(ui->Txt_Uname->text());
            query.addBindValue(sexual);
            query.addBindValue(birthday);
            query.addBindValue(ui->Txt_UId->text());
            query.addBindValue(ui->Txt_UTele->text());
            query.addBindValue(ui->Txt_UAccount->text());
            query.addBindValue(avatar);
            query.addBindValue(qd);
            if(query.exec()){
                qDebug() << "注册成功";
            }
            QString str2="用户注册成功！你的账号是";
            str2.append(query.lastInsertId().toString());
            lastsignin=query.lastInsertId().toString();
            db.close();
            ui->Txt_Upwd->setText("");ui->Txt_UId->setText("");ui->Txt_UTele->setText("");ui->Txt_UAccount->setText("");ui->RB_Secret->setChecked(true);
            ui->Txt_Uname->setText("");ui->Txt_BirthYear->setText("");ui->Txt_BirthMonth->setText("");ui->Txt_BirthDay->setText("");ui->Txt_Cpwd->setText("");
            avatar=1;
            this->close();
            QMessageBox::information(nullptr,"",str2,QMessageBox::Ok);
        }
        else{
            if(MultiID != nullptr){
                ui->Note->setText("身份证号已存在！请重新输入！");
                ui->Txt_UId->setFocus();
                db.close();
            }
        }
    }
}

void Sign_in::on_Head1_clicked()
{
    avatar=1;
    //更新头像
    QPixmap map(":/ServiceHall/resource/HeadPotrait/486.png");
    ui->graph->setPixmap(map);

}


void Sign_in::on_Head2_clicked()
{
    avatar=2;
    //更新头像
    QPixmap map(":/ServiceHall/resource/HeadPotrait/GuRa.png");
    ui->graph->setPixmap(map);
}


void Sign_in::on_Head3_clicked()
{
    avatar=3;
    //更新头像
    QPixmap map(":/ServiceHall/resource/HeadPotrait/YeShouXianBei.png");
    ui->graph->setPixmap(map);
}


void Sign_in::on_Head4_clicked()
{
    avatar=4;
    //更新头像
    QPixmap map(":/ServiceHall/resource/HeadPotrait/TeLeiXiYa.png");
    ui->graph->setPixmap(map);
}

