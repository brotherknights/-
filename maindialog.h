#ifndef MAINDIALOG_H
#define MAINDIALOG_H

#include <QDialog>
#include"QCloseEvent"
QT_BEGIN_NAMESPACE
namespace Ui { class mainDialog; }
QT_END_NAMESPACE

class mainDialog : public QDialog
{
    Q_OBJECT

signals:
    void SIG_close();
    void SIG_joinZone(int zoneid);
    void SIG_joinSnakeZone();
    void SIG_joinPlaneZone();
public:
    mainDialog(QWidget *parent = nullptr);
    ~mainDialog();
    void closeEvent(QCloseEvent * e);
private slots:
    void on_pb_fiveInline_clicked();

    void on_pb_snake_clicked();

    void on_pb_plane_clicked();

private:
    Ui::mainDialog *ui;
};
#endif // MAINDIALOG_H
