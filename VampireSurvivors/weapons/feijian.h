#ifndef FEIJIAN_H
#define FEIJIAN_H

#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"
#include <cmath>   // 用于 sqrt
class GameWorld;
class Entity;
class feijian
{
public:
    feijian();
    static void fire(GameWorld& world, Entity* player, Entity* target,float angleOffset = 0.0f, float damage = 10.0f, float sizeScale = 1.0f);
};

#endif // FEIJIAN_H
