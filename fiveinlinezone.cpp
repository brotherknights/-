#include "fiveinlinezone.h"
#include "ui_fiveinlinezone.h"
#include <qmessagebox.h>
FiveInlineZone::FiveInlineZone(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FiveInlineZone)
{
    // UI初始化
    ui->setupUi(this);
    this->setWindowTitle("五子棋专区");
    // 创建网格布局
    m_layout = new QGridLayout();
    ui->wdg_roomgrid->setLayout(m_layout);

    // 生成120个房间项
    for(int i = 0; i < 120; i++) {
        RoomeItem* item = new RoomeItem();
        item->setInfo(i+1);
        connect(item,SIGNAL(SIG_JoinRoom(int)),this,SIGNAL(SIG_joinRoome(int)));
        m_layout->addWidget(item, i/2, i%2);  // 修正：addWidget拼写和变量名
    }
}

FiveInlineZone::~FiveInlineZone()
{
    delete ui;
}

//关闭事件
void FiveInlineZone::closeEvent(QCloseEvent *event)
{
    if(QMessageBox::question(this,"退出提示","是否推出专区？")==QMessageBox::Yes){
        Q_EMIT SIG_close();
        event->accept();
    }else{
        event->ignore();
    }
}
