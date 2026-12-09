#include "choose.h"
#include "ui_choose.h"
#include "ui_gamescene.h"
#include "gamescene.h"
choose::choose(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::choose)
{
    ui->setupUi(this);
    resize(1400,850);
    connect(ui->pushButton,&QPushButton::clicked,this,&choose::choosetrack1);
    connect(ui->pushButton_2,&QPushButton::clicked,this,&choose::choosetrack2);
    connect(ui->pushButton_3,&QPushButton::clicked,this,&choose::choosetrack3);
    connect(ui->pushButton_4,&QPushButton::clicked,this,&choose::choosetrack4);
    connect(ui->pushButton_5,&QPushButton::clicked,this,&choose::choosetrack5);
    connect(ui->pushButton_6,&QPushButton::clicked,this,&choose::returnback);
    //resize(760,760);
    setWindowTitle("选择关卡");
    ui->frame->resize(1400,850);
    ui->pushButton->resize(300,300);
    ui->pushButton_2->resize(300,300);
    ui->pushButton_3->resize(300,300);
    ui->pushButton_4->resize(300,300);
    ui->pushButton_5->resize(300,300);
    ui->pushButton->move(210,100);
    ui->pushButton_2->move(550,100);
    ui->pushButton_3->move(900,100);
    ui->pushButton_4->move(360,450);
    ui->pushButton_5->move(700,450);
    ui->pushButton_6->resize(100,40);
    ui->pushButton_6->move(1200,10);
    //ui->pushButton->setIcon(QIcon());
}


choose::~choose()
{
    delete ui;
}

void choose::choosetrack1(){
    GameScene* game1=new GameScene();
    game1->chooseall(1);
    game1->Boss.setinitial(1);//此处调用chooseall函数原本无错，因为在成员函数里重新load之后导致的初始化不正确会导致游戏无法正常进行，重新初始化即可解决
    game1->setflag(1);
    game1->show();
    setafter(game1);
    this->hide();
}
void choose::choosetrack2(){
    GameScene* game1=new GameScene();
    game1->chooseall(2);
    game1->Boss.setinitial(1);
    game1->setflag(1);
    game1->show();
    setafter(game1);
    this->hide();
}
void choose::choosetrack3(){
    GameScene* game1=new GameScene();
    game1->chooseall(3);
    game1->Boss.setinitial(1);
    game1->setflag(1);
    game1->show();
    setafter(game1);
    this->hide();
}
void choose::choosetrack4(){
    GameScene* game1=new GameScene();
    game1->chooseall(4);
    game1->Boss.setinitial(1);
    game1->setflag(1);
    game1->show();
    setafter(game1);
    this->hide();
}
void choose::choosetrack5(){
    GameScene* game1=new GameScene();
    game1->chooseall(5);
    game1->Boss.setinitial(0);
    game1->setflag(0);
    game1->show();
    setafter(game1);
    this->hide();
}
void choose::setreturnback(gamelogin* a){
    prior=a;
}

void choose::returnback(){//槽函数返回
    prior->show();
    this->~choose();
}

void choose::setafter(GameScene* b){
    gameend* a=new gameend();
    b->settextend(a);
    a->hide();
    a->setdestr(b);
    a->setreturnbackchoose(this);
}

