#ifndef LIUXINGCHUI_H
#define LIUXINGCHUI_H

class GameWorld;
class Entity;

class LiuxingChui {
public:
    // 初始化：为玩家创建指定数量的锤子实体
    static void createWeapon(GameWorld& world, Entity* player, int count, float radius, float speed, float damage, float sizeScale = 1.0f);
    // 每帧更新：旋转锤子位置
    static void update(GameWorld& world, float dt);
};
#endif // LIUXINGCHUI_H
