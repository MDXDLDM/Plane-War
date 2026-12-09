#include "gamelogin.h"
#include "ui_gamelogin.h"
#include "choose.h"
#include "ui_choose.h"
#include "config.h"
#include<QWidget>
#include<QPixmap>
gamelogin::gamelogin(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::gamelogin)
{
    ui->setupUi(this);
    connect(ui->login_game,&QPushButton::clicked,this,&gamelogin::loginbuttonclicked);
    connect(ui->logout_game,&QPushButton::clicked,this,&gamelogin::logoutbuttonclicked);
    resize(1400,850);
    setWindowIcon(QIcon(Game_Icon));
    setWindowTitle("登录");
    //ui->lineEdit->resize(600,50);
    //ui->lineEdit->move(400,50);
    ui->login_game->resize(300,150);
    ui->login_game->move(350,500);
    ui->logout_game->resize(300,150);
    ui->logout_game->move(750,500);
    ui->frame->resize(1400,850);
    //ui->login_game->styleSheet("color:white");

}

gamelogin::~gamelogin()
{
    delete ui;
}

void gamelogin::loginbuttonclicked(){
    choose *Choose=new choose();
    Choose->show();
    Choose->setreturnback(this);
    this->hide();
}

void gamelogin::logoutbuttonclicked(){
    QApplication::quit();
}
