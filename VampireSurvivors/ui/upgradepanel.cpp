#include "upgradepanel.h"
#include "core/entity.h"
#include "components/components.h"
#include <QRandomGenerator>
#include <QPainter>
#include <QMouseEvent>
#include <QDebug>
#include "weapons/liuxingchui.h"
#include "core/gameworld.h"


void upgradepanel::setWorld(GameWorld* world)
{
    m_world = world;
}
upgradepanel::upgradepanel(QWidget *parent)
    : QWidget(parent)
{
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    resize(400, 700);
    move(100, 300);
    m_shapePix.load(":/jm/img/jm/sj.png"); // 确保路径正确
}

void upgradepanel::setPlayer(Entity* player)
{
    m_player = player;

}

void upgradepanel::showUpgradeOptions()
{
    m_options.clear();
    m_optionRects.clear();

    // 可用的升级选项池（可根据玩家当前状态动态生成）
    QStringList allOptions = {
        "伤害+10%",
        "冷却-10%",
        "获得飞剑",
        "恢复100生命",
        "获得20%生命上限",
        "速度+10%",
        "经验效率加30%",
        "吸取经验范围加20%",
        "获得流星锤",
        "获得火球",
        "技能大小+10%",
        "人物大小+10%"

    };

    // 随机抽取4个不同的选项
    while (m_options.size() < 4 && !allOptions.isEmpty()) {
        int idx = QRandomGenerator::global()->bounded(allOptions.size());
        m_options.append(allOptions.takeAt(idx));
    }

    // 设置选项区域
    int yPos = 250;
    for (int i = 0; i < m_options.size(); ++i) {
        m_optionRects.append(QRect(50, yPos, 300, 80));
        yPos += 110;
    }

    update();  // 触发重绘
}

void upgradepanel::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.drawPixmap(rect(), m_shapePix.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));

    // 绘制选项文字
    if (!m_options.isEmpty()) {
        QFont font;
        font.setPointSize(14);
        font.setBold(true);
        p.setFont(font);
        p.setPen(QColor(255, 255, 255));
        for (int i = 0; i < m_options.size(); ++i) {
            p.drawText(m_optionRects[i], Qt::AlignCenter, m_options[i]);
        }
    }
}

void upgradepanel::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;

    for (int i = 0; i < m_optionRects.size(); ++i) {
        if (m_optionRects[i].contains(event->pos())) {
            applyUpgrade(i);
            break;
        }
    }
}

void upgradepanel::applyUpgrade(int index)
{
    if (!m_player) {
        hide();
        emit upgradeApplied();
        return;
    }

    QString opt  = m_options[index];
    //auto* weapon = m_player->getComponent<Weapon>();
    auto* health = m_player->getComponent<Health>();
    auto* exp    = m_player->getComponent<Experience>();
    auto* v      = m_player->getComponent<Velocity>();
    auto* container = m_player->getComponent<WeaponContainer>();
    auto* Rend   =m_player->getComponent<RenderData>();

    if (opt == "伤害+10%" && container)
    {
            for (Weapon& w : container->weapons)
            {
                w.damage *= 1.1;
            }
    }
    else if (opt == "冷却-10%" && container)
    {
            for (Weapon& w : container->weapons)
            {
                w.cd *= 0.9f;
            }
    }

    else if (opt == "获得飞剑") {
        if (container && m_world) {
            // 检查是否已有飞剑
            bool alreadyHas = false;
            for (const Weapon& w : container->weapons) {
                if (w.type == WeaponType::feijian) {
                    alreadyHas = true;
                    break;
                }
            }

            if (alreadyHas) {
                // 已有飞剑，升级它（伤害+5，数量+1）
                for (Weapon& w : container->weapons) {
                    if (w.type == WeaponType::feijian) {
                        w.damage += 10;
                        w.projectileCount += 2;
                        w.level++;
                    }
                }
            } else {
                // 没有飞剑，添加新飞剑武器
                Weapon newFeijian;
                newFeijian.type = WeaponType::feijian;
                newFeijian.cd = 1.0f;
                newFeijian.nowcd = 0.0f;
                newFeijian.damage = 15.0f;
                newFeijian.projectileCount = 1;
                newFeijian.scatterAngle = 0.3f;
                newFeijian.level = 1;
                newFeijian.maxlevel = 8;
                container->weapons.append(newFeijian);
                // 飞剑无需创建持续实体，它是在 WeaponSystem 中发射子弹，因此不用额外创建实体
            }
        }
    }
    else if (opt == "恢复100生命")
    {
        if (health) {
            health->currentHp = qMin(health->maxHp, health->currentHp + 100);
        }
    }
    else if (opt == "获得20%生命上限")
    {
        if (health) {
            health->maxHp *= 1.2f;                                             // 生命上限 +20%
            health->currentHp = qMin(health->maxHp, health->currentHp * 1.2f); // 当前血量按比例跟上，但不超新上限
        }
    }
    else if (opt == "速度+10%")
    {
        if (v)v->v=v->v*1.1f;
    }else if (opt == "吸取经验范围加20%")
    {
        if (exp)exp->pickupRange*= 1.2f;
    }else if (opt == "经验效率加30%")
    {
        if (exp)exp->expMultiplier*= 1.3f;
    }
    else if (opt == "获得流星锤") {
        if (container && m_world) {
            bool alreadyHas = false;
            for (const Weapon& w : container->weapons) {
                if (w.type == WeaponType::liuxingchui) {
                    alreadyHas = true;
                    break;
                }
            }

            if (alreadyHas) {
                // 已有流星锤，升级：增加伤害和数量
                for (Weapon& w : container->weapons) {
                    if (w.type == WeaponType::liuxingchui) {
                        w.damage += 10;
                        w.orbitCount += 1;   // 增加一个锤子

                    }
                }

                // 删除该玩家所有旧的流星锤实体
                auto orbitEntities = m_world->getEntitiesWith<OrbitWeaponTag>();
                for (Entity* e : orbitEntities) {
                    auto* tag = e->getComponent<OrbitWeaponTag>();
                    if (tag && tag->ownerId == m_player->id) {
                        m_world->destroyEntity(e->id);
                    }
                }

                // 使用升级后的数据重新创建流星锤实体
                for (Weapon& w : container->weapons) {
                    if (w.type == WeaponType::liuxingchui) {
                        LiuxingChui::createWeapon(*m_world, m_player, w.orbitCount,
                                                  w.orbitRadius, w.orbitSpeed, w.damage,w.sizeScale);
                        break;  // 只处理一次，因为只可能有一个流星锤武器条目
                    }
                }
            } else {
                // 首次获得流星锤
                Weapon newWeapon;
                newWeapon.type = WeaponType::liuxingchui;
                newWeapon.cd = 0.0f;
                newWeapon.damage = 20.0f;
                newWeapon.orbitCount = 1;
                newWeapon.orbitRadius = 150.0f;
                newWeapon.orbitSpeed = 2.0f;
                container->weapons.append(newWeapon);
                LiuxingChui::createWeapon(*m_world, m_player, newWeapon.orbitCount,
                                          newWeapon.orbitRadius, newWeapon.orbitSpeed, newWeapon.damage,newWeapon.sizeScale);
            }
        }
    }
    else if (opt == "获得火球")
    {
        if (container && m_world)
        {
            bool alreadyHas = false;
            for (const Weapon& w : container->weapons)
            {
                if (w.type == WeaponType::fireball)
                {
                    alreadyHas = true;
                    break;
                }
            }
            if (alreadyHas) {
                // 升级火球：伤害+5，冷却减少，速度增加等
                for (Weapon& w : container->weapons)
                {
                    if (w.type == WeaponType::fireball)
                    {
                        w.damage += 50;
                        w.cd *= 0.95f;           // 冷却减少10%
                        w.projectileSpeed += 20; // 速度提升
                    }
                }
            } else {
                // 添加新火球武器
                Weapon newFireball;
                newFireball.type = WeaponType::fireball;
                newFireball.cd = 2.0f;         // 冷却1秒
                newFireball.damage = 25.0f;
                newFireball.projectileSpeed = 150.0f;
                container->weapons.append(newFireball);
                // 火球不需要创建持续实体，因为它是在 WeaponSystem 中动态发射子弹
            }
        }
    }
    else if (opt == "技能大小+10%") {
        if (container) {
            for (Weapon& w : container->weapons) {
                w.sizeScale *= 1.1f;   // 所有武器大小增加10%
            }
        }
    }else if (opt == "人物大小+10%") {
        if (Rend) {
            Rend->size=Rend->size*1.1f;
        }
    }


    hide();
    emit upgradeApplied();
}
