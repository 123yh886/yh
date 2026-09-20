#include "fireball.h"
#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"
#include <QRandomGenerator>
#include <cmath>

void Fireball::fire(GameWorld& world, Entity* player, float damage, float speed,float sizeScale)
{
    auto* playerTrans = player->getComponent<Transform>();
    if (!playerTrans) return;

    // 随机方向角度
    float angle = QRandomGenerator::global()->generateDouble() * 2.0f * M_PI;
    float dirX = std::cos(angle);
    float dirY = std::sin(angle);

    // 创建火球实体
    Entity* fireball = world.createEntity();
    fireball->addComponent<Transform>(playerTrans->x, playerTrans->y);
    fireball->addComponent<Velocity>(dirX * speed, dirY * speed);
    fireball->addComponent<CollisionCircle>(130.0f* sizeScale);   // 火球碰撞半径

    auto* proj = fireball->addComponent<ProjectileTag>();
    proj->id = player->id;
    proj->time = 3.0f;        // 存活3秒
    proj->nowtime = 0.0f;
    proj->damage = damage;

    // 使用火球图片或颜色
    fireball->addComponent<RenderData>(":/im/wuq/hq.png", 300.0f* sizeScale);

}
