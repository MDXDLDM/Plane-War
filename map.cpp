#include "map.h"
#include "config.h"
map::map()
{
    mapunder.load(Mapelement);
    mapupper.load(Mapelement);
    mapunder_y=0;
    mapupper_y=-Game_y;
    map_roll_speed=map_speed;
}

void map::choosemap(int i){
    QString newmap=QString(Mapelement).arg(i);
    mapunder.load(newmap);
    mapupper.load(newmap);
}

void map::changemapposition(){
    if(mapunder_y>=Game_y)mapunder_y=0-Game_y;
    else mapunder_y+=map_roll_speed;
    if(mapupper_y>=Game_y)mapupper_y=0-Game_y;
    else mapupper_y+=map_roll_speed;
}
