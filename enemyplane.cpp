#include "enemyplane.h"
#include<random>
#include<QDebug>
enemyplane::enemyplane()
{
    //enemy_plane.load(Enemy_plane_pic);
}
void enemyplane::chooseenemyplane(int i){
    QString newenemyplane=QString(Enemy_plane_pic).arg(i);
    enemy_plane.load(newenemyplane);
    enemy_plane_rect.setWidth(enemy_plane.width());
    enemy_plane_rect.setHeight(enemy_plane.height());
    enemy_plane_x=rand()%(Game_x-enemy_plane.width());
    //enemy_plane_x=Game_x*0.5;
    enemy_plane_y=-enemy_plane.height();
    enemy_plane_rect.moveTo(enemy_plane_x,enemy_plane_y);
    judge_enemy=1;
    rest_bullet_num=Enemy_bullet_num;
    alive_bullet_num=Enemy_bullet_num;
    firerecord=0;
    enemy_speed=Enemy_plane_speed;
    bullet_num=Enemy_bullet_num;
}

int enemyplane::changeposition(){
    if(judge_enemy==0){
        if(enemy_plane_y<=Game_y){
            shoot();
            enemy_plane_y+=enemy_speed;
            enemy_plane_rect.moveTo(enemy_plane_x,enemy_plane_y);
            //qDebug()<<"changing";
            return 0;
        }
        //qDebug()<<"called";
        judge_enemy=1;
        return 1;
    }
}

void enemyplane::shoot(){
    ++firerecord;
    //qDebug()<<firerecord;
    if(firerecord>=Enemy_fire_interval){
        firerecord=0;
        if(rest_bullet_num){
            //qDebug()<<"create enemy bullet";
            enemyAllbullet[rest_bullet_num-1].judge_exist=0;
            enemyAllbullet[rest_bullet_num-1].changeposition(enemy_plane_x+enemy_plane.width()*0.5-10,enemy_plane_y);
            --rest_bullet_num;
        }
    }
    return;
}
