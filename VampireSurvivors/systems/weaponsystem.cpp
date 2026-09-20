#include "weaponsystem.h"
#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"
#include "weapons/feijian.h"
#include "weapons/liuxingchui.h"
#include "weapons/fireball.h"
#include <cmath>

static Entity* findNearestEnemy(GameWorld& world, float x, float y)
{
    auto enemies = world.getEntitiesWith<EnemyTag, Transform>();
    Entity* nearest = nullptr;
    float minDistSq = 999999.0f;
    for (Entity* e : enemies) {
        auto* t = e->getComponent<Transform>();
        float dx = t->x - x;
        float dy = t->y - y;
        float distSq = dx*dx + dy*dy;
        if (distSq < minDistSq) {
            minDistSq = distSq;
            nearest = e;
        }
    }
    return nearest;
}

void WeaponSystem::update(GameWorld& world, float dt)
{
    // 先更新所有流星锤（持续旋转效果，不依赖冷却）
    LiuxingChui::update(world, dt);

    // 处理玩家的主动武器（有冷却的）
    auto players = world.getEntitiesWith<PlayerTag, Transform, WeaponContainer>();
    for (Entity* player : players)
    {
        auto* trans = player->getComponent<Transform>();
        auto* container = player->getComponent<WeaponContainer>();

        for (int i = 0; i < container->weapons.size(); ++i)
        {
            Weapon& w = container->weapons[i];

            // 跳过流星锤（因为它不是冷却触发，已经在上面的 update 中处理了）
            if (w.type == WeaponType::liuxingchui)
                continue;

            // 冷却计时
            w.nowcd -= dt;
            if (w.nowcd <= 0.0f)
            {
                w.nowcd = w.cd;   // 重置冷却

                switch (w.type)
                {
                case WeaponType::feijian:
                {
                    Entity* target = findNearestEnemy(world, trans->x, trans->y);
                    if (target)
                    {
                        int count = w.projectileCount;
                        float scatter = w.scatterAngle;
                        float totalSpread = scatter * (count - 1);
                        for (int j = 0; j < count; ++j)
                        {
                            float offset = -totalSpread / 2.0f + j * scatter;
                            feijian::fire(world, player, target, offset, w.damage, w.sizeScale);
                        }
                    }
                    break;
                }
                // 以后添加其他冷却型武器分支
                case WeaponType::fireball:
                {
                    float speed = (w.projectileSpeed > 0) ? w.projectileSpeed : 300.0f;
                    Fireball::fire(world, player, w.damage, speed, w.sizeScale);
                    break;
                }
                default:
                    break;
                }
            }
        }
    }

    // 更新子弹生命周期
    auto bullets = world.getEntitiesWith<ProjectileTag>();
    for (Entity* b : bullets)
    {
        auto* proj = b->getComponent<ProjectileTag>();
        proj->nowtime += dt;
        if (proj->nowtime >= proj->time)
            world.destroyEntity(b->id);
    }
}
