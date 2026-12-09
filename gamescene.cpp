#include "gamescene.h"
#include "ui_gamescene.h"
#include "config.h"
#include "gameend.h"
#include<QTimer>
#include<QPixmap>
#include<QPainter>
#include<QKeyEvent>
#include<QMouseEvent>
#include<ctime>
#include<QDebug>
#include<QSound>
GameScene::GameScene(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::GameScene)
{
    ui->setupUi(this);

    //test.judge_exist=0;
    //test.changeposition(100.0,100.0);
    initScene();
    game_timer.setInterval(Game_fps);
    playGame();
}

GameScene::~GameScene()
{
    delete ui;
}

void GameScene::initScene(){
    if(judgeflag==0)my_plane.life=my_Plane_life2;
    setFixedSize(Game_x,Game_y);
    setWindowIcon(QIcon(Game_Icon));
    setWindowTitle("飞机大战");
    //liferect.setWidth(300);
    //liferect.setHeight(40);
    //liferect.setX(0);
    //liferect.setY(20);
    ui->pushButton->move(0,10);
    ui->pushButton->resize(300,40);
    erecorder=0;
    restnum=Enemy_num;
    restnumalive=Enemy_num;
    QSound::play(SOUND_BACKGROUND);
    srand((unsigned int)time(NULL));
}

void GameScene::playGame(){
    game_timer.start();
    connect(&game_timer,&QTimer::timeout,[=](){
        enemytoscene();
        updateAll();
        update();
        judge_end(); 
        collisionjudge();
    });
}

void GameScene::updateAll(){
    gamemap.changemapposition();
    for(int i=0;i<Bullet_num;i++){
        int j=my_plane.Allbullet[i].updateposition();
        if(j)--my_plane.restbulletnum;
    }
    for(int k=0;k<Enemy_num;k++){
        for(int j=0;j<totalenemy[k].alive_bullet_num;j++){
            int m=totalenemy[k].enemyAllbullet[j].updateenemyposition();
            if(m)--totalenemy[k].alive_bullet_num;
        }
    }
    for(int i=0;i<Enemy_num;i++){
        int j=totalenemy[i].changeposition();
        if(j)--restnumalive;//此处是通过敌机到达地图末位减少alive数，若碰撞减少需再另alive--/可设置困难模式
    }
    for(int i=0;i<Bomb_num;i++){
        if(bomb_all[i].judge_bomb==0){
            bomb_all[i].updateinfomation();
        }
    }
    Boss.up();
}

void GameScene::paintEvent(QPaintEvent* e){
    QPainter mappainter(this);
    //mappainter.fillRect(liferect,QColor(0,255,0));
    //mappainter.drawPixmap(test.bullet_x,test.bullet_y,test.my_bullet);
    //mappainter.drawRect(liferect);
    mappainter.drawPixmap(0,gamemap.mapunder_y,gamemap.mapunder);
    mappainter.drawPixmap(0,gamemap.mapupper_y,gamemap.mapupper);
    mappainter.drawPixmap(my_plane.plane_x,my_plane.plane_y,my_plane.player_plane);
    //qDebug()<<"paint";
    for(int i=0;i<Enemy_num;i++){
        if(totalenemy[i].judge_enemy==0){
            //if(restnumalive<=2)qDebug()<<"painting";
            //qDebug()<<"painting";检测是否painting
            //if(i==0||restnumalive==1)qDebug()<<totalenemy[i].enemy_plane_y<<totalenemy[i].judge_enemy;
            mappainter.drawPixmap(totalenemy[i].enemy_plane_x,totalenemy[i].enemy_plane_y,totalenemy[i].enemy_plane);
            for(int j=0;j<totalenemy[i].alive_bullet_num;j++){
                //qDebug()<<"test";
                if(totalenemy[i].enemyAllbullet[j].judge_exist==0){
                    //qDebug()<<"draw";
                    mappainter.drawPixmap(totalenemy[i].enemyAllbullet[j].bullet_x,totalenemy[i].enemyAllbullet[j].bullet_y,totalenemy[i].enemyAllbullet[j].my_bullet);
                }
            }
        }
    }
    for(int i=0;i<Bullet_num;i++){
        if(my_plane.Allbullet[i].judge_exist==0){
            mappainter.drawPixmap(my_plane.Allbullet[i].bullet_x,my_plane.Allbullet[i].bullet_y,my_plane.Allbullet[i].my_bullet);
        }
    }
    for(int i=0;i<Bomb_num;i++){
        if(bomb_all[i].judge_bomb==0){
            mappainter.drawPixmap(bomb_all[i].bomb_x,bomb_all[i].bomb_y,bomb_all[i].picvec[bomb_all[i].bomb_index]);
        }
    }
    if(Boss.exist_real==0){
        mappainter.drawPixmap(Boss.bossplane_x,Boss.bossplane_y,Boss.bossplane);
        if(Boss.bossbullet.judge_exist==0){
            //qDebug()<<"calleddraw";
            mappainter.drawPixmap(Boss.bossbullet.bullet_x,Boss.bossbullet.bullet_y,Boss.bossbullet.my_bullet);
        }
    }

}
void GameScene::keyPressEvent(QKeyEvent *event){
    double currentx=my_plane.plane_x;
    double currenty=my_plane.plane_y;
    if(event->key()==Qt::Key_A&&currentx>=0)currentx-=Plane_move_speed;
    if(event->key()==Qt::Key_D&&currentx<=Game_x-my_plane.player_plane.width())currentx+=Plane_move_speed;
    if(event->key()==Qt::Key_W&&currenty>=Game_y-my_plane.player_plane.height()*2)currenty-=Plane_move_speed;
    if(event->key()==Qt::Key_S&&currenty<Game_y-my_plane.player_plane.height())currenty+=Plane_move_speed;
    my_plane.changeposition(currentx,currenty);

}

void GameScene::mousePressEvent(QMouseEvent *event){
    if(event->button()==Qt::LeftButton&&my_plane.restbulletnum!=0){
        double currentx=my_plane.plane_x+my_plane.player_plane.width()*0.5;
        my_plane.Allbullet[my_plane.restbulletnum-1].judge_exist=0;
        my_plane.Allbullet[my_plane.restbulletnum-1].changeposition(currentx-10,my_plane.plane_y);
        --my_plane.restbulletnum;
        //qDebug()<<restnum<<" "<<restnumalive;
    }
}

void GameScene::enemytoscene(){
    ++erecorder;
    if(erecorder<Enemy_interval){
        return;
    }
    erecorder=0;
    if(restnum){
        //qDebug()<<"releasing";
        totalenemy[restnum-1].judge_enemy=0;
        --restnum;
        //if(restnum==0)qDebug()<<totalenemy[restnum-1].judge_enemy;
        //qDebug()<<restnum<<" "<<restnumalive;
        //--restnum;此处应该先让敌机消失才能让restnum--，否则会导致敌机无法画出//或者引入第二个变量
    }
    return;
}

void GameScene::collisionjudge(){
    for(int i=0;i<restnumalive;i++){
        if(totalenemy[i].judge_enemy==0){
            //qDebug()<<"judge";
            for(int j=0;j<my_plane.bullet_num;j++)//注意此处可优化效率
            {
                if(my_plane.Allbullet[j].judge_exist==0){
                    //qDebug()<<"judge2";
                    //qDebug()<<totalenemy[i].enemy_plane_rect.x()<<"    "<<totalenemy[i].enemy_plane_rect.y();
                    //qDebug()<<my_plane.Allbullet[j].bullet_rect.x()<<"      "<<my_plane.Allbullet[j].bullet_rect.y();
                    if(totalenemy[i].enemy_plane_rect.intersects(my_plane.Allbullet[j].bullet_rect)){
                        //qDebug()<<"collision";
                        my_plane.Allbullet[j].judge_exist=1;
                        totalenemy[i].judge_enemy=1;
                        --restnumalive;
                        --my_plane.restbulletnum;
                        //QSound::play(SOUND_BOMB);
                        for(int k=0;k<Bomb_num;k++){
                            if(bomb_all[k].judge_bomb){
                                bomb_all[k].judge_bomb=0;
                                bomb_all[k].bomb_x=totalenemy[i].enemy_plane_x;
                                bomb_all[k].bomb_y=totalenemy[i].enemy_plane_y;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    for(int i=0;i<restnumalive;i++){
        if(totalenemy[i].judge_enemy==0){
            for(int j=0;j<totalenemy[i].alive_bullet_num;j++){
                if(totalenemy[i].enemyAllbullet[j].judge_exist==0){
                    if(my_plane.plane_rect.intersects(totalenemy[i].enemyAllbullet[j].bullet_rect)){
                        totalenemy[i].enemyAllbullet[j].judge_exist=1;
                        --totalenemy[i].alive_bullet_num;
                        my_plane.life-=totalenemy[i].enemyAllbullet[j].getbulletindex();
                        ui->pushButton->resize(3*my_plane.life,40);
                        //liferect.setWidth(liferect.width()-3*totalenemy[i].enemyAllbullet[j].getbulletindex());
                        //qDebug()<<my_plane.life;
                    }
                }
            }
        }
    }
    for(int i=0;i<my_plane.bullet_num;i++){
        if(my_plane.Allbullet[i].judge_exist==0){
            if(my_plane.Allbullet[i].bullet_rect.intersects(Boss.bossplane_rect)&&Boss.exist_real==0){
                --my_plane.restbulletnum;
                Boss.bosslife-=2*my_plane.Allbullet[i].getbulletindex();
                my_plane.Allbullet[i].judge_exist=1;
                //QSound::play(SOUND_BOMB);
                for(int k=0;k<Bomb_num;k++){
                    if(bomb_all[k].judge_bomb){
                        bomb_all[k].judge_bomb=0;
                        bomb_all[k].bomb_x=my_plane.Allbullet[i].bullet_x;
                        bomb_all[k].bomb_y=my_plane.Allbullet[i].bullet_y;
                        break;
                    }
                }
            }
        }
    }
    if(my_plane.plane_rect.intersects(Boss.bossbullet.bullet_rect)){
        //qDebug()<<"called";
        if(Boss.judgehitflag==1){
            //qDebug()<<"decreased";
            my_plane.life-=20;
            Boss.judgehitflag=0;
            ui->pushButton->resize(3*my_plane.life,40);
        }

    }
}

void GameScene::chooseall(int i){
    gamemap.choosemap(i);
    my_plane.choosemyplane(i);
    for(int j=0;j<my_plane.bullet_num;j++){
        my_plane.Allbullet[j].choosemybullet(i);
    }
    for(int j=0;j<Enemy_num;j++){
        int randi=i+rand()%(2+1);
        totalenemy[j].chooseenemyplane(randi);
        for(int k=0;k<Enemy_bullet_num;k++){
            totalenemy[j].enemyAllbullet[k].chooseenemybullet(randi);
        }
    }
}
void GameScene::settextend(gameend* endwo){
    tip=endwo;
}

void GameScene::judge_end(){
    if(restnumalive==0){
        if(judgeflag==1){//此处误将1和0内容写反
            //qDebug()<<"win1called"<<" "<<judgeflag;
            game_timer.stop();
            tip->setwinorlose(0);
            tip->show();
        }
        else{
            if(Boss.bosslife<=0){
                //qDebug()<<"win2called";
                game_timer.stop();
                tip->setwinorlose(0);
                tip->show();
            }
        }

    }
    else if(my_plane.life<=0){
        //qDebug()<<"losecalled"<<restnumalive;
        game_timer.stop();
        tip->setwinorlose(1);
        tip->show();

    }
}

void GameScene::setflag(int i){
    judgeflag=i;
}
