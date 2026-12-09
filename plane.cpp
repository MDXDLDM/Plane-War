#include "plane.h"
#include "config.h"
#include "bullet.h"
#include <QDebug>
Plane::Plane()
{
    //player_plane.load(Plane_pic);

}
void Plane::choosemyplane(int i){
    QString newmyplane=QString(Plane_pic).arg(i);
    //qDebug()<<"choose";
    player_plane.load(newmyplane);
    //qDebug()<<"load";
    plane_x=Game_x*0.5-player_plane.width()*0.5;
    plane_y=Game_y-player_plane.height();
    plane_rect.setWidth(player_plane.width());
    plane_rect.setHeight(player_plane.height());
    plane_rect.moveTo(plane_x,plane_y);
    bullet_num=Bullet_num;
    restbulletnum=Bullet_num;
    life=my_Plane_life;
}

//void Plane::shoot(){
//
//}

void Plane::changeposition(double a,double b){
    plane_x=a;
    plane_y=b;
    plane_rect.moveTo(plane_x,plane_y);
}
