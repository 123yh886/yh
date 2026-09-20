#ifndef ENEMYSPAWNSYSTEM_H
#define ENEMYSPAWNSYSTEM_H
#include<QRandomGenerator>
class GameWorld;
class EnemySpawnSystem
{
public:
    EnemySpawnSystem();
     static void update(GameWorld& world, float dt);
     static void reset();
};

#endif // ENEMYSPAWNSYSTEM_H
