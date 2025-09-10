#ifndef LOGINEDIALOG_H
#define LOGINEDIALOG_H

#include <QDialog>
#include<QCloseEvent>
namespace Ui {
class LogineDialog;
}

class LogineDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LogineDialog(QWidget *parent = nullptr);
    ~LogineDialog();
    void setUi();
signals:
    void SIG_loginCommit(QString tel,QString password);
    void SIG_registerCommit(QString tel,QString password,QString name);
    void SIG_close();
private slots:
    void on_pb_clear_clicked();

    void on_pb_login_clicked();

    void on_pb_clear_register_clicked();

    void on_pb_register_clicked();

    void closeEvent(QCloseEvent * e);

private:
    Ui::LogineDialog *ui;
};

#endif // LOGINEDIALOG_H
