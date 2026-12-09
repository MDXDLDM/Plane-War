#include "boss.h"
#include <QDebug>
boss::boss()
{
    exist_real=1;
    bossbullet.judge_exist=1;
}

void boss::setinitial(int i){
    if(i==0){
        bossplane.load(boss_icon);
        bossplane_x=5;
        bossplane_y=0;
        bosslife=300;
        firerecord=0;
        bullettime=0;
        bossplane_rect.setWidth(bossplane.width());
        bossplane_rect.setHeight(bossplane.height());
        bossplane_rect.moveTo(bossplane_x,bossplane_y);
        exist_real=0;
        judgehitflag=0;
    }
}
void boss::up(){
    if(bosslife<=0)exist_real=1;
    shoot();
    maintain();
}
void boss::maintain(){
    if(bossbullet.judge_exist==0)bullettime++;
    if(bullettime>=boss_time)bossbullet.judge_exist=1;
}

void boss::shoot(){
    ++firerecord;
    if(firerecord>=boss_fire_record){
        firerecord=0;
        bullettime=0;
        if(bosslife>0){
            //qDebug()<<"create";
            bossbullet.judge_exist=0;
            judgehitflag=1;
            bossbullet.setbossbullet();
        }
    }
    return;
}
