#ifndef GAMEWORLD_H
#define GAMEWORLD_H
#include"entity.h"
#include<QVector>
#include<memory>
#include<functional>
#include"components/components.h"
#include "tilemap.h"
class GameWorld
{
public:
    GameWorld();
    QVector<std::shared_ptr<Entity>>m_entities;//
    QVector<std::function<void(GameWorld&,float)>> m_systems;
    TileMap& tileMap() { return m_tileMap; }
    Entity* createEntity();//创建 Entity 对象

    int m_nextEntityId=0;

    void destroyEntity(EntityId id);//给对应id实体标记销毁的

    Entity* getEntity(EntityId id);//找对应id实体

    QVector<Entity*> getAllEntities();//返回所有存活实体的列表

    template<typename ...T>
        QVector<Entity*>getEntitiesWith()//根据组件类型筛选实体。
        {
            QVector<Entity*>shai;
                for(auto &entity:m_entities)
                {
                    if(entity->isActive&&hasAllComponents<T...>(entity.get()))
                    {
                        shai.push_back(entity.get());

                    }
                }
                return shai ;
        }

        template<typename T>//找类型
        bool hasAllComponents(Entity* e)
        {
            return e->hasComponent<T>();
        }
        template<typename T1,typename T2,typename ...Rest>//找类型
        bool hasAllComponents(Entity* e)
        {
            return e->hasComponent<T1>()&&hasAllComponents<T2,Rest...>(e);
        }

        Entity* getPlayer(int playerIndex);//取玩家

        void update(float dt);//每帧更新

        void cleanupDestroyed();//删除

        //注册函数，让其在dt下调用
        void addSystem(std::function<void(GameWorld&, float)> system);

        //碰撞检测，圆心半径
        static bool checkCircleCollision(
                float x1,float y1,float r1,
                float x2,float y2,float r2
                );
private:
    TileMap m_tileMap;
};

#endif // GAMEWORLD_H
