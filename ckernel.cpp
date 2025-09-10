#include "ckernel.h"
#include"TcpClientMediator.h"
#include<QMessageBox>
#include"md5.h"
#include<QCoreApplication>
#include<QSettings>
#include<QFileInfo>
//使用宏定义简化映射表 的偏移
#define NetPackMap(a) m_netPackFunMap[(a)-_DEF_PACK_BASE]


//获得MD5函数
//获得MD5_key 1234 //1_1234 -> ea135e06cd37ab7e304e1dc440c93ea2
#define MD5_key 1234
static std::string getMD5(QString val) {
    QString tmp = QString("%1_%2").arg(val).arg(MD5_key);
    MD5 md(tmp.toStdString());
    return md.toString();
}


//绑定协议对应关系
void Ckernel::setNetPackFunMap()
{
    //m_netPackFunMap[_DEF_PACK_LOGIN_RS-_DEF_PACK_BASE]=&Ckernel::slot_dealLoginRs;
    NetPackMap(_DEF_PACK_LOGIN_RS)=     &Ckernel::slot_dealLoginRs;
    NetPackMap(_DEF_PACK_REGISTER_RS)=  &Ckernel::slot_dealRegisterRs;
    NetPackMap(DEF_JOIN_ROOM_RS)=       &Ckernel::slot_dealJoinRoomRs;
    NetPackMap(DEF_ROOM_MEMBER)=        &Ckernel::slot_dealRoomMemberRq;
    NetPackMap(DEF_LEAVE_ROOM_RQ)=      &Ckernel::slot_dealLeaveRoomRq;


    //游戏相关
    NetPackMap(DEF_FIL_ROOM_READY )    =    &Ckernel::slot_dealFilGameReadyRq;
    NetPackMap(DEF_FIL_GAME_START )    =    &Ckernel::slot_dealFilGameStartRq;
    NetPackMap(DEF_FIL_AI_BEGIN   )    =    &Ckernel::slot_dealFilPlayByCpuBegin;
    NetPackMap(DEF_FIL_AI_END     )    =    &Ckernel::slot_dealFilPlayByCpuEnd;
//    NetPackMap(DEF_FIL_GUARD_THIS )    =    &Ckernel::slot_deal
//    NetPackMap(DEF_FIL_SURRENDER  )    =    &Ckernel::slot_deal
    NetPackMap(DEF_FIL_WIN        )    =    &Ckernel::slot_dealFilWinRq;
    NetPackMap(DEF_FIL_PIECEDOWN )     =    &Ckernel::slot_dealFilPiecedDownRq;
}




//void Ckernel::DestroyInstance()
//{   qDebug()<<__func__;
//    if(m_client){
//        m_client->CloseNet();
//        delete m_client;
//        m_client=nullptr;
//    }
//    delete m_maindialog;
//    delete m_loginDialog;
//}

void Ckernel::DestroyInstance()
{
    qDebug()<<__func__;

    // 离开当前房间和专区
    if(m_roomid != 0) {
        STRU_LEAVE_ROOM_RQ rq;
        rq.status = m_isHost ? _host : _player;
        rq.userid = m_id;
        rq.roomid = m_roomid;
        SendData((char*)&rq, sizeof(rq));
    }

    if(m_zoneid != 0) {
        STRU_LEAVE_ZONE rq;
        rq.userid = m_id;
        SendData((char*)&rq, sizeof(rq));
    }

    if(m_client){
        m_client->CloseNet();
        delete m_client;
        m_client=nullptr;
    }

    // 清理所有窗口
    if(m_RoomDialog) {
        m_RoomDialog->clearRoom();
        delete m_RoomDialog;
        m_RoomDialog = nullptr;
    }

    delete m_maindialog;
    delete m_loginDialog;
}
//登陆/注册相关
void Ckernel::slot_loginCommit(QString tel, QString password)
{
    //加密

    //封包
    STRU_LOGIN_RQ rq;
    strcpy(rq.tel,tel.toStdString().c_str());

    //md5加密了
    strcpy(rq.password,getMD5(password).c_str());

    SendData((char*)&rq,sizeof(rq));

    //发送

}
//发送登陆包
void Ckernel::slot_registerCommit(QString tel, QString password, QString name)
{
    //封包

    //发送
    //char* strcpy(char* destination, const char* source);
    //destination：目标字符串的指针，表示要将源字符串复制到的位置。source：源字符串的指针，表示要复制的字符串。

    STRU_REGISTER_RQ rq;
    strcpy(rq.tel,tel.toStdString().c_str());
    //注册的时候就自带md5加密
    strcpy(rq.password,getMD5(password).c_str());
    //兼容中文
    std::string SName =name.toStdString();
    strcpy(rq.name,SName.c_str());
    SendData((char*)&rq,sizeof(rq));
}

//提交加入分区
void Ckernel::slot_joinZone(int zoneid)
{
    m_zoneid=zoneid;
    STRU_JOIN_ZONE rq;
    rq.userid=m_id;
    rq.zoneid=zoneid;
    SendData((char*)&rq,sizeof(rq));

    //显示专区

    switch(zoneid){
    case Five_In_Line:
        m_Fiveinlinzone->show();
        break;

    }
}

//提交加入贪吃蛇房间
void Ckernel::slot_joinSnakeZone(){
    m_zoneid = 2;
    STRU_JOIN_ZONE rq;
    rq.userid = m_id;
    rq.zoneid = m_zoneid;
    SendData((char*)&rq, sizeof(rq));

    // 先显示窗口，再开始游戏
    if (!m_snakeZone) {
        m_snakeZone = new SnakeWidget;
        m_snakeZone->setAttribute(Qt::WA_DeleteOnClose);
    }
    m_snakeZone->show();
    m_snakeZone->startGame();   // ← 关键：真正开始
    m_maindialog->hide();
}
//提交加入飞机大战房间
void Ckernel::slot_joinPlaneZone()
{
    if (!m_planeGame) {
        m_planeGame = new PlaneGame;
        m_planeGame->setAttribute(Qt::WA_DeleteOnClose);
        connect(m_planeGame, &PlaneGame::destroyed, this, [=]() {
            m_planeGame = nullptr;
            slot_LeaveZone();  // 回到大厅
        });
    }
    m_zoneid = 3;  // 你可以定义一个 Plane_Zone = 3
    m_planeGame->show();
    m_maindialog->hide();
}
//提交加入房间
void Ckernel::slot_joinRoom(int roomid)
{   if(m_roomid!=0){
        QMessageBox::about(nullptr,"提示","已经在房间 无法加入");
        return;
    }

    m_Fiveinlinzone->hide();
    //提交请求
    STRU_JOIN_ROOM_RQ rq;
    rq.userid=m_id;
    rq.roomid=roomid;
    SendData((char*)&rq,sizeof(rq));

}

void Ckernel::slot_LeaveZone()
{
    //成员属性修改
    m_zoneid=0;
    //请求
    STRU_LEAVE_ZONE rq;
    rq.userid=m_id;
    SendData((char*)&rq,sizeof(rq));
    //ui跳转
    m_maindialog->show();
}

void Ckernel::slot_ReadyData(unsigned int lSendIP, char *buf, int nlen)
{
    //协议映射表
    PackType type=*(int*)buf;//*(int*) 按照整型取数据
    if(type>=_DEF_PACK_BASE
            &&type<_DEF_PACK_BASE+_DEF_PACK_COUNT){//大于等于基准值 小于等于基准值加上已定义的个数
        //根据协议头 跳到对应函数
        //通过反射机制 而不是使用Switch case这样进行跳转 因为这样的可维护性比较差
        //协议映射处理
        PFUN pf=NetPackMap(type);
        //执行函数
        (this->*pf)(lSendIP,buf,nlen);
    }
    //buf要回收
    delete[] buf;

}

void Ckernel::slot_dealLoginRs(unsigned int lSendIP, char *buf, int nlen)
{

    qDebug()<<__func__;
    STRU_LOGIN_RS*rs=(STRU_LOGIN_RS*)buf;
    switch (rs->result) {
        case user_not_exist:
            QMessageBox::about(m_loginDialog, "提示", "用户不存在，登录失败");
            break;
        case password_error:
            QMessageBox::about(m_loginDialog, "提示", "密码错误，登录失败");
            break;
        case login_success:
        //ui 切换
        m_loginDialog->hide();
        m_maindialog->show();
        //存储变量
        m_id=rs->userid;
        m_userName=QString::fromStdString(rs->username);
            break;
        default:
            QMessageBox::about(m_loginDialog, "提示", "登录异常");
            break;
    }
}

//加入房间回复处理
void Ckernel::slot_dealJoinRoomRs(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_JOIN_ROOM_RS * rs = (STRU_JOIN_ROOM_RS *)buf;
    if( rs->result == 0 ) {
        QMessageBox::about( m_Fiveinlinzone , "提示", "加入房间失败" );//todo fix 具体专
        return;
    }
    if( rs->status == _host )
    m_isHost = true;
    m_roomid = rs->roomid;
    //成功 跳转 成员赋值
    m_Fiveinlinzone->hide();
    m_RoomDialog->setInfo(m_roomid);
    m_RoomDialog->show();
}

void Ckernel::slot_dealRoomMemberRq(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包 别人给你发 自己给自己发
    STRU_ROOM_MEMBER *rq=( STRU_ROOM_MEMBER *)buf;
    if(rq->status==_host){
        m_RoomDialog->setHostInfo(rq->userid
                                  ,QString::fromStdString(rq->name));
    }
    if(rq->status==_player){
        m_RoomDialog->setPlayerInfo(rq->userid
                                  ,QString::fromStdString(rq->name));
    }
    m_RoomDialog->setUserStatus(m_isHost?_host:_player);

}

void Ckernel::slot_LeaveRoom(unsigned int lSendIP, char *buf, int nlen)
{
    //主动离开
    STRU_LEAVE_ROOM_RQ rq;
    rq.status=m_isHost?_host:_player;
    rq.userid=m_id;
    rq.roomid=m_roomid;
    SendData((char*)&rq,sizeof(rq));

    //界面
    m_RoomDialog->clearRoom();
    m_RoomDialog->hide();
    m_Fiveinlinzone->show();
    //后台数据
    m_roomid=0;
    m_isHost=false;
}

void Ckernel::slot_dealLeaveRoomRq(unsigned int lSendIP, char *buf, int nlen)
{
    STRU_LEAVE_ROOM_RQ * rq=(STRU_LEAVE_ROOM_RQ *)buf;
    if(rq->status==_host){
        //离开的对方是房主 自己也要推出
        //界面
        m_RoomDialog->clearRoom();
        m_RoomDialog->hide();
        m_Fiveinlinzone->show();
        //后台数据
        m_roomid=0;
        m_isHost=false;
    }else{
        m_RoomDialog->playerLeave(rq->userid);
    }

}

void Ckernel::slot_FIL_gameReady(int zoneid, int roomid, int userid)
{
    STRU_FIL_RQ rq(DEF_FIL_ROOM_READY);
    rq.zoneid=zoneid;
    rq.roomid=roomid;
    rq.userid=userid;

    SendData((char*)&rq,sizeof(rq));
}

void Ckernel::slot_FIL_gameStart(int zoneid, int roomid)
{
    STRU_FIL_RQ rq(DEF_FIL_GAME_START);
    rq.zoneid=zoneid;
    rq.roomid=roomid;
    rq.userid=m_id;

    SendData((char*)&rq,sizeof(rq));
}

void Ckernel::slot_FIL_pieceDown(int BlackorWhite, int x, int y)
{
    STRU_FIL_PIECEDOWN rq;
    rq.color=BlackorWhite;
    rq.x=x;
    rq.y=y;
    rq.userid=m_id;
    rq.roomid=m_roomid;
    rq.zoneid=m_zoneid;
    SendData((char*)&rq,sizeof(rq));
}
#include"../wuziqi/fiveinline.h"
void Ckernel::slot_FIL_win(int BlackorWhite)
{
    //弹窗
    QString res;
    if(m_isHost){
        if(BlackorWhite==FiveInLine::Black)
            res=QString("你赢了");
        else
            res=QString("你输了");
    }else{
        if(BlackorWhite==FiveInLine::White)
            res=QString("你赢了");
        else
            res=QString("你输了");
    }
    QMessageBox::about(m_RoomDialog,"提示",res);
    //可以点准备开局
    m_RoomDialog->resetAllPushButton();

}

//slot_dealFilGameReadyRq → m_RoomDialog->setPlayerReady(id)
//客户端收到
void Ckernel::slot_dealFilGameReadyRq(unsigned int lSendIP, char *buf, int nlen)
{
    // 拆包
    STRU_FIL_RQ *rq = (STRU_FIL_RQ *)buf;

    // 确保是同一个房间
    if(rq->roomid == m_roomid){
        // 更新准备状态（无论是谁发送的都要更新UI）
        m_RoomDialog->setPlayerReady(rq->userid);
    }
}

void Ckernel::slot_dealFilGameStartRq(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FIL_RQ *rq=( STRU_FIL_RQ *)buf;
    //什么专区 什么房间 要干什么
    if(rq->roomid==m_roomid){
        m_RoomDialog->setGameStart();
    }
}

void Ckernel::slot_dealFilWinRq(unsigned int lSendIP, char *buf, int nlen)
{

}
//下子处理
void Ckernel::slot_dealFilPiecedDownRq(unsigned int lSendIP, char *buf, int nlen)
{   STRU_FIL_PIECEDOWN *rq=(STRU_FIL_PIECEDOWN *)buf;

    m_RoomDialog->slot_pieceDown(rq->color,rq->x,rq->y);

}

void Ckernel::slot_FIL_PlayByCpuBegin(int zoneid, int roomid, int userid)
{
    //发包
    STRU_FIL_RQ rq(DEF_FIL_AI_BEGIN);
    rq.roomid=roomid;
    rq.userid=userid;
    rq.zoneid=zoneid;
    SendData((char*)&rq,sizeof(rq));
}

void Ckernel::slot_FIL_PlayByCpuEnd(int zoneid, int roomid, int userid)
{
    //发包
    STRU_FIL_RQ rq(DEF_FIL_AI_END);
    rq.roomid=roomid;
    rq.userid=userid;
    rq.zoneid=zoneid;
    SendData((char*)&rq,sizeof(rq));
}

void Ckernel::slot_dealFilPlayByCpuBegin(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FIL_RQ*rq=(STRU_FIL_RQ*)buf;
    //查看身份
    rq->zoneid;
    rq->roomid;
    if(m_id==rq->userid){
        if(m_isHost){
            m_RoomDialog->setHostPlayByCpu(true);
        }else{
             m_RoomDialog->setPlayerPlayByCpu(true);
        }
    }else{
        if(m_isHost){
            m_RoomDialog->setPlayerPlayByCpu(true);
        }else{
             m_RoomDialog->setHostPlayByCpu(true);
        }
    }
}

void Ckernel::slot_dealFilPlayByCpuEnd(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FIL_RQ*rq=(STRU_FIL_RQ*)buf;
    //查看身份
    rq->zoneid;
    rq->roomid;
    if(m_id==rq->userid){
        if(m_isHost){
            m_RoomDialog->setHostPlayByCpu(false);
        }else{
             m_RoomDialog->setPlayerPlayByCpu(false);
        }
    }else{
        if(m_isHost){
            m_RoomDialog->setPlayerPlayByCpu(false);
        }else{
             m_RoomDialog->setHostPlayByCpu(false);
        }
    }
}





void Ckernel::slot_dealRegisterRs(unsigned int lSendIP, char *buf, int nlen)
{

    qDebug()<<__func__;
    //解析数据包
    STRU_REGISTER_RS *rs=(STRU_REGISTER_RS *)buf;

    //根据结果弹窗
    switch (rs->result) {
    case tel_is_exist:
        QMessageBox::about(this->m_loginDialog,"注册提示","注册失败，手机号已存在");
        break;
    case name_is_exist:
        QMessageBox::about(this->m_loginDialog,"注册提示","注册失败，昵称已存在");
        break;
    case register_success:
        QMessageBox::about(this->m_loginDialog,"注册提示","注册成功");
        break;
    default:
        QMessageBox::about(this->m_loginDialog,"注册提示","注册异常");
        break;


    }

}

void Ckernel::SendData(char *buf, int nlen)
{
    m_client->SendData(0,buf,nlen);//给服务器发 所以是0
}



Ckernel::Ckernel(QObject *parent) : QObject(parent),m_netPackFunMap(_DEF_PACK_COUNT,0),
    m_id(0),m_roomid(0),m_zoneid(0),m_isHost(false)
{   ConfigSet();//获取配置文件时机一定要在最上面
    qDebug()<<__func__;

    setNetPackFunMap();
    m_maindialog=new mainDialog;
    connect(m_maindialog,SIGNAL(SIG_close())
            ,this,SLOT(DestroyInstance()));
    connect(m_maindialog,SIGNAL(SIG_joinZone(int))
            ,this,SLOT(slot_joinZone(int)));
    connect(m_maindialog,SIGNAL(SIG_close())
            ,this,SLOT(slot_LeaveZone()));
    //m_maindialog->show();

    m_loginDialog=new LogineDialog;
    //注册登录和关闭
    connect(m_loginDialog,SIGNAL(SIG_close()),this,SLOT(DestroyInstance()));
    connect(m_loginDialog,SIGNAL(SIG_loginCommit(QString,QString)),this,SLOT(slot_loginCommit(QString,QString)));
    connect(m_loginDialog,SIGNAL(SIG_registerCommit(QString,QString,QString)),this,SLOT(slot_registerCommit(QString,QString,QString)));

    m_loginDialog->show();

    m_Fiveinlinzone=new FiveInlineZone;
    connect(m_Fiveinlinzone,SIGNAL(SIG_joinRoome(int)),
            this,SLOT(slot_joinRoom(int)));
    connect(m_Fiveinlinzone,SIGNAL(SIG_close()),
            this,SLOT(slot_LeaveZone()));

    // 创建贪吃蛇专区窗口
    m_snakeZone = new SnakeWidget;
    connect(m_snakeZone, SIGNAL(SIG_close()),
            this,SLOT(slot_LeaveZone()));   // 复用五子棋的离开槽

    // 主界面按钮 -> 加入专区
    connect(m_maindialog, SIGNAL(SIG_joinSnakeZone()),
            this, SLOT(slot_joinSnakeZone()));

    //创建飞机大战窗口
    m_planeGame= new PlaneGame;
    connect(m_planeGame, SIGNAL(SIG_close()),
            this,SLOT(slot_LeaveZone()));
    connect(m_maindialog, SIGNAL(SIG_joinPlaneZone()),
            this, SLOT(slot_joinPlaneZone()));


    m_RoomDialog=new RoomDialog;
    connect(m_RoomDialog,SIGNAL(SIG_close()),
            this,SLOT(slot_LeaveRoom(unsigned int, char*, int)));
    connect(m_RoomDialog,SIGNAL(SIG_gameReady(int,int,int)),
            this,SLOT(slot_FIL_gameReady(int,int,int)));
    connect(m_RoomDialog,SIGNAL(SIG_gameStart(int,int)),
            this,SLOT(slot_FIL_gameStart(int,int)));
    connect(m_RoomDialog,SIGNAL(SIG_pieceDown(int,int,int)),
            this,SLOT(slot_FIL_pieceDown(int,int,int)));
    connect(m_RoomDialog,SIGNAL(SIG_playerWin(int)),
            this,SLOT(slot_FIL_win(int)));

    connect(m_RoomDialog,SIGNAL(SIG_playByCpuBegin(int,int,int)),
                 this,SLOT(slot_FIL_PlayByCpuBegin(int,int,int)));
    connect(m_RoomDialog,SIGNAL(SIG_playByCpuEnd(int,int,int)),
                 this,SLOT(slot_FIL_PlayByCpuEnd(int,int,int)));



    //m_RoomDialog->show();
    m_client=new TcpClientMediator ;
    m_client->OpenNet(m_serverIP,_DEF_TCP_PORT);
    connect(m_client, SIGNAL(SIG_ReadyData(unsigned int, char*, int)),
                this, SLOT(slot_ReadyData(unsigned int, char*, int)));

    //STRU_LOGIN_RQ rq;
    //m_client->SendData(0,(char*)&rq,sizeof(rq));


}

void Ckernel::ConfigSet()
{
    //获取配置文件的信息以及设置 这里使用.ini文件
    //就是csgo的config文件
    //[net] 组名 GroupName
    //key=val
    //ip默认
    strcpy(m_serverIP,_DEF_SERVER_IP);
    //路径
    QString path=QCoreApplication::applicationDirPath()+"/config.ini";
    //查看是否存在
    QFileInfo info(path);
    if (info.exists()) {
        // 存在
        QSettings setting(path, QSettings::IniFormat, nullptr);
        // [net] 组写入值
        setting.beginGroup("net");
        QVariant var = setting.value("ip");
        QString strip = var.toString();
        if (!strip.isEmpty()) {
            strcpy(m_serverIP, strip.toStdString().c_str());
            setting.endGroup();
    } else {
        // 不存在
        QSettings setting(path, QSettings::IniFormat, nullptr);
        // [net] 组写入值
        setting.beginGroup("net");
        setting.setValue("ip",QString::fromStdString(m_serverIP));
        setting.endGroup();
    }
    qDebug() <<"ip"<< m_serverIP;
    }
}
