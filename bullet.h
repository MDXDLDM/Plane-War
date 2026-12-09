#ifndef BULLET_H
#define BULLET_H
#include<QPixmap>

class bullet
{
public:
    bullet();
    void changeposition(double a,double b);
    int updateposition();
    int getbulletindex();
    void choosemybullet(int i);
    void chooseenemybullet(int i);
    int updateenemyposition();
    void setbossbullet();
public:
    QPixmap my_bullet;

    double bullet_x;
    double bullet_y;
    int bullet_speed;
    int enemy_bullet_speed;
    bool judge_exist;
    int bulletindex;
    QRect bullet_rect;
};

#endif // BULLET_H
