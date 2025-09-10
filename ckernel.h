#ifndef CKERNEL_H
#define CKERNEL_H

#include <QObject>
#include"maindialog.h"
#include"INetMediator.h"

#include<vector>
#include<qdebug.h>
#include"../net/packdef.h"
#include"loginedialog.h"
#include"fiveinlinezone.h"
#include<roomdialog.h>
#include"SnakeWidget.h"
#include "PlaneGame.h"
//单例 最简单的方式
//确保一个类只有一个实例，并提供一个全局访问点来获取这个实例有些资源在系统中只能有一个实例，如打印机驱动程序、数据库连接池等。如果多个实例同时访问这些资源，
//可能会导致资源竞争、数据不一致等问题。通过单例模式，可以严格控制对这些资源的访问，保证资源的合理利用。

//成员函数指针类型
class Ckernel;
typedef void(Ckernel::*PFUN)(unsigned int lSendIP , char* buf , int nlen);

class Ckernel : public QObject
{
    Q_OBJECT
public:
    static Ckernel*GetInstance(){
        static Ckernel kernel;
        return &kernel;
    }
public slots:
    void DestroyInstance();
    void SendData(char* buf,int nlen);
    //窗口处理
    void slot_loginCommit(QString tel,QString password);
    void slot_registerCommit(QString tel,QString password,QString name);
    void slot_joinZone(int zoneid);
    //跳转贪吃蛇窗口
    void slot_joinSnakeZone();

    //跳转飞机大战窗口
    void slot_joinPlaneZone();

    void slot_joinRoom(int roomid);
    void slot_LeaveZone();
    //网络处理
    void slot_dealRegisterRs(unsigned int lSendIP, char *buf, int nlen);
    void slot_ReadyData( unsigned int lSendIP , char* buf , int nlen );
    void slot_dealLoginRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealJoinRoomRs(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealRoomMemberRq(unsigned int lSendIP , char* buf , int nlen);
    void slot_LeaveRoom(unsigned int lSendIP , char* buf , int nlen);
    void slot_dealLeaveRoomRq(unsigned int lSendIP , char* buf , int nlen);
    //五子棋处理 准备和开局
    void slot_FIL_gameReady(int zoneid,int roomid ,int userid);
    void slot_FIL_gameStart(int zoneid,int roomid);
    void slot_FIL_pieceDown(int BlackorWhite,int x,int  y);

    //输赢
    void slot_FIL_win(int BlackorWhite);


    //五子棋游戏处理
    void slot_dealFilGameReadyRq  (unsigned int lSendIP , char* buf , int nlen);
    void slot_dealFilGameStartRq  (unsigned int lSendIP , char* buf , int nlen);
    void slot_dealFilWinRq        (unsigned int lSendIP , char* buf , int nlen);
    void slot_dealFilPiecedDownRq (unsigned int lSendIP , char* buf , int nlen);

    //托管处理
    void slot_FIL_PlayByCpuBegin        (int zoneid,int roomid ,int userid);
    void slot_FIL_PlayByCpuEnd          (int zoneid,int roomid ,int userid);

    void slot_dealFilPlayByCpuBegin     (unsigned int lSendIP , char* buf , int nlen);
    void slot_dealFilPlayByCpuEnd       (unsigned int lSendIP , char* buf , int nlen);
signals:

private:
    void setNetPackFunMap();
        explicit Ckernel(QObject *parent = nullptr);
    ~Ckernel(){}
    Ckernel(const Ckernel&kernel){}
    Ckernel &operator =(const Ckernel&kernel){
        return *this;
    }
    //配置文件
    void ConfigSet();
    //成员属性 网络 ui类对象
    mainDialog  * m_maindialog;
    LogineDialog*m_loginDialog;
    FiveInlineZone*m_Fiveinlinzone;
    RoomDialog* m_RoomDialog;
    SnakeWidget* m_snakeZone = nullptr;
    INetMediator* m_client;
    PlaneGame* m_planeGame = nullptr;

    //协议映射表 协议头与处理函数对应关系
    std::vector<PFUN> m_netPackFunMap;

    int m_id;
    int m_roomid;
    int m_zoneid;
    bool m_isHost;
    QString m_userName;
    char m_serverIP[20];

};

#endif // CKERNEL_H
