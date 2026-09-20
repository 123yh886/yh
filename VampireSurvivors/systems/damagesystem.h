#ifndef DAMAGESYSTEM_H
#define DAMAGESYSTEM_H

#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"
class GameWorld;
class DamageSystem
{
public:
    DamageSystem();
    static void update(GameWorld& world, float dt);

};

#endif // DAMAGESYSTEM_H
