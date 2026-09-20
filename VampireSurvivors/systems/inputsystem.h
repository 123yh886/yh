#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include <QMainWindow>
#include<QEvent>
#include<QKeyEvent>
class InputSystem : public QMainWindow
{
    Q_OBJECT
public:
    explicit InputSystem(QWidget *parent = nullptr);



signals:

};

#endif // INPUTSYSTEM_H
