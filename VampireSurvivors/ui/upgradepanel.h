#ifndef UPGRADEPANEL_H
#define UPGRADEPANEL_H

#include <QWidget>
#include <QVector>
#include <QString>
#include <QRect>
#include <QPixmap>
#include <QPainter>
#include <QMouseEvent>
#include <QPushButton>
//#include <QSignal>

class Entity;  // 前置声明
class GameWorld;
class upgradepanel : public QWidget
{
    Q_OBJECT
public:
    explicit upgradepanel(QWidget *parent = nullptr);

    void setPlayer(Entity* player);          // 设置玩家实体
    void showUpgradeOptions();               // 生成并显示3个随机选项
    void setWorld(GameWorld* world);

signals:
    void upgradeApplied();                   // 选项被点击后发送

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    void applyUpgrade(int index);

    Entity* m_player = nullptr;
    QVector<QString> m_options;      // 选项描述
    QVector<QRect> m_optionRects;    // 选项点击区域
    QPixmap m_shapePix;              // 背景图
    GameWorld* m_world = nullptr;
};
#endif // UPGRADEPANEL_H
