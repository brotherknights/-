#ifndef ROOMDIALOG_H
#define ROOMDIALOG_H

#include <QDialog>
#include<QCloseEvent>
#include<../wuziqi/fiveinline.h>
namespace Ui {
class RoomDialog;
}

class RoomDialog : public QDialog
{
    Q_OBJECT
signals:
    void SIG_close();
    //准备和开局
    void SIG_gameReady(int zoneid,int roomid ,int userid);
    void SIG_gameStart(int zoneid,int roomid);

    //落子信号
    void SIG_pieceDown(int BlackorWhite,int x,int y);
    void SIG_playerWin(int BlackorWhite);

    //电脑托管
    void SIG_playByCpuBegin(int zoneid,int roomid ,int userid);
    void SIG_playByCpuEnd  (int zoneid,int roomid ,int userid);
public:
    explicit RoomDialog(QWidget *parent = nullptr);
    ~RoomDialog();
    void setInfo(int roomid);
    void setUserStatus(int status);
    void setHostInfo(int id,QString name);
    void setPlayerInfo(int id,QString name);
    void closeEvent(QCloseEvent * event);
    void clearRoom();
    void resetAllPushButton();
    void playerLeave(int id);

    //CKernel调用
    void setPlayerReady(int id);
    //CKernel调用
    void setGameStart();
    //CKernel调用
    void setHostPlayByCpu(bool yes);
    void setPlayerPlayByCpu(bool yes);

private slots:
    void on_pb_player1_ready_clicked(bool checked);

    void on_pb_player2_ready_clicked(bool checked);

    void on_pb_start_clicked();


    void on_pb_player2_cpu_clicked(bool checked);

    void on_pb_player1_cpu_clicked(bool checked);

public slots:
    void slot_pieceDown(int BlackorWhite,int x,int y);
private:
    Ui::RoomDialog *ui;
    int m_roomid;
    std::list<int>m_roomUserList;
    int m_status;
};

#endif // ROOMDIALOG_H
