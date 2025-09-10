#include "maindialog.h"
#include "ui_maindialog.h"
#include<qmessagebox.h>
#include<QCloseEvent>
mainDialog::mainDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::mainDialog)
{
    ui->setupUi(this);
}

mainDialog::~mainDialog()
{
    delete ui;
}

void mainDialog::closeEvent(QCloseEvent *e)
{
    if(QMessageBox::question(this,"退出","是否退出")==QMessageBox::Yes){
        //发一个信号
        Q_EMIT SIG_close();
        //同意关闭事件
        e->accept();
    }else{
        //忽略关闭事件
        e->ignore();
    }
}

#include"packdef.h"
//点击五子棋按钮 然后发送加入专区信号
void mainDialog::on_pb_fiveInline_clicked()
{
    //点击然后
    Q_EMIT SIG_joinZone(Five_In_Line);
    //发信号
    this->hide();
}

//在 on_pb_snake_clicked() 里
void mainDialog::on_pb_snake_clicked()
{
    emit SIG_joinSnakeZone();
}


void mainDialog::on_pb_plane_clicked()
{
    emit SIG_joinPlaneZone();
}

