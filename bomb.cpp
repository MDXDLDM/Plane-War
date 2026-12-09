#include "bomb.h"
#include<QDebug>
bomb::bomb()
{
    for(int i=0;i<Bomb_maxindex;i++){
        QString str=QString(Bomb_pic).arg(i);
        picvec.push_back(QPixmap(str));
    }
    bomb_x=0;
    bomb_y=0;
    judge_bomb=1;
    bomb_index=0;
    bomb_lasttime=0;
    seed=0;
}

void bomb::updateinfomation(){
    if(judge_bomb)return;
    if(seed==0){
        bomb_index=rand()%(Bomb_maxindex-1);
        ++seed;
    }
    ++bomb_lasttime;
    if(bomb_lasttime>=Bomb_last){
        judge_bomb=1;
        seed=0;
        bomb_lasttime=0;
    }
    return;
}
