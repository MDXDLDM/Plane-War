#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QWidget>
#include "map.h"
#include "plane.h"
#include "enemyplane.h"
#include "bomb.h"
#include"choose.h"
#include "gameend.h"
#include "boss.h"
#include<QTimer>
class gameend;
class boss;
namespace Ui {
class GameScene;
}

class GameScene : public QWidget
{
    Q_OBJECT

public:
    explicit GameScene(QWidget *parent = 0);
    ~GameScene();
    void initScene();
    void playGame();
    void updateAll();
    void paintEvent(QPaintEvent* e);
    void keyPressEvent(QKeyEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void enemytoscene();
    void collisionjudge();
    void chooseall(int i);
    void judge_end();
    void settextend(gameend* end);
    void setflag(int i);
    //void choosemap(int i);
public:
    QTimer game_timer;
    map gamemap;
    Plane my_plane;
    enemyplane totalenemy[Enemy_num];
    int erecorder;
    int restnum;
    int restnumalive;
    bomb bomb_all[Bomb_num];
    //QRect liferect;
    gameend* tip;
    //bullet test;
    boss Boss;
    bool judgeflag;//用于判断获胜条件
private:
    Ui::GameScene *ui;
};

#endif // GAMESCENE_H
