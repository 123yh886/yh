#ifndef WEAPONSYSTEM_H
#define WEAPONSYSTEM_H
#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"
#include "weapons/feijian.h"
#include <cmath>
class GameWorld;
class WeaponSystem
{
public:
    WeaponSystem();
     static void update(GameWorld& world, float dt);
};

#endif // WEAPONSYSTEM_H
