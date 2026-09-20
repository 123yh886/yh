#include "tilemap.h"
#include <algorithm>   // std::max, std::min
#include <cstdlib>     // rand
#include <QColor>

TileMap::TileMap() {}

void TileMap::init(int width, int height, int tileSize)
{
    m_width = width;
    m_height = height;
    m_tileSize = tileSize;
    m_tiles.resize(height);
    for (int row = 0; row < height; ++row) {
        m_tiles[row].resize(width);
    }
}

void TileMap::generateDefault()
{
    // 先全部设为草地
    for (int row = 0; row < m_height; ++row) {
        for (int col = 0; col < m_width; ++col) {
            if (row == 0 || col == 0 || row == m_height - 1 || col == m_width - 1)
                m_tiles[row][col] = 2; // 墙
            else
                m_tiles[row][col] = 0; // 草地
        }
    }

    // 随机加一些泥地 (类型1)
    for (int i = 0; i < m_width * m_height / 10; ++i) {
        int r = rand() % m_height;
        int c = rand() % m_width;
        if (m_tiles[r][c] == 0)
            m_tiles[r][c] = 1;
    }
}

void TileMap::loadTilePixmaps()
{
    // 加载图片（路径根据你的资源文件修改）
    m_tilePixmaps[0] = QPixmap(":/dt/img/dt/c.png");
    m_tilePixmaps[1] = QPixmap(":/dt/img/dt/n.png");
    m_tilePixmaps[2] = QPixmap(":/dt/img/dt/q.png");

    // 如果某个图片加载失败，创建纯色图片兜底
    for (auto it = m_tilePixmaps.begin(); it != m_tilePixmaps.end(); ++it) {
        int type = it.key();
        if (it.value().isNull()) {
            QPixmap fallback(m_tileSize, m_tileSize);
            fallback.fill(QColor(255, 0, 255)); // 默认洋红色，表示出错了
            QPainter p(&fallback);
            QColor color;
            switch (type) {
            case 0: color = QColor(34, 139, 34); break;   // 草地绿
            case 1: color = QColor(139, 69, 19); break;   // 泥地棕
            case 2: color = QColor(100, 100, 100); break; // 墙灰
            default: color = QColor(255, 0, 255); break;
            }
            p.fillRect(0, 0, m_tileSize, m_tileSize, color);
            p.end();
            m_tilePixmaps[type] = fallback;
        }
    }
}

void TileMap::draw(QPainter& painter, float cameraX, float cameraY,
                   int screenW, int screenH) const
{
    if (m_tiles.isEmpty()) return;

    // 计算可见范围
    int startCol = std::max(0, (int)((cameraX - screenW / 2.0f) / m_tileSize));
    int endCol   = std::min(m_width, (int)((cameraX + screenW / 2.0f) / m_tileSize) + 1);
    int startRow = std::max(0, (int)((cameraY - screenH / 2.0f) / m_tileSize));
    int endRow   = std::min(m_height, (int)((cameraY + screenH / 2.0f) / m_tileSize) + 1);

    // 第一遍：画颜色背景
    for (int row = startRow; row < endRow; ++row) {
        for (int col = startCol; col < endCol; ++col) {
            int type = m_tiles[row][col];
            float screenX = col * m_tileSize - cameraX + screenW / 2.0f;
            float screenY = row * m_tileSize - cameraY + screenH / 2.0f;

            QColor color;
            switch (type) {
            case 0: color = QColor(34, 139, 34); break;   // 草地绿
            case 1: color = QColor(139, 69, 19); break;   // 泥地棕
            case 2: color = QColor(100, 100, 100); break; // 墙灰
            default: color = QColor(255, 0, 255); break;
            }
            painter.fillRect(screenX, screenY, m_tileSize, m_tileSize, color);
        }
    }

    // 第二遍：如果有图片，铺在颜色上面
    for (int row = startRow; row < endRow; ++row) {
        for (int col = startCol; col < endCol; ++col) {
            int type = m_tiles[row][col];
            float screenX = col * m_tileSize - cameraX + screenW / 2.0f;
            float screenY = row * m_tileSize - cameraY + screenH / 2.0f;

            QPixmap pixmap = m_tilePixmaps.value(type, QPixmap());
            if (!pixmap.isNull()) {
                painter.drawPixmap(screenX, screenY, m_tileSize, m_tileSize, pixmap);
            }
        }
    }
}
bool TileMap::isWall(float worldX, float worldY) const
{
    int col = (int)(worldX / m_tileSize);
    int row = (int)(worldY / m_tileSize);
    if (col < 0 || col >= m_width || row < 0 || row >= m_height)
        return true; // 出界视为墙
    return m_tiles[row][col] == 2;
}
