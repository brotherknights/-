#include "loginedialog.h"
#include "ui_loginedialog.h"
#include<qmessagebox.h>
#include<qpalette.h>
LogineDialog::LogineDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LogineDialog)
{
    ui->setupUi(this);
    setUi();
}

LogineDialog::~LogineDialog()
{
    delete ui;
}

void LogineDialog::setUi()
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

    //默认是登陆界面
    ui->tw_page->setCurrentIndex(0);
}

void LogineDialog::on_pb_clear_clicked()
{
    ui->le_tel->setText("");
    ui->le_password->setText("");

}

//前端校验 手机号正则 信息验证
void LogineDialog::on_pb_login_clicked()
{
    //登录信息的过滤

    QString tel=ui->le_tel->text();

    QString password=ui->le_password->text();

    //上述每一个都不能为空
    if(tel.isEmpty()||password.isEmpty()){
        QMessageBox::about(this,"提示","内容不能为空");
        return ;
    }
    // 手机号正则验证（需检查正则有效性）
    QRegExp exp("^1[3-9][0-9]{9}$");  // 原图正则表达式存在乱码，已修正为标准格式
    if (!exp.exactMatch(tel)) {
        QMessageBox::about(this, "提示", "手机号不合法，11位手机号");
        return;
    }

    // 密码长度验证（注意：注释与提示信息长度矛盾）
    if (password.length() > 20) {              // 注释声明限制20位
        QMessageBox::about(this, "提示", "密码过长，长度不能超过26");  // 但提示显示26
        return;                                 // 需确认正确长度限制
    }
    //发送信号
    Q_EMIT SIG_loginCommit(tel,password);
}


void LogineDialog::on_pb_clear_register_clicked()
{
    ui->le_confirm_register->setText("");
     ui->le_password_register->setText("");
     ui->le_name_register->setText("");
     ui->le_tel_register->setText("");
}

#include<QRegExp>
void LogineDialog::on_pb_register_clicked()
{
    //注册信息的过滤
    QString name=ui->le_name_register->text();
    QString tel=ui->le_tel_register->text();
    QString confirm=ui->le_confirm_register->text();
    QString password=ui->le_password_register->text();

    //上述每一个都不能为空
    if(name.isEmpty()||tel.isEmpty()||password.isEmpty()||confirm.isEmpty()){
        QMessageBox::about(this,"提示","内容不能为空");
        return ;
    }
    // 手机号正则验证（需检查正则有效性）
    QRegExp exp("^1[3-9][0-9]{9}$");  // 原图正则表达式存在乱码，已修正为标准格式
    if (!exp.exactMatch(tel)) {
        QMessageBox::about(this, "提示", "手机号不合法，11位手机号");
        return;
    }

    // 密码长度验证（注意：注释与提示信息长度矛盾）
    if (password.length() > 20) {              // 注释声明限制20位
        QMessageBox::about(this, "提示", "密码过长，长度不能超过26");  // 但提示显示26
        return;                                 // 需确认正确长度限制
    }

    // 昵称验证（需补充空格校验逻辑）
    QString tmpName = name.trimmed();  // 原代码缺少trimmed()处理空格
    if (name.length() > 20 || tmpName.isEmpty()) {
        QMessageBox::about(this, "提示", "昵称为空或者昵称过长，长度不能超过20");
        return;
    }

    //两次输入的密码要一致
    if(password!=confirm){
        QMessageBox::about(this,"提示","密码与确认的密码不一致");
        return ;
    }

    //发送信号
    Q_EMIT SIG_registerCommit(tel,password,name);


}

void LogineDialog::closeEvent(QCloseEvent *e)
{
    if(QMessageBox::question(this,"退出","是否退出")==QMessageBox::Yes){
        //发一个信号
        Q_EMIT SIG_close();
        //同意关闭事件
        e->accept();
    }else{
        //忽略关闭事件
        e->ignore();
    }
}

