#include "roomeitem.h"
#include "ui_roomeitem.h"

RoomeItem::RoomeItem(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RoomeItem),m_roomid(0)
{
    ui->setupUi(this);
    setUi();
}

RoomeItem::~RoomeItem()
{
    delete ui;
}

void RoomeItem::setInfo(int roomid)
{
    m_roomid=roomid;
    QString txt=QString("五子棋-%1房").arg(roomid,2,10,QChar('0'));
    ui->lb_title->setText(txt);
}
void RoomeItem::setUi()
{
    //一个窗口有一个标题栏
    this->setWindowTitle("登录和注册");
    //加载图片 资源路径 .qrc文件下 :/ 根目录
    QPixmap pixmap(":/images/background.jpg");
    //画板 添加背景
    QPalette pal(this->palette());
    //设置画刷
    pal.setBrush(QPalette::Background,pixmap);
    this->setPalette(pal);


}

void RoomeItem::on_pb_join_clicked()
{
    Q_EMIT SIG_JoinRoom(m_roomid);
}

