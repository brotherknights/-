#ifndef FIVEINLINEZONE_H
#define FIVEINLINEZONE_H

#include <QDialog>
#include"roomeitem.h"
#include"QGridLayout"
#include"QCloseEvent"
namespace Ui {
class FiveInlineZone;
}

class FiveInlineZone : public QDialog
{
    Q_OBJECT
signals:
    void SIG_close();
    void SIG_joinRoome(int roomid);


public:
    explicit FiveInlineZone(QWidget *parent = nullptr);
    ~FiveInlineZone();

    void closeEvent(QCloseEvent *event);

private:
    Ui::FiveInlineZone *ui;
    QGridLayout*m_layout;

};

#endif // FIVEINLINEZONE_H
