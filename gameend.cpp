#include "gameend.h"
#include "ui_gameend.h"
#include "gamescene.h"
#include "choose.h"
#include<QApplication>
gameend::gameend(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::gameend)
{
    ui->setupUi(this);
    connect(ui->pushButton,&QPushButton::clicked,this,gameend::returnbackchoose);
    resize(400,400);
    setWindowTitle("提示");
    setWindowIcon(QIcon(":/res/game.ico"));
    ui->frame->hide();
    ui->frame_2->hide();
    ui->label->resize(200,100);
    ui->label->move(100,100);
    ui->pushButton->resize(100,50);
    ui->pushButton->move(150,250);
    ui->pushButton->setText("退出");  
}

gameend::~gameend()
{
    delete ui;
}

void gameend::setwinorlose(int i){
    winorlose=i;
    if(winorlose==0){
        //ui->frame->show();
        ui->label->setText("闯关成功");
    }
    else{
        //ui->frame_2->show();
        ui->label->setText("闯关失败");
    }
}

void gameend::setreturnbackchoose(choose* a){
    dot=a;
}
void gameend::setdestr(GameScene *a){
    destr=a;
}

void gameend::returnbackchoose(){
    dot->show();
    destr->~GameScene();
    this->~gameend();
}
