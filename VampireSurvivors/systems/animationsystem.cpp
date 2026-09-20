#include "animationsystem.h"
#include "animationsystem.h"
#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"

AnimationSystem::AnimationSystem()
{

}

void AnimationSystem::update(GameWorld& world, float dt)
{
    auto entities = world.getEntitiesWith<Animation>();
    for (Entity* e : entities)
    {
        auto* anim = e->getComponent<Animation>();
        if (anim->framePaths.isEmpty()) continue;//为空结束

        if (anim->isPlaying)//是否播放
        {
            anim->timer += dt;
            if (anim->timer >= anim->frameDuration)//已播放-持续数据
            {
                anim->timer = 0.0f;//播放完时间清理
                //画面循环
                anim->currentFrame = (anim->currentFrame + 1) % anim->framePaths.size();
            }
        }
        else
        {
            // 停止时回到第一帧（或待机帧）
            anim->currentFrame = 0;
            anim->timer = 0.0f;
        }
    }
}
