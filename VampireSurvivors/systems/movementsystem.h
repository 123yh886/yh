#ifndef MOVEMENTSYSTEM_H
#define MOVEMENTSYSTEM_H
#include"ui/gamewidget.h"
#include"systems/animationsystem.h"
#include"components/components.h"
#include <cmath>


class GameWorld;
class MovementSystem {
public:
    static void update(GameWorld& world, float dt);
};


#endif // MOVEMENTSYSTEM_H
