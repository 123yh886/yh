#include "gameworld.h"

GameWorld::GameWorld() : m_nextEntityId(1)
{
    m_tileMap.init(50, 50, 100); // 250*32=8000
        m_tileMap.generateDefault();
        m_tileMap.loadTilePixmaps();

}
Entity* GameWorld::createEntity()
{
    // 创建 Entity 对象
        // 分配唯一ID
        // 存进 m_entities
        // 返回指针
    auto entity=std::make_shared<Entity>();
    entity->id=m_nextEntityId;
    m_nextEntityId++;
    Entity*p=entity.get();
    m_entities.push_back(entity);
    return p;
}

void GameWorld::destroyEntity(EntityId id)
{
    for(auto &entity:m_entities)
    {
        if(entity->id==id)
        {
            entity->isActive=false;
            return;
        }
    }
}
Entity* GameWorld::getEntity(EntityId id)
{
    // 遍历 m_entities
    // 找 id 匹配 且 isActive 为 true 的
    // 找到返回实体裸指针
    // 找不到返回 nullptr
    for(auto &entity:m_entities)
    {
        if(entity->isActive==true&&entity->id==id)
        {
            Entity *p=entity.get();
            return p;
        }
    }
    return nullptr;
}
QVector<Entity*> GameWorld::getAllEntities()//返回所有存活实体的列表。
{
    QVector<Entity*>m_h;
    for(auto &entity:m_entities)
    {
        if(entity->isActive==true)
        {
            m_h.push_back(entity.get());

        }
    }
    return  m_h;

}
Entity* GameWorld::getPlayer(int playerIndex)
{
    auto player=getEntitiesWith<PlayerTag>();
    for(Entity *p:player)
    {
        auto *a=p->getComponent<PlayerTag>();
        if(a&&a->id==playerIndex)
        {
            return p;
        }
    }
    return nullptr;
}
void GameWorld::update(float dt)
{
    for (auto &a:m_systems)
    {
        a(*this,dt);
    }
    cleanupDestroyed();
}

void GameWorld::cleanupDestroyed()
{
    for(int i=m_entities.size()-1;i>=0;i--)
    {
        if(!m_entities[i]->isActive)
        {
            m_entities.removeAt(i);
        }
    }

}
void GameWorld::addSystem(std::function<void(GameWorld&, float)> system)
{
    m_systems.push_back(system);
}
 bool GameWorld::checkCircleCollision(
                float x1,float y1,float r1,
                float x2,float y2,float r2
                )
{
    if((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2)<(r1+r2)*(r1+r2))
    {
        return true;
    }
    return false;
}
