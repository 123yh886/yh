#ifndef TILEMAP_H
#define TILEMAP_H

#include <QVector>
#include <QHash>
#include <QPixmap>
#include <QPainter>

class TileMap {
public:
    TileMap();

    // 设置尺寸并分配内存
    void init(int width, int height, int tileSize);

    // 生成默认地图（边界墙，内部草地+随机泥地）
    void generateDefault();

    // 加载所有瓦片图片到缓存
    void loadTilePixmaps();

    // 绘制可见区域
    void draw(QPainter& painter, float cameraX, float cameraY,
              int screenW, int screenH) const;

    // 地图总像素尺寸
    int pixelWidth() const { return m_width * m_tileSize; }
    int pixelHeight() const { return m_height * m_tileSize; }

    // 判断某世界坐标是否墙（以后碰撞用）
    bool isWall(float worldX, float worldY) const;

private:
    int m_width = 0;      // 瓦片列数
    int m_height = 0;     // 瓦片行数
    int m_tileSize = 32;  // 每个瓦片像素
    QVector<QVector<int>> m_tiles;       // 二维瓦片类型
    QHash<int, QPixmap> m_tilePixmaps;   // 类型 -> 图片缓存
};

#endif // TILEMAP_H
