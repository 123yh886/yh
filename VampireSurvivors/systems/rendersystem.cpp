#include "rendersystem.h"
#include <QtMath>
#include <cmath>

QHash<QString, QPixmap> RenderSystem::m_pixmapCache;

void RenderSystem::render(GameWorld& world, QPainter& painter,
                          float cameraX, float cameraY, int screenW, int screenH)  // 改动：增加摄像机参数
                          //摄像机x---------摄像机y---------屏幕x---------屏幕y
{
    // 改动：世界坐标转屏幕坐标的 lambda
    auto worldToScreen = [&](float x, float y) -> QPointF {
        return QPointF(x - cameraX + screenW / 2.0f,
                       y - cameraY + screenH / 2.0f);
    };

    world.tileMap().draw(painter, cameraX, cameraY, screenW, screenH);

    auto entities = world.getEntitiesWith<RenderData, Transform>();
    for (auto *entit : entities)
    {
        auto *rend = entit->getComponent<RenderData>();
        auto *trans = entit->getComponent<Transform>();

        // 改动：获取实体的屏幕坐标
        QPointF screenPos = worldToScreen(trans->x, trans->y);
        float screenX = screenPos.x();
        float screenY = screenPos.y();

        QString imgPath;
        if (entit->hasComponent<Animation>())
        {
            auto* anim = entit->getComponent<Animation>();
            if (!anim->framePaths.isEmpty())
                imgPath = anim->framePaths[anim->currentFrame];
        }
        else
        {
            imgPath = rend->texturePath;
        }

        // 有贴图路径
        if (!imgPath.isEmpty())
        {
            QPixmap pixmap;
            if (m_pixmapCache.contains(imgPath))
                pixmap = m_pixmapCache.value(imgPath);
            else {
                pixmap.load(imgPath);
                m_pixmapCache.insert(imgPath, pixmap);
            }

            if (!pixmap.isNull())
            {
                painter.save();

                // 动画实体（玩家）
                if (entit->hasComponent<Animation>())
                {
                    auto* anim = entit->getComponent<Animation>();

                    // ---------- 先画人物图片 ----------
                    if (anim->direction == -1)
                    {
                        // 改动：使用屏幕坐标
                        painter.translate(screenX, screenY);
                        painter.scale(-1.0, 1.0);
                        painter.drawPixmap(-rend->size/2, -rend->size/2,
                                           rend->size, rend->size, pixmap);
                    }
                    else
                    {
                        // 改动：使用屏幕坐标
                        painter.drawPixmap(screenX - rend->size/2,
                                           screenY - rend->size/2,
                                           rend->size, rend->size, pixmap);
                    }
                }
                // 子弹（有 ProjectileTag）
                else if (entit->hasComponent<ProjectileTag>())
                {
                    auto* vel = entit->getComponent<Velocity>();
                    if (vel && (vel->x != 0.0f || vel->y != 0.0f))
                    {
                        float angleRad = std::atan2(vel->y, vel->x);
                        float angleDeg = qRadiansToDegrees(angleRad);

                        // 屏幕坐标中心发射
                        painter.translate(screenX, screenY);
                        painter.rotate(angleDeg);
                        painter.drawPixmap(-rend->size/2, -rend->size/2,
                                           rend->size, rend->size, pixmap);
                    }
                    else
                    {
                        // 屏幕坐标中心发射
                        painter.drawPixmap(screenX - rend->size/2,
                                           screenY - rend->size/2,
                                           rend->size, rend->size, pixmap);
                    }
                }
                // 其他静态实体（敌人等）
                else
                {
                    // 改动：使用屏幕坐标
                    painter.drawPixmap(screenX - rend->size/2,
                                       screenY - rend->size/2,
                                       rend->size, rend->size, pixmap);
                }

                painter.restore();
            }
            else
            {
                // 图片加载失败，颜色兜底
                // 改动：使用屏幕坐标
                painter.setBrush(QColor(rend->colorR, rend->colorG, rend->colorB));
                painter.drawEllipse(QPointF(screenX, screenY), rend->size/2, rend->size/2);
            }
        }
        else
        {
            // 无贴图，画颜色圆
            // 改动：使用屏幕坐标
            painter.setBrush(QColor(rend->colorR, rend->colorG, rend->colorB));
            painter.drawEllipse(QPointF(screenX, screenY), rend->size/2, rend->size/2);
        }

        // ---------- 玩家血条 ----------
        if (entit->hasComponent<PlayerTag>())
        {
            auto* h = entit->getComponent<Health>();
            if (h)
            {
                const float barWidth = 100.0f;
                const float barHeight = 8.0f;
                float hpPercent = h->currentHp / h->maxHp;
                if (hpPercent < 0.0f) hpPercent = 0.0f;
                if (hpPercent > 1.0f) hpPercent = 1.0f;

                // 改动：血条位置基于屏幕坐标
                float barX = screenX - barWidth / 2;
                float barY = screenY + rend->size/2 + barHeight - 15;

                painter.setBrush(QColor(255, 255, 255));
                painter.setPen(Qt::NoPen);
                painter.drawRect(barX, barY, barWidth, barHeight);

                painter.setBrush(QColor(255, 0, 0));
                painter.drawRect(barX, barY, barWidth * hpPercent, barHeight);
            }
        }
        // ---------- 敌人血条 ----------
        if (entit->hasComponent<EnemyTag>())
        {
            auto* h = entit->getComponent<Health>();
            if (h)
            {
                const float barWidth = 50.0f;
                const float barHeight = 4.0f;
                float hpPercent = h->currentHp / h->maxHp;
                if (hpPercent < 0.0f) hpPercent = 0.0f;
                if (hpPercent > 1.0f) hpPercent = 1.0f;

                // 改动：血条位置基于屏幕坐标
                float barX = screenX - barWidth / 2;
                float barY = screenY - rend->size/2 - barHeight - 10;

                painter.setBrush(QColor(255, 255, 255));
                painter.setPen(Qt::NoPen);
                painter.drawRect(barX, barY, barWidth, barHeight);

                painter.setBrush(QColor(255, 0, 0));
                painter.drawRect(barX, barY, barWidth * hpPercent, barHeight);
            }
        }

    }
}
