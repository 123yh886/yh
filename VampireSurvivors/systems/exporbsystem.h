#ifndef EXPORBSYSTEM_H
#define EXPORBSYSTEM_H
#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"
#include <cmath>
class GameWorld;
class ExpOrbSystem
{
public:
    ExpOrbSystem();
    static void update(GameWorld& world, float dt);
};

#endif // EXPORBSYSTEM_H
