#include "gamescene.h"
#include "gamelogin.h"
#include <QApplication>
#include<QMainWindow>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    gamelogin login1;
    login1.show();

    return a.exec();
}
