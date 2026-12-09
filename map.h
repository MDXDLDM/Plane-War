#ifndef MAP_H
#define MAP_H
#include<QPixmap>

class map
{
public:
    map();
    void choosemap(int i);
    void changemapposition();
public:
    //上下两个地图
    QPixmap mapunder;
    QPixmap mapupper;
    //y坐标
    int mapunder_y;
    int mapupper_y;
    //speed
    int map_roll_speed;
};

#endif // MAP_H
