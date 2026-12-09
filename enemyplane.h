#ifndef ENEMYPLANE_H
#define ENEMYPLANE_H
#include<QPixmap>
#include "config.h"
#include "bullet.h"
class enemyplane
{
public:
    enemyplane();
    int changeposition();
    void chooseenemyplane(int i);
    void shoot();
public:
    QPixmap enemy_plane;
    double enemy_plane_x;
    double enemy_plane_y;
    int enemy_speed;
    int bullet_num;
    int alive_bullet_num;
    int rest_bullet_num;
    //int enemy_bullet_num_alive;
    bool judge_enemy;
    int firerecord;
    bullet enemyAllbullet[Enemy_bullet_num];
    QRect enemy_plane_rect;
};

#endif // ENEMYPLANE_H
