#ifndef CHOOSE_H
#define CHOOSE_H

#include <QDialog>
#include "gamelogin.h"
#include "gamescene.h"
class GameScene;

namespace Ui {
class choose;
}

class choose : public QDialog
{
    Q_OBJECT

public:
    explicit choose(QWidget *parent = 0);

    void setreturnback(gamelogin* a);
    void setafter(GameScene* b);
    ~choose();
public slots:
    void choosetrack1();
    void choosetrack2();
    void choosetrack3();
    void choosetrack4();
    void choosetrack5();
    void returnback();
public:
    gamelogin* prior;
private:
    Ui::choose *ui;
};

#endif // CHOOSE_H
