#ifndef BOSS_H
#define BOSS_H
#include "config.h"
#include<QPixmap>
#include "bullet.h"

class boss
{
public:
    boss();
    void setinitial(int i);
    void shoot();
    void up();
    void maintain();
public:
    QPixmap bossplane;
    double bossplane_x;
    double bossplane_y;
    //int bullet_num;
    //int rest_bullet_num;
    //int enemy_bullet_num_alive;
    int bosslife;
    int firerecord;
    int bullettime;
    bool judgehitflag;
    bool exist_real;
    bullet bossbullet;
    QRect bossplane_rect;
};

#endif // BOSS_H
