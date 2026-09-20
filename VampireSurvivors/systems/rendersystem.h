#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H

#include "core/gameworld.h"
#include "core/entity.h"
#include "components/components.h"
#include <QPainter>
#include <QPixmap>

class GameWorld;
class QPainter;

class RenderSystem {
public:
    static void render(GameWorld& world, QPainter& painter,float cameraX, float cameraY, int screenW, int screenH);
private:
    static QHash<QString, QPixmap> m_pixmapCache;
};


#endif // RENDERSYSTEM_H
