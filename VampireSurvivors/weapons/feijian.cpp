#include "feijian.h"

feijian::feijian()
{

}
void feijian::fire(GameWorld& world, Entity* player, Entity* target,float angleOffset, float damage , float sizeScale)
{
    auto *player_=player->getComponent<Transform>();
    auto *target_=target->getComponent<Transform>();

    if(!player_||!target_)
    {
        return;
    }
        float dx = target_->x - player_->x;
        float dy = target_->y - player_->y;

//        float len = sqrt(dx * dx + dy * dy);
//        if (len < 0.01f) return;  // 太近不发射
//        float dirX = dx / len;
//        float dirY = dy / len;
        float baseAngle = std::atan2(dy, dx);   // 速度方向的角度
        float angle = baseAngle + angleOffset;  // 加上偏移
        float dirX = std::cos(angle);
        float dirY = std::sin(angle);


        Entity *feijian=world.createEntity();
        feijian->addComponent<Transform>(player_->x,player_->y);
        feijian->addComponent<Velocity>(dirX * 400.0f, dirY * 400.0f);
        feijian->addComponent<CollisionCircle>(25* sizeScale);
        //归属实体ID，总存活时长，已存活时间，伤害
        feijian->addComponent<ProjectileTag>(player->id,2.0f,0.0f,damage);
        feijian->addComponent<RenderData>(":/im/wuq/j.png",100* sizeScale);

}
