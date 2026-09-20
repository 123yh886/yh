#include "liuxingchui.h"
#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"
#include <cmath>

void LiuxingChui::createWeapon(GameWorld& world, Entity* player, int count, float radius, float speed, float damage, float sizeScale)
{
    auto* playerTrans = player->getComponent<Transform>();
    if (!playerTrans) return;

    for (int i = 0; i < count; ++i) {
        Entity* orb = world.createEntity();
        orb->addComponent<Transform>(playerTrans->x, playerTrans->y);
        orb->addComponent<CollisionCircle>(15.0f* sizeScale);
        orb->addComponent<RenderData>(":/im/wuq/lxc.png", 80.0f* sizeScale);
        auto* tag = orb->addComponent<OrbitWeaponTag>();
        tag->ownerId = player->id;
        tag->damage = damage;
        tag->radius = radius*sizeScale;
        tag->speed = speed;
        tag->angle = (2.0f * M_PI * i) / count; // 均匀分布角度
    }
}

void LiuxingChui::update(GameWorld& world, float dt)
{
    // 获取玩家位置
    Entity* player = world.getPlayer(0);
    if (!player) return;
    auto* playerTrans = player->getComponent<Transform>();
    if (!playerTrans) return;

    // 更新所有流星锤实体的角度和位置
    auto orbs = world.getEntitiesWith<OrbitWeaponTag, Transform>();
    for (Entity* orb : orbs) {
        auto* orbTag = orb->getComponent<OrbitWeaponTag>();
        auto* orbTrans = orb->getComponent<Transform>();
        orbTag->angle += orbTag->speed * dt;
        if (orbTag->angle > 2.0f * M_PI) orbTag->angle -= 2.0f * M_PI;
        orbTrans->x = playerTrans->x + cos(orbTag->angle) * orbTag->radius;
        orbTrans->y = playerTrans->y + sin(orbTag->angle) * orbTag->radius;
    }
}
