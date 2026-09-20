#include "damagesystem.h"
#include "ui/gamewidget.h"
#include <QDialog>

DamageSystem::DamageSystem()
{

}

void DamageSystem::update(GameWorld& world, float dt)
{
    // ============ 第一部分：子弹（飞剑/火球）与敌人的碰撞 ============
    // 获取所有投射物（飞剑、火球等），它们需要有位置和碰撞体积
    auto feijian = world.getEntitiesWith<ProjectileTag, Transform, CollisionCircle>();
    // 获取所有敌人，它们需要有位置、碰撞体积和生命值
    auto enemy = world.getEntitiesWith<EnemyTag, Transform, CollisionCircle, Health>();

    // 遍历每一个投射物
    for (auto *f : feijian)
    {
        // 获取投射物的三个关键组件
        auto *f_p = f->getComponent<ProjectileTag>();   // 子弹数据（伤害、已命中敌人等）
        auto *f_t = f->getComponent<Transform>();       // 子弹位置
        auto *f_c = f->getComponent<CollisionCircle>(); // 子弹碰撞半径

        // 遍历每一个敌人，检查是否与当前子弹碰撞
        for (auto *e : enemy)
        {
            // 如果这个敌人已经被这颗子弹打中过，跳过（防止穿透时重复伤害同一敌人）
            if (f_p->hitEnemies.contains(e->id))
                continue;

            // 获取敌人的组件
            auto *e_e = e->getComponent<EnemyTag>();        // 敌人数据
            auto *e_t = e->getComponent<Transform>();       // 敌人位置
            auto *e_c = e->getComponent<CollisionCircle>(); // 敌人碰撞半径
            auto *e_h = e->getComponent<Health>();          // 敌人生命

            // 圆形碰撞检测：判断子弹和敌人是否相交
            if (GameWorld::checkCircleCollision(f_t->x, f_t->y, f_c->radius,
                                                 e_t->x, e_t->y, e_c->radius))
            {
                // 碰撞了：对敌人造成伤害
                e_h->takeDamage(f_p->damage);
                // 记录这个敌人已经被这颗子弹打中，防止同一颗子弹反复伤害同一敌人
                f_p->hitEnemies.insert(e->id);
                // 注意：这里没有销毁子弹，也没有break，所以子弹可以穿透多个敌人
                Entity* player = world.getPlayer(0);
                if (player)
                {
                    auto* score = player->getComponent<Score>();
                    if (score)
                    {
                        score->damageDealt += f_p->damage;         // 累计伤害
                    }
                }
            }
        }
    }

    // ============ 第二部分：敌人死亡处理 ============
    // 遍历所有敌人，检查是否有死亡的
    for (auto *e : enemy)
    {
        auto *e_h = e->getComponent<Health>();    // 敌人生命
        auto *e_t = e->getComponent<Transform>(); // 敌人位置
        auto *e_e = e->getComponent<EnemyTag>();  // 敌人数据（经验值等）

        // 如果敌人血量归零
        if (!e_h->isAlive())
        {
            // 获取玩家实体，用于加分
            Entity* player = world.getPlayer(0);
            if (player)
            {
                auto* score = player->getComponent<Score>();
                if (score)
                {
                    score->killCount++;                    // 击杀数+1
                    score->totalScore += e_e->exp;         // 总分增加该敌人的经验值
                }
            }

            // 在敌人死亡位置创建经验球
            Entity *exp = world.createEntity();
            exp->addComponent<Transform>(e_t->x, e_t->y);          // 经验球位置
            exp->addComponent<ExpOrbTag>(e_e->exp);                // 经验值
            exp->addComponent<RenderData>(0, 255, 0, 20);          // 颜色兜底（绿色）
            exp->addComponent<RenderData>(":/dt/img/dt/ls.png", 20); // 经验球贴图（覆盖上面的颜色）
            // 销毁敌人实体
            world.destroyEntity(e->id);
        }
    }

    // ============ 第三部分：敌人与玩家的碰撞 ============
    // 获取玩家实体
    Entity* player = world.getPlayer(0);

    if (player)
    {
        // 获取玩家的位置、碰撞半径和生命
        auto *p_t = player->getComponent<Transform>();
        auto *p_c = player->getComponent<CollisionCircle>();
        auto *p_h = player->getComponent<Health>();

        // 遍历所有敌人，检查是否与玩家碰撞
        for (auto *e : enemy)
        {
            auto *e_t = e->getComponent<Transform>();       // 敌人位置
            auto *e_c = e->getComponent<CollisionCircle>(); // 敌人碰撞半径
            auto *e_h = e->getComponent<Health>();          // 敌人生命
            auto *e_e = e->getComponent<EnemyTag>();        // 敌人数据（伤害值）

            // 圆形碰撞检测
            if (GameWorld::checkCircleCollision(p_t->x, p_t->y, p_c->radius,
                                                 e_t->x, e_t->y, e_c->radius))
            {
                // 持续伤害：敌人每秒伤害 × 帧间隔
                p_h->takeDamage(e_e->damage * dt);
            }
        }

        // 检查玩家是否死亡（死亡处理在 GameWidget2::gameLoop 中做）
        if (!p_h->isAlive())
        {
            // 这里留空，死亡弹窗由 GameWidget2 处理
        }
    }

    // ============ 第四部分：流星锤伤害 ============
    // 每帧更新所有敌人的流星锤独立冷却
    for (Entity* enemyEntity : enemy)
    {
        auto* enemyTag = enemyEntity->getComponent<EnemyTag>();
        if (enemyTag->meteorHitCooldown > 0.0f)
        {
            enemyTag->meteorHitCooldown -= dt;   // 冷却递减
        }
    }

    // 获取所有流星锤实体（有 OrbitWeaponTag 的实体）
    auto orbitWeapons = world.getEntitiesWith<OrbitWeaponTag, Transform, CollisionCircle>();

    // 重新获取玩家位置（用于计算击退方向）
    if (!player) return;
    auto* playerTrans = player->getComponent<Transform>();

    // 遍历每一个流星锤
    for (Entity* orb : orbitWeapons)
    {
        auto* orbTag = orb->getComponent<OrbitWeaponTag>();  // 流星锤数据（伤害等）
        auto* orbTrans = orb->getComponent<Transform>();     // 流星锤位置
        auto* orbCollider = orb->getComponent<CollisionCircle>(); // 流星锤碰撞半径

        // 遍历所有敌人，检查是否与流星锤碰撞
        for (Entity* enemyEntity : enemy)
        {
            auto* enemyTrans = enemyEntity->getComponent<Transform>();       // 敌人位置
            auto* enemyCollider = enemyEntity->getComponent<CollisionCircle>(); // 敌人碰撞半径
            auto* enemyHealth = enemyEntity->getComponent<Health>();          // 敌人生命
            auto* enemyTag = enemyEntity->getComponent<EnemyTag>();           // 敌人数据（冷却）

            // 碰撞检测
            if (GameWorld::checkCircleCollision(
                    orbTrans->x, orbTrans->y, orbCollider->radius,
                    enemyTrans->x, enemyTrans->y, enemyCollider->radius))
            {
                // 检查该敌人的独立冷却：只有冷却结束才能再次被流星锤击中
                if (enemyTag->meteorHitCooldown <= 0.0f)
                {
                    // 造成伤害
                    enemyHealth->takeDamage(orbTag->damage);
                    Entity* player = world.getPlayer(0);
                    if (player)
                    {
                        auto* score = player->getComponent<Score>();
                        if (score)
                        {
                            score->damageDealt += orbTag->damage;         // 累计伤害
                        }
                    }
                    // 重置该敌人的冷却
                    enemyTag->meteorHitCooldown = enemyTag->meteorHitCooldownMax;

                    // ===== 击退效果：将敌人推离玩家 =====
                    // 计算从玩家指向敌人的方向
                    float dx = enemyTrans->x - playerTrans->x;
                    float dy = enemyTrans->y - playerTrans->y;
                    float len = std::sqrt(dx * dx + dy * dy);

                    if (len > 0.01f)
                    {
                        float knockbackDist = 70.0f;  // 击退距离（像素）
                        // 沿方向推开敌人
                        enemyTrans->x += (dx / len) * knockbackDist;
                        enemyTrans->y += (dy / len) * knockbackDist;

                        // 边界限制：防止敌人被推出地图
                        int mapW = world.tileMap().pixelWidth();
                        int mapH = world.tileMap().pixelHeight();
                        if (enemyTrans->x < 0) enemyTrans->x = 0;
                        if (enemyTrans->x > mapW) enemyTrans->x = mapW;
                        if (enemyTrans->y < 0) enemyTrans->y = 0;
                        if (enemyTrans->y > mapH) enemyTrans->y = mapH;
                    }
                }
                // 注意：没有 break，所以同一流星锤可以同时伤害多个敌人
            }
        }
    }
}
