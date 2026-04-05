#include "newswindow.h"
#include "ui_newswindow.h"

NewsWindow::NewsWindow(QWidget *parent,QSqlDatabase db)
    : QMainWindow(parent)
    , ui(new Ui::NewsWindow)
    , db(db)
{
    ui->setupUi(this);
}

NewsWindow::~NewsWindow()
{
    delete ui;
}


/*上级窗口互动模块*/
void NewsWindow::closeEvent(QCloseEvent *event){
    emit closeSignal();  //发出信号
    this->hide();
    event->accept();
}
