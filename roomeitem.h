#ifndef ROOMEITEM_H
#define ROOMEITEM_H

#include <QDialog>

namespace Ui {
class RoomeItem;
}

class RoomeItem : public QDialog
{
    Q_OBJECT

public:
    explicit RoomeItem(QWidget *parent = nullptr);
    ~RoomeItem();
    void setInfo(int roomid);
    void setUi();
signals:
    void SIG_JoinRoom(int id);
private slots:
    void on_pb_join_clicked();

private:
    Ui::RoomeItem *ui;
    int m_roomid;
};

#endif // ROOMEITEM_H
