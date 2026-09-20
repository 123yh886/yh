#ifndef COMPONENTS
#define COMPONENTS

#include <cstdint>
#include <QString>
#include <QVector>
#include <Qset>
// 基础类型定义
using EntityId = uint32_t;           // 每个实体的唯一ID
constexpr EntityId INVALID_ENTITY = 0;  // 无效ID常量

// 枚举
// 武器类型
//
enum class WeaponType
{
    feijian,
    liuxingchui,
    fireball,

};

// 敌人类型
enum class EnemyType
{
    fh,g,hl,l,lp,ql
};
//分数系统
struct Score {
    int killCount = 0;       // 击杀数
    int totalScore = 0;      // 总分
    int damageDealt = 0;   // 累计伤害（可选）
};
//位置-x,y,角度
struct Transform
{
    float x = 0.0f;
    float y = 0.0f;
    float rotation = 0.0f;
    Transform() = default;
    Transform(float x,float y,float r):x(x),y(y),rotation(r){}
    Transform(float x,float y):x(x),y(y){}
};
//速度-x速度-y速度
struct Velocity
{
    float x = 0.0f;
    float y = 0.0f;
    float v = 100.f;
    Velocity()= default;
    Velocity(float x,float y,float z):x(x),y(y),v(z){}
    Velocity(float x,float y):x(x),y(y){}
    Velocity(float x):v(x){}
};

//血量
struct Health
{
    float currentHp = 100.0f;//当前生命
    float maxHp = 100.0f;//最大生命
    Health()= default;
    Health(float x,float y):currentHp(x),maxHp(y){}
//判断是否活
    bool isAlive() const { return currentHp > 0.0f; }
//承受伤害damage-受到的伤害
    void takeDamage(float damage)
    {
        if (currentHp > damage)
            currentHp -= damage;
        else
            currentHp = 0.0f;
    }
};
//碰撞范围
struct CollisionCircle
{
    float radius;
     CollisionCircle()= default;
    CollisionCircle(float x):radius(x){}
};
//PlayerTag — 玩家编号
struct PlayerTag
{
    int id;
    PlayerTag()= default;
    PlayerTag(int id):id(id){}
};

//PlayerInput — X轴移动输入，Y轴移动输入
struct PlayerInput
{
    float x = 0.0f;
    float y = 0.0f;
    PlayerInput()= default;
    PlayerInput(float x ,float y ):x(x),y(y){}
};

//Experience — 当前经验值，升级所需经验，等级
struct Experience
{
    float nowexp=0.0f;
    float exp=100.0f;
    int level=0.0f;
    float pickupRange = 200.0f;   // 吸取范围
    float expMultiplier = 1.0f;   // 经验获取倍率
    Experience()= default;
    Experience(float x,float y,int r):nowexp(x),exp(y),level(r){}
};

//Weapon — 武器类型，冷却时间，当前冷却计时，伤害，等级，最大等级
struct Weapon
{
    WeaponType type;
    float cd=0.0f;
    float nowcd=0.0f;
    float damage=0.0f;
    int level=0;
    int maxlevel=10;
    float sizeScale = 1.0f;

    int projectileCount = 1;    // 每次发射的飞剑数量
    float scatterAngle = 0.3f;  // 相邻飞剑之间的角度差（弧度）

    int orbitCount = 1;       // 锤子数量
    float orbitRadius = 80.0f; // 旋转半径
    float orbitSpeed = 2.0f;   // 旋转速度（弧度/秒）
    float orbitAngle = 0.0f;   // 当前旋转角度（每个锤子独立，但可以统一偏移）

    float projectileSpeed = 300.0f;   // 投射物速度（飞剑、火球等使用）
    Weapon()= default;
    Weapon(WeaponType type,float x,float y,float r,int a,int b)
        :type(type),cd(x),nowcd(y),damage(r),level(a),maxlevel(b){}

};
//武器容器
struct WeaponContainer {
    QVector<Weapon> weapons;
};
//ProjectileTag — 归属实体ID，总存活时长，已存活时间，伤害
struct ProjectileTag
{
    int id;
    float time=0.0f;
    float nowtime=0.0f;
    float damage=0.0f;
    QSet<EntityId> hitEnemies;
    ProjectileTag()= default;
    ProjectileTag(int id,float x,float y,float r)
        :id(id),time(x),nowtime(y),damage(r){}
};

//流星锤
struct OrbitWeaponTag {
    EntityId ownerId = INVALID_ENTITY; // 所属玩家ID
    float damage = 10.0f;
    float angle = 0.0f;        // 当前角度（相对于玩家）
    float radius = 80.0f;
    float speed = 2.0f;        // 角速度
    float hitCooldown = 0.0f;   // 当前冷却时间
    float hitCooldownMax = 0.1f; // 命中后冷却0.5秒
};

//EnemyTag — 敌人类型，伤害，击杀获得经验
struct EnemyTag
{
    EnemyType id;
    float damage =0.0f;
    float exp=0.0f;
    // 流星锤独立冷却
       float meteorHitCooldown = 0.0f;     // 当前冷却剩余
       float meteorHitCooldownMax = 0.2f;  // 最大冷却时间（秒）
    EnemyTag()= default;
    EnemyTag(EnemyType id,float x,float y):id(id),damage(x),exp(y){}
};

//LightningArea — 持续总时长，当前计时，每秒伤害，作用半径
struct LightningArea
{
    float time=0.0f;
    float nowtime=0.0f;
    float damage=0.0f;
    float radius=0.0f;
    LightningArea()= default;
    LightningArea(float x,float y,float r,float a):time(x),nowtime(y),damage(r),radius(a){}
};

//ExpOrbTag — 经验数值，磁吸范围
struct ExpOrbTag
{
    float exp=5.0f;
    float range=300.0f;
    ExpOrbTag()= default;
    ExpOrbTag(float x,float y):exp(x),range(y){}
    ExpOrbTag(float x):exp(x){}
};

//RenderData — 尺寸，红色通道，绿色通道，蓝色通道
//struct RenderData
//{
//    float size=32.0f;

//    RenderData()= default;
//    RenderData(float x,int a,int b,int c):size(x),colorR(a),colorG(b),colorB(c){}
//};
struct RenderData {
    QString texturePath;   // 贴图文件路径
    float size = 32.0f;    // 绘制尺寸

    RenderData() = default;
    RenderData(const QString& path, float sz = 32.0f)
        : texturePath(path), size(sz) {}
    RenderData(int a,int b,int c,float d):colorR(a),colorG(b),colorB(c),size(d){}
    int colorR=255;
    int colorG=255;
    int colorB=255;
};
struct Animation {
    QVector<QString> framePaths;  // 帧图片路径列表
    int currentFrame = 0;         // 当前帧索引
    float frameDuration = 0.1f;   // 每帧持续时间（秒）
    float timer = 0.0f;           // 已播放时间

    bool isPlaying = false;       // 是否正在播放动画
    int direction = 1;            // 朝向：1=右，-1=左

    Animation() = default;
    Animation(const QVector<QString>& paths, float duration = 0.1f)
        : framePaths(paths), frameDuration(duration) {}
};

#endif // COMPONENTS

