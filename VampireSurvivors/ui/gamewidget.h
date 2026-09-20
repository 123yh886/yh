#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include "upgradepanel.h"
#include "systems/movementsystem.h"
#include "systems/rendersystem.h"
#include "systems/animationsystem.h"
#include "systems/enemyspawnsystem.h"
#include "systems/weaponsystem.h"
#include "systems/damagesystem.h"
#include "systems/exporbsystem.h"
#include "weapons/liuxingchui.h"

#include <QMainWindow>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include "core/entity.h"
#include "core/gameworld.h"
#include <QTimer>
#include <QEvent>
#include <QKeyEvent>
#include <QWidget>
#include <components/components.h>
#include <QPainter>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QElapsedTimer>

// ==================== 主菜单窗口 ====================
class GameWidget : public QMainWindow
{
    Q_OBJECT

public:
    explicit GameWidget(QWidget *parent = nullptr);
    ~GameWidget();

    QLabel *lbl;            // 背景标签
    QPushButton *kaishi;    // 开始游戏按钮
    QPushButton *ceshi;     // 测试按钮（可忽略）
    QLabel *m_userLabel;   // 显示登录用户的标签
    static int s_userId;              // 全局登录用户ID
    static QString s_username;        // 全局登录用户名
};

// ==================== 人物选择窗口 ====================
class GameWidget1 : public QMainWindow
{
    Q_OBJECT

public:
    explicit GameWidget1(QWidget *parent = nullptr);
    ~GameWidget1();

    QPushButton *kaishi;       // 开始游戏按钮
    QPushButton *btnHero1;     // 角色1按钮（剑客）
    QPushButton *btnHero2;     // 角色2按钮（战士）
    QPushButton *btnHero3;     // 角色3按钮（法师）
    QLabel* tipLabel;
    int selectedHero = -1;     // 当前选中的角色：0=剑客，2= 战士，3=法师，-1=未选择

private:
    void updateHeroSelection(); // 更新角色按钮高亮样式
};

// ==================== 游戏主窗口 ====================
class GameWidget2 : public QMainWindow
{
    Q_OBJECT

public:
    explicit GameWidget2(int heroId, QWidget *parent = nullptr); // heroId: 0=剑客, 1=战士,2=法师
    ~GameWidget2();

    GameWorld* gameworld;        // 游戏世界指针
    Entity* player;              // 玩家实体指针
    QTimer* timer;               // 驱动主循环的定时器
    float time;                  // 游戏计时（备用）
    QElapsedTimer m_elapsedTimer; // 高精度计时器，计算真实dt
    upgradepanel* m_upgradePanel; // 升级面板指针
    bool m_isUpgradeShowing = false; // 升级面板是否正在显示
    float m_gameTime = 0.0f;     // 游戏总时间（秒）

    void paintEvent(QPaintEvent *ev);                  // 绘制游戏画面
    void keyPressEvent(QKeyEvent *key);                // 按键按下，写入PlayerInput
    void keyReleaseEvent(QKeyEvent *key);              // 按键松开，清除PlayerInput
    void showDeathDialog();                            // 死亡弹窗
    void restartGame();                                // 重新开始游戏
    void drawExpBar(QPainter& painter);                // 绘制经验条
    void showVictoryDialog();                          // 游戏胜利

private:
    float m_cameraX = 0.0f;    // 摄像机X坐标（世界坐标）
    float m_cameraY = 0.0f;    // 摄像机Y坐标（世界坐标）

public slots:
    void gameLoop();           // 游戏主循环，每帧执行
};

#endif // GAMEWIDGET_H
