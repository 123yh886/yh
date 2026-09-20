#ifndef FIREBALL_H
#define FIREBALL_H


class GameWorld;
class Entity;

class Fireball {
public:
    // 向随机方向发射一个火球
    static void fire(GameWorld& world, Entity* player, float damage, float speed,float sizeScale = 1.0f);
};

#endif // FIREBALL_H
