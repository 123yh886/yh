#include "enemyspawnsystem.h"
#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"
#include <cmath>
#include <random>
#include <QtMath>
#include <QtDebug>

// 文件作用域全局变量，用于保存刷怪状态（可被 reset 重置）
static float g_spawnTimer = 0.0f;
static float g_waveTimer = 0.0f;
static int g_wave = 1;
static float g_bossTimer = 0.0f;
static bool g_boss15Spawned = false;
static bool g_boss30Spawned = false;

Entity* createEnemy(GameWorld& world, float x, float y, float v, float h, EnemyType type, int exp);

EnemySpawnSystem::EnemySpawnSystem() {}

void EnemySpawnSystem::update(GameWorld& world, float dt)
{
    g_spawnTimer += dt;
    g_waveTimer += dt;
    g_bossTimer += dt;

    float spawnInterval = 2.0f;
    const float waveDuration = 30.0f;

    if (g_waveTimer >= waveDuration) {
        g_wave++;
        g_waveTimer -= waveDuration;
        spawnInterval = 2.0f - g_wave * 0.1f;
        if (spawnInterval < 0.01f) spawnInterval = 0.01f;
    }

    if (g_spawnTimer >= spawnInterval) {
        g_spawnTimer = 0.0f;

        Entity* player = world.getPlayer(0);
        if (!player) return;
        auto* play = player->getComponent<Transform>();

        int enemyCount = 2 + g_wave;
        float v = 60 + g_wave * 8;
        if (v > 250&&g_wave<=40) v = 250;
        int exp = g_wave * 5;
        float h = g_wave * 50;
        if(g_wave>15)h = g_wave * 150;
        if(g_wave>45)h = g_wave * 1500;
        if(g_wave>55)h = g_wave * 15000;
        if(g_wave>65)h = g_wave * 150000;
        if(g_wave>75)h = g_wave * 1500000;


        // 生成普通敌人 g
        for (int i = 0; i < enemyCount; ++i) {
            double angle = QRandomGenerator::global()->generateDouble() * 2.0 * M_PI;
            float distance = QRandomGenerator::global()->bounded(800, 1000);
            float x_e = play->x + cos(angle) * distance;
            float y_e = play->y + sin(angle) * distance;
            if (g_wave < 30) createEnemy(world, x_e, y_e, v, h, EnemyType::g, exp);
        }
        // 生成 fh 蝙蝠
        for (int i = 0; i < enemyCount; ++i) {
            double angle = QRandomGenerator::global()->generateDouble() * 2.0 * M_PI;
            float distance = QRandomGenerator::global()->bounded(900, 1200);
            float x_e = play->x + cos(angle) * distance;
            float y_e = play->y + sin(angle) * distance;
            if (g_wave > 5 && g_wave < 30) createEnemy(world, x_e, y_e, v, h, EnemyType::fh, exp);
        }
        // 生成 hl 狐狸
        for (int i = 0; i < enemyCount; ++i) {
            double angle = QRandomGenerator::global()->generateDouble() * 2.0 * M_PI;
            float distance = QRandomGenerator::global()->bounded(800, 1000);
            float x_e = play->x + cos(angle) * distance;
            float y_e = play->y + sin(angle) * distance;
            if (g_wave > 10) createEnemy(world, x_e, y_e, v, h, EnemyType::hl, exp);
        }

        // 定时 Boss（每 30 秒）
        if (g_bossTimer >= 30.0f) {
            g_bossTimer = 0.0f;
            float angle = QRandomGenerator::global()->generateDouble() * 2.0 * M_PI;
            float distance = 800;
            float x = play->x + cos(angle) * distance;
            float y = play->y + sin(angle) * distance;
            createEnemy(world, x, y, v, h, EnemyType::l, exp);
        }

        // 15 波 Boss
        if (g_wave == 15 && !g_boss15Spawned) {
            g_boss15Spawned = true;
            float angle = QRandomGenerator::global()->generateDouble() * 2.0 * M_PI;
            float distance = 800;
            float x = play->x + cos(angle) * distance;
            float y = play->y + sin(angle) * distance;
            createEnemy(world, x, y, v, h, EnemyType::lp, exp);
        }

        // 30 波 Boss
        if (g_wave == 30 && !g_boss30Spawned) {
            g_boss30Spawned = true;
            float angle = QRandomGenerator::global()->generateDouble() * 2.0 * M_PI;
            float distance = 800;
            float x = play->x + cos(angle) * distance;
            float y = play->y + sin(angle) * distance;
            createEnemy(world, x, y, v, h, EnemyType::ql, exp);
        }

        // 定时 Boss（每 40波,30 秒）
                if (g_bossTimer >= 30.0f&&g_wave>=45) {
                    g_bossTimer = 0.0f;
                    float angle = QRandomGenerator::global()->generateDouble() * 2.0 * M_PI;
                    float distance = 800;
                    float x = play->x + cos(angle) * distance;
                    float y = play->y + sin(angle) * distance;
                    createEnemy(world, x, y, v, h, EnemyType::ql, exp);
                }

                //40 波 Boss
                if (g_wave >=45)
                {
                    for (int i = 0; i < enemyCount; ++i)
                    {
                        float angle = QRandomGenerator::global()->generateDouble() * 2.0 * M_PI;
                        float distance = 800;
                        float x = play->x + cos(angle) * distance;
                        float y = play->y + sin(angle) * distance;
                        createEnemy(world, x, y, v, h, EnemyType::lp, exp);
                    }

                }

                // 40 波 Boss
                if (g_wave >=45) {
                    for (int i = 0; i < enemyCount; ++i)
                    {
                        g_boss30Spawned = true;
                        float angle = QRandomGenerator::global()->generateDouble() * 2.0 * M_PI;
                        float distance = 800;
                        float x = play->x + cos(angle) * distance;
                        float y = play->y + sin(angle) * distance;
                        createEnemy(world, x, y, v, h, EnemyType::l, exp);
                    }

                }
    }
}

void EnemySpawnSystem::reset()
{
    g_spawnTimer = 0.0f;
    g_waveTimer = 0.0f;
    g_wave = 1;
    g_bossTimer = 0.0f;
    g_boss15Spawned = false;
    g_boss30Spawned = false;
}

// createEnemy 函数保持不变（略）
Entity* createEnemy(GameWorld& world, float x, float y ,float v, float h, EnemyType type,int exp)
{
    Entity* enemy = world.createEntity();
    enemy->addComponent<Transform>(x, y);

//fh,g,hl,l,lp,ql
    switch (type) {
    case EnemyType::fh:
        enemy->addComponent<Health>(60+h, 60+h);
        enemy->addComponent<CollisionCircle>(30);
        enemy->addComponent<EnemyTag>(type, 10, 10+exp);
        enemy->addComponent<Velocity>(v+40);
        enemy->addComponent<RenderData>(":/gw/img/gw/fh.png", 60);
        break;
    case EnemyType::g:
        enemy->addComponent<Health>(30+h, 30+h);
        enemy->addComponent<CollisionCircle>(50);
        enemy->addComponent<EnemyTag>(type, 8, 12+exp);
        enemy->addComponent<Velocity>(v);
        enemy->addComponent<RenderData>(":/gw/img/gw/g.png", 100);
        break;
    case EnemyType::hl://狐狸
        enemy->addComponent<Health>(60+h, 60+h);
        enemy->addComponent<CollisionCircle>(24);
        enemy->addComponent<EnemyTag>(type, 60, 300+exp);
        enemy->addComponent<Velocity>(v);
        enemy->addComponent<RenderData>(":/gw/img/gw/hl.png", 100);
        break;
    case EnemyType::l://狼boos
        enemy->addComponent<Health>(5000+h, 5000+h);
        enemy->addComponent<CollisionCircle>(80);
        enemy->addComponent<EnemyTag>(type, 100, 2000+exp);
        enemy->addComponent<Velocity>(v+20);
        enemy->addComponent<RenderData>(":/gw/img/gw/l.png", 160);
        break;
    case EnemyType::lp://雷鹏boos
            enemy->addComponent<Health>(20000+h, 20000+h);
            enemy->addComponent<CollisionCircle>(80);
            enemy->addComponent<EnemyTag>(type, 40, 20000+exp);
            enemy->addComponent<Velocity>(v+80);
            enemy->addComponent<RenderData>(":/gw/img/gw/lp.png", 160);
            break;
    case EnemyType::ql://麒麟boos
            enemy->addComponent<Health>(1000000+h, 1000000+h);
            enemy->addComponent<CollisionCircle>(100);
            enemy->addComponent<EnemyTag>(type, 40, 2000000+exp);
            enemy->addComponent<Velocity>(v);
            enemy->addComponent<RenderData>(":/gw/img/gw/ql.png", 200);
            break;
    }
    return enemy;
}
