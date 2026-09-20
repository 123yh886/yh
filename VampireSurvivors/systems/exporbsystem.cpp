#include "exporbsystem.h"

ExpOrbSystem::ExpOrbSystem()
{

}

void ExpOrbSystem::update(GameWorld& world, float dt)
{
    Entity* player = world.getPlayer(0);
    if(!player)
    {
        return;
    }
    auto * pt=player->getComponent<Transform>();
    auto * pe=player->getComponent<Experience>();

    auto exp=world.getEntitiesWith<Transform,ExpOrbTag>();
    for(auto *exp_ :exp)
    {
        auto *expt=exp_->getComponent<Transform>();
        auto *expe=exp_->getComponent<ExpOrbTag>();

        float X=(expt->x-pt->x)*(expt->x-pt->x);
        float Y=(expt->y-pt->y)*(expt->y-pt->y);
        float r=sqrt(X+Y);
        if(r<pe->pickupRange)
        {
            float v=500.0f;
            expt->x=expt->x+(pt->x-expt->x)/r*dt*v;
            expt->y=expt->y+(pt->y-expt->y)/r*dt*v;
        }
        if(r<=20)
        {
            pe->nowexp=pe->nowexp+expe->exp*pe->expMultiplier;
            world.destroyEntity(exp_->id);
        }

    }

}
