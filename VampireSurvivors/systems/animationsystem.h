#ifndef ANIMATIONSYSTEM_H
#define ANIMATIONSYSTEM_H

class GameWorld;
class AnimationSystem
{
public:
    AnimationSystem();
    static void update(GameWorld& world, float dt);
};

#endif // ANIMATIONSYSTEM_H
