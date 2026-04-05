#include "servicehall.h"
#include "ui_servicehall.h"

ServiceHall::ServiceHall(QWidget *parent,QSqlDatabase db)
    : QMainWindow(parent)
    , ui(new Ui::ServiceHall)
    , db(db)
    , newsWindow(nullptr,db)         //新闻窗口
    , ticketRecordWindow(nullptr,db) //票务记录管理窗口
    , log_in_window(nullptr,db)      //登陆窗口
    , accountmanagement(nullptr,db)  //个人信息管理窗口
    , ticketQueryWindow(nullptr,db)  //票务订购窗口
{   //启动ui
    ui->setupUi(this);

    /*实现头像菜单*/
    //给头像设置菜单
    QMenu* menu = new QMenu(this);
    menu->setFixedWidth(120);
    menu->addAction(ui->act_PersonInfo);
    menu->addAction(ui->act_LogOut);
    ui->tBtn_HeadPotrait->setMenu(menu);

    /*实现滚动公告栏*/
    //连接计时器信号与公告栏状态前进槽
    QObject::connect(&timer,&QTimer::timeout,this,&ServiceHall::announceMoveOn);
    announceInitialisze(); //启动公告栏

    /*设置头像*/
    headPotraitInitialize();


    /*图片轮播模块*/
    //给予标签透明度效果
     QGraphicsOpacityEffect* opacityEffect = new QGraphicsOpacityEffect();
     opacityEffect->setOpacity(0);  //一开始完全透明
     ui->lab_Publicity->setGraphicsEffect(opacityEffect);
     ui->lab_Publicity->setScaledContents(true);
     //连接信号与槽
    QObject::connect(&publicTimer1,&QTimer::timeout,this,&ServiceHall::reduceTransparency);
    QObject::connect(&publicTimer2,&QTimer::timeout,this,&ServiceHall::swicthPicture);
     //轮播效果
     publicInitialize();


    /*时钟模块*/
    //连接信号与槽
    QObject::connect(&clockTimer,&QTimer::timeout,this,&ServiceHall::clockMoveOn);
    clockTimer.setSingleShot(false);
    clockMoveOn();             //先启动一次(类似于初始化)
    clockTimer.start(1000);    //启动时钟


    /****窗口模块****/


    /*新闻模块*/
    newsTitleInitialize();  //载入新闻标题
    //连接信号槽，新闻窗口关闭时，重新显示主窗口
    QObject::connect(&newsWindow,&NewsWindow::closeSignal,this,[&]()->void{this->show();});

    /*票务记录管理窗口模块*/
    QObject::connect(&ticketRecordWindow,&TicketRecordWindow::closeSignal,this,[&]()->void{this->show();});

    /*登陆窗口模块*/
    QObject::connect(&log_in_window,&Log_in::logInSuccessfully,this,[&]()->void{
        this->show();                             //展示主窗口
        this->account = log_in_window.sendData;   //获取登陆窗口的账号信息
        headPotraitInitialize();                  //初始化头像信息

    });
    QObject::connect(&log_in_window,&Log_in::closesignal,this,[&]()->void{
        this->close();  //登陆窗口关闭，主窗口要关闭
    });

    /*个人信息管理窗口模块*/
    QObject::connect(&accountmanagement,&AccountManagement::closeSignal,this,[&]()->void{
        this->show();
        refresh();    //更新状态
    });

    /*票务订购窗口*/
    QObject::connect(&ticketQueryWindow,&TicketQueryWindow::closeSignal,this,[&]()->void{
        this->show();
    });
}

ServiceHall::~ServiceHall()
{
    delete ui;
}





/*实现滚动公告栏模块*/
//公告栏初始化函数(******扩展*********)
void ServiceHall::announceInitialisze(){
    //初始化公告内容
    announcements.clear();                   //初始化容器
    count=-1;                               //初始化公告指针
    //载入数据库内容(*****扩展*******)
    QSqlQuery query;
    bool success=false;
    db.open();
    success=query.exec("select AnnouncementContent from announcement_info order by AnnouncementPosition ASC;");
    if(success==false||query.record().count()==0){
        //查询失败或者没有公告
         announcements.push_back("当前没有公告");;
    }else{
        //读取数据
        while(query.next()){
            announcements.push_back(query.value(0).toString());
        }
    }
    db.close();

    //初始化计时器
    timer.setSingleShot(false);             //周期性触发
    timer.start(10);                        //触发间隔（毫秒）
}
//公告栏状态前进函数
void ServiceHall::announceMoveOn(){
    QScrollBar* bar=ui->scrollArea_Anouncement->horizontalScrollBar();
    if(count==-1){
        //初始状态
        if(announcements.size()==0){
            //公告内容为空
            //生成"暂时没有公告"提醒
            QString emptyContent("暂时没有公告");
            //加入该提醒
            announcements.push_back(emptyContent);
        }

        //显示第一条公告
        //解除初始状态
        count=0;
        //生成格式化的第一条公告
        QString blank="                                 ";     //加空格方便滚动
        QString content;
        content.append(blank).append(announcements[0]).append(blank).append(blank);
        //显示公告
        ui->lab_anouncement->setText(content);
        //初始化滚动条状态
        bar->setValue(0);

    }else if(bar->value()==bar->maximum()){
        //这条公告已经显示完了，要显示下一条公告
        //修改公告列表指针count
        count= count==int(announcements.size())-1?0:count+1;
        //显示新公告
        QString blank ="                                 ";  //加一些空格方便滚动
        QString content;
        content.append(blank);
        content.append(blank).append(announcements[count]).append(blank).append(blank);
        //显示公告
        ui->lab_anouncement->setText(content);
        //修改滚动条状态
        bar->setValue(0);

    }else{
        //这条公告还没有显示完，向前一步
        //修改滚动条状态
        bar->setValue(bar->value()+1);
    }
}



/*实现头像变换模块*/
//(***扩展***)
void ServiceHall::headPotraitInitialize(){
    //获取账号对应头像编号
    iconNumber=1;               //头像的编号(1表示默认头像）

    //从数据库查询账号的头像
    QSqlQuery query(db);
    QString queryStr = QString("select CustomerAvatar from customer_info where CustomerAccount =%1").arg(account);
    db.open();
    if(query.exec(queryStr)&&query.next())
    {
        iconNumber= query.value(0).toInt();
    }
    db.close();


    //根据编号获取图片(png格式才能空，图片要用png格式以便显示圆形）
    QIcon icon;
    switch(iconNumber){
    case 1:  icon.addFile(":/ServiceHall/resource/HeadPotrait/486.png");break;
    case 2:  icon.addFile(":/ServiceHall/resource/HeadPotrait/GuRa.png");break;
    case 3:  icon.addFile(":/ServiceHall/resource/HeadPotrait/YeShouXianBei.png");break;
    case 4:  icon.addFile(":/ServiceHall/resource/HeadPotrait/TeLeiXiYa.png");break;
    default: icon.addFile(":/ServiceHall/resource/HeadPotrait/486.png");break;
    }

    //设置头像为对应图片
    ui->tBtn_HeadPotrait->setIcon(icon);              //设置图标
    ui->tBtn_HeadPotrait->setIconSize(QSize(80,80));  //设置大小
}



/*实现时钟模块*/
//时钟前进函数
void ServiceHall::clockMoveOn(){
    QDateTime dateTime=QDateTime::currentDateTime();
    //生成时间字符串
    QString timeStr=dateTime.toString("yyyy年MM月dd日 hh:mm:ss");
    ui->lab_time->setText(timeStr);
}


/*图片轮播模块*/
//轮播启动函数
void ServiceHall::publicInitialize(){
    /***这里可以连接数据库，可以日后扩展***/
    if(publicPictures.empty()){
        //轮播图片为空，添加默认图片
        publicPictures.push_back(":/ServiceHall/resource/Publicity/GuDuYaoGun.png");
        publicPictures.push_back(":/ServiceHall/resource/Publicity/FuNingNa.jpg");
        publicPictures.push_back(":/ServiceHall/resource/Publicity/SaiMaNiang.jpg");
        publicPictures.push_back(":/ServiceHall/resource/Publicity/ArkNight.png");
        publicPictures.push_back(":/ServiceHall/resource/Publicity/RabbitRush.png");
        publicPictures.push_back(":/ServiceHall/resource/Publicity/Dusk.png");
        publicPictures.push_back(":/ServiceHall/resource/Publicity/Dream.png");
    }
    //初始化count
    publicCount=0;
    //给宣传栏设置第一张图片(设置透明度在构造函数中设置，因为属于label的属性）
    ui->lab_Publicity->setPixmap(QPixmap(publicPictures[publicCount]));
    //将可见度设置为0
    QGraphicsOpacityEffect* effect=(QGraphicsOpacityEffect*)(ui->lab_Publicity->graphicsEffect());
    effect->setOpacity(0);
    //启动减少透明度的时钟
    publicTimer1.setSingleShot(false);
    publicTimer1.start(publicTimer1_time);            //循环计时
}
//减少透明度函数
void ServiceHall::reduceTransparency(){
    //获取透明度指针
    QGraphicsOpacityEffect* effect=(QGraphicsOpacityEffect*)(ui->lab_Publicity->graphicsEffect());
    if(effect->opacity()<1){
        //还没有完全可见,增加可见度
        effect->setOpacity(effect->opacity()+0.01);
    }else{
        //已经完全可见，要启动下一个时钟
        publicTimer1.stop();
        publicTimer2.setSingleShot(true);   //图片持续显示的计时器不会周期触发
        publicTimer2.start(publicTimer2_time);           //这张图片显示5秒钟
    }
}
//切换图片的函数
void ServiceHall::swicthPicture(){
    //切换下一张图片
    publicCount= publicCount+1<int(publicPictures.size())?publicCount+1:0;
    ui->lab_Publicity->setPixmap(QPixmap(publicPictures[publicCount]));
    //更新可见度
    QGraphicsOpacityEffect* effect=(QGraphicsOpacityEffect*)(ui->lab_Publicity->graphicsEffect());
    effect->setOpacity(0); //设置成完全不可见

    //驱动透明度减少计时器
    publicTimer2.stop();
    publicTimer1.setSingleShot(false);
    publicTimer1.start(publicTimer1_time);
}


/*新闻模块*/
//将各个新闻按钮连接到槽
void ServiceHall::on_btn_News1_clicked()
{
    newsShow(1);
}
void ServiceHall::on_btn_News2_clicked()
{
    newsShow(2);
}
void ServiceHall::on_btn_News3_clicked()
{
    newsShow(3);
}
void ServiceHall::on_btn_News4_clicked()
{
    newsShow(4);
}
void ServiceHall::on_btn_News5_clicked()
{
    newsShow(5);
}
void ServiceHall::on_btn_News6_clicked()
{
    newsShow(6);
}
void ServiceHall::on_btn_News7_clicked()
{
    newsShow(7);
}
//新闻标题初始化函数
void ServiceHall::newsTitleInitialize(){
    db.open(); //打开连接
    QSqlQuery query(db);
    for(int pos=1;pos<=7;pos++){
        //读取新闻标题
        QString queryStr= QString("select ArticleTitle from article_info where ArticlePosition=%1;").arg(pos);
        QString news;
        if(query.exec(queryStr)&&query.next()){
            //读取成功并且存在该位置的新闻
            news=query.value(0).toString();
        }else{
            //读取失败或者没有该位置的新闻
            news="暂时没有新闻";
        }

        //载入新闻标题
        switch(pos){
        case 1:ui->btn_News1->setText(news);break;
        case 2:ui->btn_News2->setText(news);break;
        case 3:ui->btn_News3->setText(news);break;
        case 4:ui->btn_News4->setText(news);break;
        case 5:ui->btn_News5->setText(news);break;
        case 6:ui->btn_News6->setText(news);break;
        case 7:ui->btn_News7->setText(news);break;
        }
    }
    db.close(); //关闭连接
}
//展示新闻详情的函数
void ServiceHall::newsShow(int pos){
    //获取当前新闻标题
    QString newsTitle;
    switch(pos){
    case 1:newsTitle=ui->btn_News1->text();break;
    case 2:newsTitle=ui->btn_News2->text();break;
    case 3:newsTitle=ui->btn_News3->text();break;
    case 4:newsTitle=ui->btn_News4->text();break;
    case 5:newsTitle=ui->btn_News5->text();break;
    case 6:newsTitle=ui->btn_News6->text();break;
    case 7:newsTitle=ui->btn_News7->text();break;
    }
    //搜索新闻的信息
    db.open();
    QSqlQuery query(db);
    QString queryStr=QString("select ArticleContent from article_info where ArticlePosition=%1 "
                               "and ArticleTitle='%2' ").arg(pos).arg(newsTitle);
    if(query.exec(queryStr)&&query.next()){
        //查询成功，存在该位置新闻，且存在该新闻
        //将账号，新闻标题，新闻内容传输给新闻窗口
        newsWindow.account=this->account;
        newsWindow.ui->lab_NewsTitle->setText(newsTitle);
        newsWindow.ui->txtE_NewsContent->setText(query.value(0).toString());
        newsWindow.ui->lab_NewsTitle->setAlignment(Qt::AlignCenter);
        //打开新闻窗口
        newsWindow.show();
        //隐藏主窗口
        this->hide();
    }else{
        //说明查询失败或者，数据内容已更新，我们要刷新
        //提醒用户
        QMessageBox::information(nullptr,"新闻提醒","找不到该新闻，请稍后再试");
        //刷新新闻标题
        newsTitleInitialize();
    }
    db.close();
}


/*刷新函数*/
void ServiceHall::refresh(){
    headPotraitInitialize();  //更新头像信息
    announceInitialisze();    //更新公告信息
    publicInitialize();       //更新图片宣传栏的信息
    newsTitleInitialize();    //更新新闻的标题
}
//刷新按钮
void ServiceHall::on_btn_refresh_clicked()
{
    refresh();
}



/*票务记录管理窗口模块*/
void ServiceHall::on_btn_TicketInfo_clicked()
{
    ticketRecordWindow.account=this->account;   //传输账号信息
    this->hide();                               //隐藏主窗口
    ticketRecordWindow.ticketWindowInitialize();//初始化票务信息
    ticketRecordWindow.show();                  //打开票务记录管理窗口
}


/*个人信息管理窗口模块*/
void ServiceHall::on_act_PersonInfo_triggered()
{
    accountmanagement.str=account;           //传递账号
    accountmanagement.iconNumber=iconNumber; //传递头像
    accountmanagement.refreshInfo();         //刷新个人信息窗口的内容
    this->hide();
    accountmanagement.show();
}

/*票务订购窗口*/
void ServiceHall::on_btn_BuyTicket_clicked()
{
    ticketQueryWindow.accountNum=account;  //传递账号
    this->hide();
    ticketQueryWindow.show();
}

/*退出登陆*/
void ServiceHall::on_act_LogOut_triggered()
{
    QMessageBox::StandardButton button=QMessageBox::information(nullptr,"提醒","请问确定要退出登陆吗",
                                                                  QMessageBox::Yes|QMessageBox::No);
    if(button == QMessageBox::StandardButton::Yes){
        //初始化登陆窗口
        log_in_window.ui->Txt_Pwd->setText("");  //清空密码
        this->hide();
        log_in_window.show();
    }
}

