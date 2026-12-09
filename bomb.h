#ifndef BOMB_H
#define BOMB_H
#include "config.h"
#include<QPixmap>
#include<QVector>


class bomb
{
public:
    bomb();
    void updateinfomation();
public:
    QVector<QPixmap> picvec;
    double bomb_x;
    double bomb_y;
    bool judge_bomb;
    int bomb_index;
    int bomb_lasttime;
    int seed;
};

#endif // BOMB_H
