#ifndef ENTITY_H
#define ENTITY_H

#include "components/components.h"
#include <map>
#include <typeindex>
#include <memory>
class ComponentBase
{
public:
    virtual ~ComponentBase(){}
};

template<typename T> class ComponentWrapper : public ComponentBase
{
public:
    T component;
    ComponentWrapper(){}
    template<typename ...Ages>ComponentWrapper(Ages...ages):component(ages...){};
};

class Entity
{

public:
    EntityId id=INVALID_ENTITY;
    bool isActive=true;
    //添加组件
    template<typename T,typename ...Ages>
    T*addComponent(Ages...ages)
    {
        auto wrapper=std::make_shared<ComponentWrapper<T>>(ages...);
        T *ptr=&(wrapper->component);//提取出来
        m_component[std::type_index(typeid (T))]=wrapper;
        return ptr;
    }
    //获取组件
    template<typename T>
    T*getComponent()
    {
        auto it = m_component.find(std::type_index(typeid(T)));
        if(it==m_component.end())
        {
            return nullptr;
        }
        auto wrapper=std::static_pointer_cast<ComponentWrapper<T>>(it->second);
        T *ptr=&(wrapper->component);
        return ptr;
    }
    //检查组件
    template<typename T>
    bool hasComponent() const
    {
        return m_component.find(std::type_index(typeid (T)))!=m_component.end();
    }
    //删除组件
    template<typename T>
        void removeComponent()
        {
            m_component.erase(std::type_index(typeid (T)));
        }

    Entity();
private:
    //一个id对应一个组件
    std::map<std::type_index,std::shared_ptr<ComponentBase>>m_component;
};

#endif // ENTITY_H
