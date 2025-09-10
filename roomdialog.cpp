#include "roomdialog.h"
#include "ui_roomdialog.h"
#include"QMessageBox"
#include"packdef.h"
RoomDialog::RoomDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RoomDialog),m_roomid(0),m_status(_player)
{
    ui->setupUi(this);
    ui->pb_start->setEnabled(false);
    //开局的按键可以是kernel 的判断 然后给room发送 可以点击开局

    //点击开局 返回开局的信号

    //五子棋类 发送的信号 转发给kernel
    connect(ui->wdg_play,SIGNAL(SIG_pieceDown(int,int,int)),
            this,SIGNAL(SIG_pieceDown(int,int,int)));

    connect(ui->wdg_play,SIGNAL(SIG_playerWin(int)),
            this,SIGNAL(SIG_playerWin(int)));
}

RoomDialog::~RoomDialog()
{
    delete ui;
}

void RoomDialog::setInfo(int roomid)
{
    m_roomid=roomid;
    QString txt=QString("五子棋-%1房").arg(roomid,2,10,QChar('0'));
    this->setWindowTitle(txt);
}

void RoomDialog::setUserStatus(int status)
{
    m_status=status;
    ui->wdg_play->setSelfStatus(m_status==
                                _host?FiveInLine::Black:FiveInLine::White);
}
void RoomDialog::setHostInfo(int id, QString name)
{
    ui->lb_player1_name->setText(name);
    ui->lb_icon_player1->setPixmap(QPixmap(":/icon/avatar_23.png"));
    m_roomUserList.push_back(id);
}

void RoomDialog::setPlayerInfo(int id, QString name)
{
    ui->pb_player2_cpu->setEnabled(true); // 客人进来后启用托管按钮
    ui->lb_player2_name->setText(name);
    ui->lb_icon_player2->setPixmap(QPixmap(":/icon/avatar_7.png"));
    m_roomUserList.push_back(id);
}

void RoomDialog::closeEvent(QCloseEvent * event )
{
    if(QMessageBox::question(this,"退出房间提示","是否退出房间")==QMessageBox::Yes){
        Q_EMIT SIG_close();
        event->accept();
    }else{
        event->ignore();
    }
}

void RoomDialog::clearRoom()
{
    ui->lb_player1_name->setText("");
    ui->lb_player2_name->setText("");
    ui->lb_icon_player1->setPixmap(QPixmap(":/icon/slotwait.png"));
    ui->lb_icon_player2->setPixmap(QPixmap(":/icon/slotwait.png"));
    //游戏界面清空
    ui->pb_start->setEnabled(true);
    ui->pb_player1_ready->setEnabled(true);
    ui->pb_player1_ready->setChecked(false);
    ui->pb_player2_ready->setEnabled(true);
    ui->pb_player2_ready->setChecked(false);
    ui->pb_player1_ready->setText("待准备");
    ui->pb_player2_ready->setText("待准备");

        ui->pb_player1_cpu->setChecked(false);

        ui->pb_player1_cpu->setChecked(false);
    ui->pb_player1_cpu->setText("待托管");
    ui->pb_player2_cpu->setText("待托管");

    //聊天窗口清空

    //身份清空
    m_roomid=0;
    m_roomUserList.clear();
    m_status=_player;
}

void RoomDialog::resetAllPushButton()
{
    ui->pb_start->setEnabled(true);
    ui->pb_player1_ready->setEnabled(true);
    ui->pb_player1_ready->setChecked(false);
    ui->pb_player2_ready->setEnabled(true);
    ui->pb_player2_ready->setChecked(false);
    ui->pb_player1_ready->setText("待准备");
    ui->pb_player2_ready->setText("待准备");

    // 修复：去掉重复代码
    ui->pb_player1_cpu->setChecked(false);
    ui->pb_player2_cpu->setChecked(false);
    ui->pb_player1_cpu->setText("待托管");
    ui->pb_player2_cpu->setText("待托管");
}

void RoomDialog::playerLeave(int id)
{
    //ui
    ui->lb_player2_name->setText("");
    ui->lb_icon_player2->setPixmap(QPixmap(":/icon/slotwait.png"));

    //data
    for(auto ite=m_roomUserList.begin();ite!=m_roomUserList.end();ite++){
        if(id==*ite){
            ite=m_roomUserList.erase(ite);
            break;
        }
    }
}

void RoomDialog::setPlayerReady(int id)
{
    // 根据用户ID更新对应的准备状态
    if(m_roomUserList.size() >= 1 && m_roomUserList.front() == id){
        ui->pb_player1_ready->setChecked(true);
        ui->pb_player1_ready->setText("已准备");
    }
    if(m_roomUserList.size() >= 2 && m_roomUserList.back() == id){
        ui->pb_player2_ready->setChecked(true);
        ui->pb_player2_ready->setText("已准备");
    }

    // 修复：正确检查开局条件
    if(m_roomUserList.size() == 2 &&
       ui->pb_player1_ready->isChecked() &&
       ui->pb_player2_ready->isChecked()){
        if(m_status == _host){
            ui->pb_start->setEnabled(true);
        }
    } else {
        ui->pb_start->setEnabled(false);
    }
}

void RoomDialog::setGameStart()
{
    //开始准备都不好用了
     ui->pb_start->setEnabled(false);
     ui->pb_player2_ready->setEnabled(false);
     ui->pb_player1_ready->setEnabled(false);
    //五子棋开始操作
ui->wdg_play->slot_startGame();
}

void RoomDialog::setHostPlayByCpu(bool yes)
{
    if(yes){
        ui->pb_player1_cpu->setText("托管中");
    }else{
        ui->pb_player1_cpu->setText("待托管");
    }
}

void RoomDialog::setPlayerPlayByCpu(bool yes)
{
    if(yes){
        ui->pb_player2_cpu->setText("托管中");
    }else{
        ui->pb_player2_cpu->setText("待托管");
    }
}

//是按压下去的状态还是没有按压下去的状态
//只有房主能点
void RoomDialog::on_pb_player1_ready_clicked(bool checked)
{
    // 只有房主能点击player1准备按钮
    if(m_status != _host || m_roomUserList.empty()){
        ui->pb_player1_ready->setChecked(!checked); // 恢复状态
        return;
    }

    // 更新UI状态
    if(checked){
        ui->pb_player1_ready->setText("已准备");
    } else {
        ui->pb_player1_ready->setText("待准备");
        ui->pb_start->setEnabled(false); // 取消准备时禁用开局
    }

    // 发送准备信号
    Q_EMIT SIG_gameReady(0x10, m_roomid, m_roomUserList.front());
}

//客人点击准备按钮之后 发送准备信号
void RoomDialog::on_pb_player2_ready_clicked(bool checked)
{
    // 只有玩家能点击player2准备按钮
    if(m_status != _player || m_roomUserList.size() < 2){
        ui->pb_player2_ready->setChecked(!checked); // 恢复状态
        return;
    }

    // 更新UI状态
    if(checked){
        ui->pb_player2_ready->setText("已准备");
    } else {
        ui->pb_player2_ready->setText("待准备");
        ui->pb_start->setEnabled(false); // 取消准备时禁用开局
    }

    // 发送准备信号
    Q_EMIT SIG_gameReady(0x10, m_roomid, m_roomUserList.back());
}

//房主点击开始 发送游戏开始信号
void RoomDialog::on_pb_start_clicked()
{
    if(m_status!=_host){
         return ;
    }
    Q_EMIT SIG_gameStart(0x10,m_roomid);
}

void RoomDialog::slot_pieceDown(int BlackorWhite, int x, int y)
{
    ui->wdg_play->slot_pieceDown(BlackorWhite,x,y);
}

void RoomDialog::on_pb_player1_cpu_clicked(bool checked)
{
    if(m_roomUserList.size() != 2){
        return;
    }

    // 只有房主(player1)才能控制自己的托管按钮
    if(m_status != _host){
        ui->pb_player1_cpu->setChecked(!checked); // 恢复状态
        return;
    }

    if(checked){
        Q_EMIT SIG_playByCpuBegin(0x10, m_roomid, m_roomUserList.front());
        ui->wdg_play->setCpuColor(FiveInLine::Black);
        ui->wdg_play->cpuPieceDown();
    }else{
        Q_EMIT SIG_playByCpuEnd(0x10, m_roomid, m_roomUserList.front());
        ui->wdg_play->setCpuColor(FiveInLine::None);
    }
}

void RoomDialog::on_pb_player2_cpu_clicked(bool checked)
{
    if(m_roomUserList.size() != 2){
        return;
    }

    // 只有玩家(player2)才能控制自己的托管按钮
    if(m_status != _player){
        ui->pb_player2_cpu->setChecked(!checked); // 恢复状态
        return;
    }

    if(checked){
        Q_EMIT SIG_playByCpuBegin(0x10, m_roomid, m_roomUserList.back());
        ui->wdg_play->setCpuColor(FiveInLine::White);
        ui->wdg_play->cpuPieceDown();
    }else{
        Q_EMIT SIG_playByCpuEnd(0x10, m_roomid, m_roomUserList.back());
        ui->wdg_play->setCpuColor(FiveInLine::None);
    }
}

//第一次点击是托管 第二层次是取消托管
//void RoomDialog::on_pb_player2_cpu_clicked(bool checked)
//{
//    if(m_roomUserList.size() != 2){
//        return;
//    }

//    // 检查权限：房主可以托管Player2，或者Player2自己可以托管自己
//    bool canOperate = false;
//    if(m_status == _host){
//        canOperate = true;  // 房主可以托管Player2
//    }else if(m_status == _player){
//        canOperate = true;  // Player2可以托管自己
//    }

//    if(!canOperate){
//        return;
//    }

//    if(ui->pb_player2_cpu->isChecked()){
//        // 托管要通过网络发送
//        Q_EMIT SIG_playByCpuBegin(0x10, m_roomid, m_roomUserList.back());

//        // 电脑自动下棋（Player2是白棋）
//        ui->wdg_play->setCpuColor(FiveInLine::White);
//        ui->wdg_play->cpuPieceDown();
//    }else{
//        Q_EMIT SIG_playByCpuEnd(0x10, m_roomid, m_roomUserList.back());

//        // 电脑停止下棋
//        ui->wdg_play->setCpuColor(FiveInLine::None);
//    }
//}




//void RoomDialog::on_pb_player1_cpu_clicked(bool checked)
//{
//    if(m_roomUserList.size() != 2){
//        return;
//    }

//    // 只有房主才能操作
//    if(m_status != _host){
//        return;
//    }

//    // 修复：应该检查pb_player1_cpu而不是pb_player2_cpu
//    if(ui->pb_player1_cpu->isChecked()){
//        // 托管要通过网络发送
//        Q_EMIT SIG_playByCpuBegin(0x10, m_roomid, m_roomUserList.front());

//        // 电脑自动下棋（Player1是黑棋）
//        ui->wdg_play->setCpuColor(FiveInLine::Black);
//        ui->wdg_play->cpuPieceDown();
//    }else{
//        Q_EMIT SIG_playByCpuEnd(0x10, m_roomid, m_roomUserList.front());

//        // 电脑停止下棋
//        ui->wdg_play->setCpuColor(FiveInLine::None);
//    }
//}

