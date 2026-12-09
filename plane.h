#ifndef PLANE_H
#define PLANE_H
#include<QPixmap>
#include<QPainter>
#include "bullet.h"
#include "config.h"
class Plane
{
public:
    Plane();
    //void shoot();
    void changeposition(double a,double b);
    void choosemyplane(int i);
public:
    QPixmap player_plane;
    double plane_x;
    double plane_y;
    int bullet_num;
    int restbulletnum;
    int life;
    bullet Allbullet[Bullet_num];
    QRect plane_rect;
};

#endif // PLANE_H
