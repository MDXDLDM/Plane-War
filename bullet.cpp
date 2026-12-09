#include "bullet.h"
#include "config.h"
#include <QDebug>
bullet::bullet()
{
    //my_bullet.load(Bullet_pic);

}

void bullet::choosemybullet(int i){
    QString newbullet=QString(Bullet_pic).arg(i+8);
    my_bullet.load(newbullet);
    bullet_x=0;
    bullet_y=0;
    bullet_speed=Bullet_speed;
    bullet_rect.setWidth(my_bullet.width());
    bullet_rect.setHeight(my_bullet.height());
    bullet_rect.moveTo(bullet_x,bullet_y);
    judge_exist=1;
    enemy_bullet_speed=Enemy_bullet_speed;
    bulletindex=i;
}
void bullet::chooseenemybullet(int i){
    QString newbullet=QString(Bullet_pic).arg(i);
    my_bullet.load(newbullet);
    bullet_x=0;
    bullet_y=0;
    bullet_speed=Bullet_speed;
    bullet_rect.setWidth(my_bullet.width());
    bullet_rect.setHeight(my_bullet.height());
    bullet_rect.moveTo(bullet_x,bullet_y);
    judge_exist=1;
    enemy_bullet_speed=Enemy_bullet_speed;
    bulletindex=i;
}
void bullet::changeposition(double a,double b){
    if(judge_exist)return;
    else{
        bullet_x=a;
        bullet_y=b;
        bullet_rect.moveTo(bullet_x,bullet_y);
    }
}

int bullet::updateposition(){//己方子弹更新
    if(judge_exist)return 0;
    else{
        //qDebug()<<"self bullet moving";
        if(bullet_y>=0){
            bullet_y-=bullet_speed;
            bullet_rect.moveTo(bullet_x,bullet_y);
            return 0;
        }
        judge_exist=1;
        return 1;
    }
}
int bullet::updateenemyposition(){//敌方子弹更新
    if(judge_exist)return 0;
    else{
        if(bullet_y<=Game_y){
            //qDebug()<<"enemy bullet moving";
            bullet_y+=enemy_bullet_speed;
            bullet_rect.moveTo(bullet_x,bullet_y);
            return 0;
        }
        judge_exist=1;

        return 1;
    }
}

int bullet::getbulletindex(){
    return bulletindex;
}

void bullet::setbossbullet(){
    //qDebug()<<"set";
    my_bullet.load(boss_bullet);
    bullet_x=50+rand()%(400);
    bullet_y=100;
    bullet_rect.setWidth(my_bullet.width());
    bullet_rect.setHeight(my_bullet.height());
    bullet_rect.moveTo(bullet_x,bullet_y);
}
