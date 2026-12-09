#ifndef GAMELOGIN_H
#define GAMELOGIN_H

#include <QDialog>

namespace Ui {
class gamelogin;
}

class gamelogin : public QDialog
{
    Q_OBJECT

public:
    explicit gamelogin(QWidget *parent = 0);
    ~gamelogin();
public slots:
    void loginbuttonclicked();
    void logoutbuttonclicked();
private:
    Ui::gamelogin *ui;
};

#endif // GAMELOGIN_H
