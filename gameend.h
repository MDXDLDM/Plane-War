#ifndef GAMEEND_H
#define GAMEEND_H

#include <QDialog>
#include <choose.h>
#include "gamescene.h"
class GameScene;
class choose;

namespace Ui {
class gameend;
}

class gameend : public QDialog
{
    Q_OBJECT

public:
    explicit gameend(QWidget *parent = 0);
    void setwinorlose(int i);
    void setreturnbackchoose(choose* a);
    void setdestr(GameScene* a);
    ~gameend();
public:
    int winorlose;
    GameScene* destr;
    choose* dot;
public slots:
    void returnbackchoose();
private:
    Ui::gameend *ui;
};

#endif // GAMEEND_H
