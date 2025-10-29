#include "widget.h"
#include "ui_widget.h"


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    SetDllDirectory(L".\\opencv");


}

Widget::~Widget()
{
    delete ui;
}


void Widget::on_pushButton_clicked()
{
    QString sUrl=ui->lineEdit->text().trimmed();

    if(sUrl=="")
        sUrl=ui->lineEdit->placeholderText();

    qDebug()<<"open : "<<sUrl;

    ui->w->openAuto(sUrl);
    ui->w->resize(640,480);
        ui->w->resizeCamera(640,480);
    ui->w->start(60);

}

