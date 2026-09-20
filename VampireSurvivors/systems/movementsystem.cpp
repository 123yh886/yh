#include "movementsystem.h"


 void MovementSystem::update(GameWorld& world, float dt)
{
    //人物移动
    auto player=world.getEntitiesWith<PlayerTag,PlayerInput,Transform,Velocity>();
    for(auto *play:player)
    {
        auto *v=play->getComponent<Velocity>();
        auto *input=play->getComponent<PlayerInput>();
        auto *trans=play->getComponent<Transform>();
        float v_=v->v;
        float x = input->x;
        float y = input->y;
            float len = std::sqrt(x*x + y*y);

            if (len > 1.0f)
            {
                x /= len;
                y /= len;
            }

            v->x = x * v_;
            v->y = y * v_;


        if (play->hasComponent<Animation>())
                {
                    auto* anim = play->getComponent<Animation>();
                    //移动就播放
                    anim->isPlaying = (input->x != 0.0f || input->y != 0.0f);

                    // 根据水平输入方向设置朝向（只左右翻转）
                    if (input->x < 0.0f)
                        anim->direction = 1;
                    else if (input->x > 0.0f)
                        anim->direction = -1;
                    // 如果只上下移动，方向保持不变
                }
    }

    //怪物追踪人物
    Entity*player_=world.getPlayer(0);
    if(player_)
    {
        auto *play=player_->getComponent<Transform>();

        auto enemies = world.getEntitiesWith<EnemyTag, Transform, Velocity>();
        for(auto*enem:enemies)
        {
            auto *v=enem->getComponent<Velocity>();
            auto *trans=enem->getComponent<Transform>();
            float dx=play->x-trans->x;
            float dy=play->y-trans->y;
            float l=sqrt(dx*dx+dy*dy);
            float enem_v=v->v;
            v->x=(dx/l)*enem_v;
            v->y=(dy/l)*enem_v;
        }
    }


    //地图边界，所有移动实体开始移动
    auto move =world.getEntitiesWith<Velocity,Transform>();
    // 统一更新位置（所有有 Transform + Velocity 的实体）
    for (auto* m : move) {
        auto* v = m->getComponent<Velocity>();
        auto* trans = m->getComponent<Transform>();

        float newX = trans->x + v->x * dt;
        float newY = trans->y + v->y * dt;

        // 检查墙壁碰撞
        bool isPlayer = m->hasComponent<PlayerTag>();

            if (isPlayer) {
                // 玩家：检查墙壁碰撞（分别X和Y，可贴墙滑动）
                if (!world.tileMap().isWall(newX, trans->y)) {
                    trans->x = newX;
                }
                if (!world.tileMap().isWall(trans->x, newY)) {
                    trans->y = newY;
                }
            } else {
                // 敌人/子弹等：直接更新位置，不检测墙壁
                trans->x = newX;
                trans->y = newY;
            }

        // 边界限制（地图范围）
        int mapW = world.tileMap().pixelWidth();
        int mapH = world.tileMap().pixelHeight();
        if (trans->x < 0) trans->x = 0;
        if (trans->x > mapW) trans->x = mapW;
        if (trans->y < 0) trans->y = 0;
        if (trans->y > mapH) trans->y = mapH;
    }
}
