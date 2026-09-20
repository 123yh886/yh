#include "gamewidget.h"
#include "ui/gamewidget.h"
#include<QLabel>
#include<QLineEdit>
#include<QPushButton>
#include <QHBoxLayout>
#include <Qt>
#include<QDebug>
#include <QIcon>
#include <QPainter>
#include <QPixmap>
#include "wl/leaderboardclient.h"
#include "wl/logindialog.h"
#include <QJsonArray>
#include <QMessageBox>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QScrollArea>
#include <QPushButton>
#include <QGraphicsDropShadowEffect>
#include <QJsonObject>

// 静态成员定义
int GameWidget::s_userId = -1;
QString GameWidget::s_username;

// ==================== GameWidget (主菜单) ====================
GameWidget::GameWidget(QWidget *parent)
    : QMainWindow(parent)
{
    this->setStyleSheet("GameWidget{border-image:url(:/jm/img/jm/ksjm.png)}");
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // ========== 顶部栏 ==========
    QHBoxLayout *topBar = new QHBoxLayout();
    topBar->setContentsMargins(10, 10, 10, 0);
    topBar->setSpacing(10);

    // ---- 登录按钮（图片）----
    QPushButton *loginBtn = new QPushButton(centralWidget);
    loginBtn->setFlat(true);
    loginBtn->setStyleSheet("QPushButton{border:none;background:transparent;}"
                            "QPushButton:hover,QPushButton:pressed{background:transparent;border:none;}");
    QIcon iconLogin; iconLogin.addFile(":/jm/img/jm/dl.png");
    loginBtn->setIcon(iconLogin);
    loginBtn->setIconSize(QSize(120, 120));
    loginBtn->setFixedSize(120, 120);
    topBar->addWidget(loginBtn, 0, Qt::AlignTop | Qt::AlignLeft);

    topBar->addStretch(1);

    // ---- 用户标签（图片背景 + 文字）----
    m_userLabel = new QLabel("未登录", centralWidget);
    m_userLabel->setAlignment(Qt::AlignCenter);
    m_userLabel->setFixedSize(220, 50);
    m_userLabel->setStyleSheet(
        "border-image:url(:/jm/img/jm/tip_label.png); background:transparent;"
        "color:#e8c87a; font-size:15px; font-weight:bold; letter-spacing:2px;"
    );
    topBar->addWidget(m_userLabel, 0, Qt::AlignTop | Qt::AlignHCenter);

    topBar->addStretch(1);

    // ---- 排行榜按钮（图片）----
    QPushButton *rankBtn = new QPushButton(centralWidget);
    rankBtn->setFlat(true);
    rankBtn->setStyleSheet("QPushButton{border:none;background:transparent;}"
                           "QPushButton:hover,QPushButton:pressed{background:transparent;border:none;}");
    QIcon iconRank; iconRank.addFile(":/jm/img/jm/phb.png");
    rankBtn->setIcon(iconRank);
    rankBtn->setIconSize(QSize(120, 120));
    rankBtn->setFixedSize(120, 120);
    topBar->addWidget(rankBtn, 0, Qt::AlignTop | Qt::AlignLeft);

    layout->addLayout(topBar);

    // ========== 开始按钮 ==========
    layout->addStretch(5);
    kaishi = new QPushButton(centralWidget);
    kaishi->setFlat(true);
    kaishi->setStyleSheet("QPushButton{border:none;background:transparent;} QPushButton:hover,QPushButton:pressed{background:transparent;border:none;}");
    QIcon image1; image1.addFile(":/jm/img/jm/ksyx.png");
    kaishi->setIcon(image1);
    kaishi->setIconSize(QSize(280, 60));
    layout->addWidget(kaishi, 0, Qt::AlignHCenter);
    layout->addStretch(1);

    // ========== 信号连接 ==========
    connect(loginBtn, &QPushButton::clicked, this, [this]()
    {
        LoginDialog dlg(this);
        if (dlg.exec() == QDialog::Accepted)
        {
            GameWidget::s_userId = dlg.getUserId();
            GameWidget::s_username = dlg.getUsername();
            m_userLabel->setText(QString("当前用户: %1").arg(GameWidget::s_username));
        }
    });

    // 排行榜弹窗（图片版）
    connect(rankBtn, &QPushButton::clicked, this, [this]()
    {
        LeaderboardClient *client = new LeaderboardClient(this);
        connect(client, &LeaderboardClient::leaderboardReceived, this, [this](const QJsonArray &arr)
        {
            QDialog *dlg = new QDialog(this);
            dlg->setFixedSize(440, 540);
            dlg->setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
            dlg->setAttribute(Qt::WA_TranslucentBackground);
            dlg->setAttribute(Qt::WA_DeleteOnClose);

            QWidget *box = new QWidget(dlg);
            box->setObjectName("rankBox");
            box->setStyleSheet(
                "#rankBox{"
                "  background-color: rgba(26,20,40,245);"
                "  border-image: url(:/jm/img/jm/dialog_bg.png);"
                "}"
            );
            QVBoxLayout *outer = new QVBoxLayout(dlg);
            outer->setContentsMargins(0,0,0,0); outer->addWidget(box);

            QVBoxLayout *v = new QVBoxLayout(box);
            v->setContentsMargins(30, 50, 30, 25);
            v->setSpacing(10);

            // 标题
            QLabel *title = new QLabel("天  仙  榜", box);
            title->setAlignment(Qt::AlignCenter);
            title->setStyleSheet("color:#f0d890;font-size:26px;font-weight:bold;letter-spacing:10px;background:transparent;");
            v->addWidget(title);

            QFrame *line = new QFrame(box); line->setFixedHeight(1);
            line->setStyleSheet("background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 transparent,stop:0.5 #c9a961,stop:1 transparent);border:none;");
            v->addWidget(line);

            // 表头（字号加大、颜色调亮）
            QWidget *hdr = new QWidget(box);
            QHBoxLayout *hl = new QHBoxLayout(hdr);
            hl->setContentsMargins(8,0,8,0); hl->setSpacing(0);
            auto hcell = [&](const QString &t, int w){
                QLabel *l = new QLabel(t, hdr); l->setFixedWidth(w); l->setAlignment(Qt::AlignCenter);
                l->setStyleSheet("color:#f0d890;font-size:15px;font-weight:bold;background:transparent;"); return l;
            };
            hl->addWidget(hcell("名次",55));
            hl->addWidget(hcell("道号",130));
            hl->addWidget(hcell("修为",75));
            hl->addWidget(hcell("击杀",75));
            hl->addStretch(1);
            v->addWidget(hdr);

            // 列表滚动区（禁止水平滚动条）
            QScrollArea *sa = new QScrollArea(box);
            sa->setWidgetResizable(true);
            sa->setFrameShape(QFrame::NoFrame);
            sa->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            sa->setStyleSheet(
                "QScrollArea{background:transparent; border:none;}"
                "QScrollArea > QWidget > QWidget{background:transparent;}"
                "QScrollBar:vertical{background:rgba(255,255,255,20);width:6px;border-radius:3px;}"
                "QScrollBar::handle:vertical{background:#c9a961;border-radius:3px;min-height:30px;}"
                "QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0;}"
                "QScrollBar::add-page:vertical,QScrollBar::sub-page:vertical{background:none;}"
            );

            QWidget *list = new QWidget();
            list->setStyleSheet("background:transparent;");
            QVBoxLayout *lv = new QVBoxLayout(list);
            lv->setContentsMargins(0,5,0,5); lv->setSpacing(6);

            if (arr.isEmpty()) {
                QLabel *empty = new QLabel("榜上无名，静待有缘人", list);
                empty->setAlignment(Qt::AlignCenter);
                empty->setStyleSheet("color:#a89868;font-size:15px;padding:30px 0;background:transparent;");
                lv->addWidget(empty);
            } else {
                for (int i = 0; i < arr.size(); ++i) {
                    QJsonObject obj = arr[i].toObject();
                    QString uname = obj["username"].toString();
                    int sc = obj["score"].toInt();
                    int kl = obj["kills"].toInt();
                    QWidget *row = new QWidget(list); row->setFixedHeight(44);
                    QHBoxLayout *rl = new QHBoxLayout(row);
                    rl->setContentsMargins(8,0,8,0); rl->setSpacing(0);
                    QString rc, rt;
                    if (i==0){rc="#f0d890";rt="魁首";}
                    else if(i==1){rc="#d0d0d0";rt="亚仙";}
                    else if(i==2){rc="#e0a060";rt="探花";}
                    else {rc="#a89868";rt=QString::number(i+1);}
                    row->setStyleSheet(i<3 ? "background:rgba(201,169,97,30);border-radius:6px;"
                                       : "background:rgba(255,255,255,8);border-radius:6px;");
                    auto cell = [&](const QString &t, const QString &c, int w, bool b=false){
                        QLabel *l = new QLabel(t, row); l->setFixedWidth(w); l->setAlignment(Qt::AlignCenter);
                        QString s = QString("color:%1;font-size:14px;background:transparent;").arg(c);
                        if(b) s+="font-weight:bold;";
                        l->setStyleSheet(s); return l;
                    };
                    rl->addWidget(cell(rt, rc, 55, i<3));
                    rl->addWidget(cell(uname, "#f0e0c0", 130));
                    rl->addWidget(cell(QString::number(sc), "#f0d890", 75, true));
                    rl->addWidget(cell(QString::number(kl), "#d4b880", 75));
                    rl->addStretch(1);
                    lv->addWidget(row);
                }
            }
            lv->addStretch(1);
            sa->setWidget(list);
            v->addWidget(sa, 1);

            // 闭关按钮
            QPushButton *closeBtn = new QPushButton(box);
            closeBtn->setFlat(true);
            closeBtn->setStyleSheet("QPushButton{border:none;background:transparent;}");
            QIcon icClose; icClose.addFile(":/jm/img/jm/bi_guan.png");
            closeBtn->setIcon(icClose);
            closeBtn->setIconSize(QSize(160, 48));
            closeBtn->setFixedSize(160, 48);
            connect(closeBtn, &QPushButton::clicked, dlg, &QDialog::accept);
            v->addWidget(closeBtn, 0, Qt::AlignHCenter);

            // 右上角关闭叉
            QPushButton *xb = new QPushButton(box);
            xb->setFlat(true);
            xb->setStyleSheet("QPushButton{border:none;background:transparent;}");
            QIcon icX; icX.addFile(":/jm/img/jm/close_btn.png");
            xb->setIcon(icX);
            xb->setIconSize(QSize(30, 30));
            xb->setFixedSize(30, 30);
            xb->move(398, 10);
            connect(xb, &QPushButton::clicked, dlg, &QDialog::reject);

            dlg->exec();
        });
        client->fetchLeaderboard();
    });


    // 开始游戏
    connect(kaishi, &QPushButton::clicked, this, [this]()
    {
        GameWidget1 *widget1 = new GameWidget1;
        widget1->setWindowTitle("修仙升级");
        widget1->resize(1024, 768);
        widget1->show();
        this->close();
    });

    if (GameWidget::s_userId > 0 && !GameWidget::s_username.isEmpty())
    {
        m_userLabel->setText(QString("当前用户: %1").arg(GameWidget::s_username));
    }
}

// ==================== GameWidget1 (人物选择界面) ====================
GameWidget1::GameWidget1(QWidget *parent)
    : QMainWindow(parent)
{
    this->setStyleSheet("GameWidget1{border-image:url(:/jm/img/jm/bjt.png)}");
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // ---- 标题（图片）----
    QLabel *title = new QLabel(central);
    title->setFixedSize(420, 100);
    title->setStyleSheet("border-image:url(:/jm/img/jm/xuanze_faxiang.png); background:transparent;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addSpacing(30);
    mainLayout->addWidget(title, 0, Qt::AlignHCenter);

    // ---- 角色选择区域 ----
    QHBoxLayout *heroLayout = new QHBoxLayout();
    heroLayout->addStretch(1);

    // 角色按钮：背景框图片 + 角色头像icon
    auto makeHeroBtn = [&](const QString &heroIconPath){
        QPushButton *btn = new QPushButton(this);
        btn->setFixedSize(170, 170);
        btn->setCheckable(true);
        btn->setStyleSheet(
            "QPushButton{border-image:url(:/jm/img/jm/role_frame.png); background:transparent; border:none;}"
        );
        QIcon icon; icon.addFile(heroIconPath);
        btn->setIcon(icon);
        btn->setIconSize(QSize(110, 110));
        return btn;
    };



    btnHero1 = makeHeroBtn(":/tx/n_img/jktx.png");
    heroLayout->addWidget(btnHero1);
    heroLayout->addStretch(1);

    btnHero2 = makeHeroBtn(":/tx/zs/zs.png");
    heroLayout->addWidget(btnHero2);
    heroLayout->addStretch(1);

    btnHero3 = makeHeroBtn(":/tx/fs/tx.png");
    heroLayout->addWidget(btnHero3);
    heroLayout->addStretch(1);

    mainLayout->addLayout(heroLayout);

    // ---- 角色名称（图片标签）----
    QHBoxLayout *nameLayout = new QHBoxLayout();
    nameLayout->addStretch(1);
    auto makeNameLabel = [&](const QString &imgPath){
        QLabel *l = new QLabel(central);
        l->setFixedSize(150, 48);
        l->setStyleSheet(QString("border-image:url(%1); background:transparent;").arg(imgPath));
        return l;
    };
    nameLayout->addWidget(makeNameLabel(":/jm/img/jm/jian_xiu.png"));
    nameLayout->addStretch(1);
    nameLayout->addWidget(makeNameLabel(":/jm/img/jm/ti_xiu.png"));
    nameLayout->addStretch(1);
    nameLayout->addWidget(makeNameLabel(":/jm/img/jm/fa_xiu.png"));
    nameLayout->addStretch(1);
    mainLayout->addLayout(nameLayout);

    // ---- 开始游戏按钮（图片）----
    mainLayout->addStretch(1);
    kaishi = new QPushButton(this);
    kaishi->setFlat(true);
    kaishi->setStyleSheet("QPushButton{border:none;background:transparent;}");
    QIcon image1; image1.addFile(":/jm/img/jm/ksyx.png");
    kaishi->setIcon(image1);
    kaishi->setIconSize(QSize(280, 60));
    mainLayout->addWidget(kaishi, 0, Qt::AlignHCenter);

    // ---- 提示标签（图片背景 + 文字）----
    tipLabel = new QLabel("请选择法相", this);
    tipLabel->setFixedSize(220, 50);
    tipLabel->setAlignment(Qt::AlignCenter);
    tipLabel->setStyleSheet(
        "border-image:url(:/jm/img/jm/tip_label.png); background:transparent;"
        "color:#e8c87a; font-size:16px; font-weight:bold; letter-spacing:3px;"
    );
    mainLayout->addWidget(tipLabel, 0, Qt::AlignHCenter);
    mainLayout->addSpacing(30);

    // ---- 信号连接 ----
    connect(btnHero1, &QPushButton::clicked, this, [this](){ selectedHero=0; updateHeroSelection(); });
    connect(btnHero2, &QPushButton::clicked, this, [this](){ selectedHero=1; updateHeroSelection(); });
    connect(btnHero3, &QPushButton::clicked, this, [this](){ selectedHero=2; updateHeroSelection(); });

    connect(kaishi, &QPushButton::clicked, this, [this]()
    {
        if (selectedHero == -1) {
            tipLabel->setText("请先选择法相！");
            return;
        }
        GameWidget2 *widget2 = new GameWidget2(selectedHero);
        widget2->setWindowTitle("修仙升级");
        widget2->resize(2160, 1440);
        widget2->show();
        this->close();
    });

    updateHeroSelection();
}

void GameWidget1::updateHeroSelection()
{
    QString normal = "QPushButton{border-image:url(:/jm/img/jm/role_frame.png); background:transparent; border:none;}";
    QString selected = "QPushButton{border-image:url(:/jm/img/jm/role_frame_selected.png); background:transparent; border:none;}";

    btnHero1->setStyleSheet(selectedHero==0 ? selected : normal);
    btnHero2->setStyleSheet(selectedHero==1 ? selected : normal);
    btnHero3->setStyleSheet(selectedHero==2 ? selected : normal);

    QString text;
    if (selectedHero==0)      text = "已选：剑修";
    else if (selectedHero==1) text = "已选：体修";
    else if (selectedHero==2) text = "已选：法修";
    else                      text = "请选择法相";
    tipLabel->setText(text);
}



// ==================== GameWidget2 (游戏主界面) ====================
GameWidget2::GameWidget2(int heroId, QWidget *parent)
    : QMainWindow(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    gameworld=new GameWorld();
    EnemySpawnSystem::reset();
    player=gameworld->createEntity();
    int mapW = gameworld->tileMap().pixelWidth();
    int mapH = gameworld->tileMap().pixelHeight();

    player->addComponent<WeaponContainer>();
    auto* container = player->getComponent<WeaponContainer>();

    if (heroId == 0)
    {
        player->addComponent<Transform>(mapW/2,mapH/2,1.0f);
        player->addComponent<Velocity>(0,0,150);
        player->addComponent<Health>(200,200);
        player->addComponent<CollisionCircle>(40);
        player->addComponent<PlayerTag>(0);
        player->addComponent<PlayerInput>();
        player->addComponent<Experience>(0,20,0);
        player->addComponent<RenderData>("",128);
        player->addComponent<Score>();
        Weapon feijianData;
        feijianData.type = WeaponType::feijian;
        feijianData.cd = 0.8f;
        feijianData.damage = 20.0f;
        feijianData.projectileCount = 3;
        feijianData.scatterAngle = 0.1f;
        container->weapons.append(feijianData);
        QVector<QString> playerFrames = {
            ":/yd/n_img/1.png",":/yd/n_img/2.png",":/yd/n_img/3.png",":/yd/n_img/4.png",
            ":/yd/n_img/5.png",":/yd/n_img/6.png",":/yd/n_img/7.png",":/yd/n_img/8.png"
        };
        player->addComponent<Animation>(playerFrames, 0.1f);
        auto* anim = player->getComponent<Animation>();
        anim->isPlaying = false; anim->direction = 1;
    }
    else if (heroId == 1)
    {
        player->addComponent<Transform>(mapW/2,mapH/2,1.0f);
        player->addComponent<Velocity>(0,0,130);
        player->addComponent<Health>(500,500);
        player->addComponent<CollisionCircle>(40);
        player->addComponent<PlayerTag>(0);
        player->addComponent<PlayerInput>();
        player->addComponent<Experience>(0,20,0);
        player->addComponent<RenderData>("",128);
        player->addComponent<Score>();
        Weapon liuxingchuiData;
        liuxingchuiData.type = WeaponType::liuxingchui;
        liuxingchuiData.cd = 0.0f;
        liuxingchuiData.damage = 20.0f;
        liuxingchuiData.orbitCount = 2;
        liuxingchuiData.orbitRadius = 150.0f;
        liuxingchuiData.orbitSpeed = 3.0f;
        container->weapons.append(liuxingchuiData);
        LiuxingChui::createWeapon(*gameworld, player,
            liuxingchuiData.orbitCount, liuxingchuiData.orbitRadius,
            liuxingchuiData.orbitSpeed, liuxingchuiData.damage);
        QVector<QString> playerFrames = {
            ":/zs/zs/1.png",":/zs/zs/2.png",":/zs/zs/3.png",":/zs/zs/4.png",
            ":/zs/zs/5.png",":/zs/zs/6.png",":/zs/zs/7.png",":/zs/zs/8.png"
        };
        player->addComponent<Animation>(playerFrames, 0.1f);
        auto* anim = player->getComponent<Animation>();
        anim->isPlaying = false; anim->direction = 1;
    }
    else if (heroId == 2)
    {
        player->addComponent<Transform>(mapW/2,mapH/2,1.0f);
        player->addComponent<Velocity>(0,0,200);
        player->addComponent<Health>(50,50);
        player->addComponent<CollisionCircle>(40);
        player->addComponent<PlayerTag>(0);
        player->addComponent<PlayerInput>();
        player->addComponent<Experience>(0,20,0);
        player->addComponent<RenderData>("",128);
        player->addComponent<Score>();
        Weapon newFireball;
        newFireball.type = WeaponType::fireball;
        newFireball.cd = 0.01f;
        newFireball.damage = 1000.0f;
        newFireball.projectileSpeed = 300.0f;
        container->weapons.append(newFireball);
        QVector<QString> playerFrames = {
            ":/fs/fs/1.png",":/fs/fs/2.png",":/fs/fs/3.png",":/fs/fs/4.png",
            ":/fs/fs/5.png",":/fs/fs/6.png",":/fs/fs/7.png",":/fs/fs/8.png"
        };
        player->addComponent<Animation>(playerFrames, 0.1f);
        auto* anim = player->getComponent<Animation>();
        anim->isPlaying = false; anim->direction = 1;
    }

    gameworld->addSystem(MovementSystem::update);
    gameworld->addSystem(AnimationSystem::update);
    gameworld->addSystem(EnemySpawnSystem::update);
    gameworld->addSystem(WeaponSystem::update);
    gameworld->addSystem(DamageSystem::update);
    gameworld->addSystem(ExpOrbSystem::update);

    m_upgradePanel = new upgradepanel(this);
    m_upgradePanel->setWorld(gameworld);
    m_upgradePanel->hide();
    connect(m_upgradePanel, &upgradepanel::upgradeApplied, this, [this](){ m_isUpgradeShowing = false; });

    timer=new QTimer(this);
    connect(timer,&QTimer::timeout,this,&GameWidget2::gameLoop);
    timer->setInterval(1);
    timer->start();
    m_elapsedTimer.start();
}

void GameWidget2::gameLoop()
{
    if (player)
    {
        auto* health = player->getComponent<Health>();
        if (health && !health->isAlive())
        {
            timer->stop();
            qDebug()<<"你死了";
            showDeathDialog();
            return;
        }
    }

    float dt = m_elapsedTimer.restart() / 1000.0f;
    if (dt > 0.5f) dt = 0.5f;
    if (dt <= 0.0f) dt = 0.001f;

    if (player && player->isActive)
    {
        auto* playerTrans = player->getComponent<Transform>();
        m_cameraX = playerTrans->x;
        m_cameraY = playerTrans->y;
        int mapW = gameworld->tileMap().pixelWidth();
        int mapH = gameworld->tileMap().pixelHeight();
        int halfW = width() / 2;
        int halfH = height() / 2;
        if (m_cameraX < halfW) m_cameraX = halfW;
        if (m_cameraY < halfH) m_cameraY = halfH;
        if (m_cameraX > mapW - halfW) m_cameraX = mapW - halfW;
        if (m_cameraY > mapH - halfH) m_cameraY = mapH - halfH;
        if (mapW <= width()) m_cameraX = mapW / 2.0f;
        if (mapH <= height()) m_cameraY = mapH / 2.0f;
    }

    if (player && !m_isUpgradeShowing)
    {
        auto* exp = player->getComponent<Experience>();
        if (exp && exp->nowexp >= exp->exp)
        {
            exp->nowexp -= exp->exp;
            exp->level++;
            exp->exp *= 1.15f;
            m_upgradePanel->setPlayer(player);
            m_upgradePanel->showUpgradeOptions();
            m_isUpgradeShowing = true;
            m_upgradePanel->show();
        }
    }

    m_gameTime += dt;
    gameworld->update(dt);

    if (m_gameTime >= 20.0f*60.0f&&m_gameTime<20.0f*60.0f+0.5f)
    {
        timer->stop();
        showVictoryDialog();
        return;
    }
    update();
}

void GameWidget2::keyPressEvent(QKeyEvent *key)
{
    auto* input = player->getComponent<PlayerInput>();
    if(key->key()==Qt::Key_W) input->y=-1.0f;
    if(key->key()==Qt::Key_S) input->y=1.0f;
    if(key->key()==Qt::Key_A) input->x=-1.0f;
    if(key->key()==Qt::Key_D) input->x=1.0f;
}

void GameWidget2::keyReleaseEvent(QKeyEvent *key)
{
    auto* input = player->getComponent<PlayerInput>();
    if(key->key()==Qt::Key_W) input->y=0.0f;
    if(key->key()==Qt::Key_S) input->y=0.0f;
    if(key->key()==Qt::Key_A) input->x=0.0f;
    if(key->key()==Qt::Key_D) input->x=0.0f;
}

// ==================== 绘制事件（图片面板版）====================
void GameWidget2::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor(20, 15, 30));
    RenderSystem::render(*gameworld, painter, m_cameraX, m_cameraY, width(), height());
    drawExpBar(painter);

    // ===== 左上角信息面板（图片背景 + 文字）=====
    if (player)
    {
        auto* score = player->getComponent<Score>();
        if (score)
        {
            static QPixmap infoPanel(":/jm/img/jm/info_panel.png");
            painter.drawPixmap(6, 32, 180, 90, infoPanel);

            painter.setPen(QColor(232, 200, 122));
            painter.setFont(QFont("SimHei", 12, QFont::Bold));
            painter.drawText(27, 65,  QString("斩妖: %1").arg(score->killCount));
            painter.drawText(27, 87,  QString("修为: %1").arg(score->totalScore));
            painter.drawText(27, 109, QString("渡劫: %1").arg(score->damageDealt));
        }
    }

    // ===== 顶部时间（图片背景 + 文字）=====
    int minutes = int(m_gameTime) / 60;
    int seconds = int(m_gameTime) % 60;
    QString timeStr = QString("%1:%2").arg(minutes,2,10,QChar('0')).arg(seconds,2,10,QChar('0'));

    static QPixmap timePanel(":/jm/img/jm/time_panel.png");
    int tpX = width()/2 - 90;
    painter.drawPixmap(tpX, 5, 180, 54, timePanel);
    painter.setPen(QColor(240, 216, 144));
    painter.setFont(QFont("SimHei", 18, QFont::Bold));
    painter.drawText(width()/2 - 42, 45, timeStr);

    // 波次
    int wave = m_gameTime / 30 + 1;
    painter.setPen(QColor(200, 100, 255));
    painter.setFont(QFont("SimHei", 13));
    painter.drawText(width()/2 - 32, 80, QString("第%1劫").arg(wave));
}

// ==================== 经验条（图片版）====================
void GameWidget2::drawExpBar(QPainter& painter)
{
    if (!player) return;
    auto* exp = player->getComponent<Experience>();
    if (!exp) return;

    float percent = exp->nowexp / exp->exp;
    if (percent < 0.0f) percent = 0.0f;
    if (percent > 1.0f) percent = 1.0f;

    const int barX = 10;
    const int barY = 10;
    const int barWidth = 300;
    const int barHeight = 22;

    // 经验条背景图
    static QPixmap bgPix(":/jm/img/jm/exp_bar_bg.png");
    painter.drawPixmap(barX, barY, barWidth, barHeight, bgPix);

    // 经验条前景图（按百分比裁剪）
    if (percent > 0.0f) {
        static QPixmap fgPix(":/jm/img/jm/exp_bar_fg.png");
        int srcW = fgPix.width() * percent;
        int drawW = barWidth * percent;
        painter.drawPixmap(barX, barY, drawW, barHeight, fgPix, 0, 0, srcW, fgPix.height());
    }

    // 境界等级
    painter.setPen(QColor(232, 200, 122));
    painter.setFont(QFont("SimHei", 12, QFont::Bold));
    painter.drawText(barX + barWidth + 12, barY + 16, QString("境界 Lv.%1").arg(exp->level));
}

// ==================== 死亡弹窗（全图片版）====================
void GameWidget2::showDeathDialog()
{
    int kills = 0, total = 0; float dmg = 0;
    if (player) {
        auto* score = player->getComponent<Score>();
        if (score) { kills=score->killCount; total=score->totalScore; dmg=score->damageDealt; }
    }
    if (GameWidget::s_userId > 0 && player) {
        auto* score = player->getComponent<Score>();
        if (score) {
            LeaderboardClient *client = new LeaderboardClient(this);
            client->submitScore(GameWidget::s_userId, score->totalScore, score->killCount, score->damageDealt);
        }
    }

    QDialog *dlg = new QDialog(this);
    dlg->setFixedSize(420, 480);
    dlg->setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    dlg->setAttribute(Qt::WA_TranslucentBackground);
    dlg->setAttribute(Qt::WA_DeleteOnClose);

    // 弹窗背景图
    QWidget *box = new QWidget(dlg);
    box->setObjectName("deathBox");
    box->setStyleSheet("#deathBox{border-image:url(:/jm/img/jm/dialog_bg.png); background:transparent;}");
    QVBoxLayout *outer = new QVBoxLayout(dlg);
    outer->setContentsMargins(0,0,0,0); outer->addWidget(box);

    QVBoxLayout *v = new QVBoxLayout(box);
    v->setContentsMargins(35, 60, 35, 30);
    v->setSpacing(12);

    // 标题图
    QLabel *t = new QLabel(box);
    t->setFixedSize(320, 80);
    t->setStyleSheet("border-image:url(:/jm/img/jm/dao_xiao_yun.png); background:transparent;");
    v->addWidget(t, 0, Qt::AlignHCenter);
    v->addSpacing(8);

    // 统计行
    auto statRow = [&](const QString &label, const QString &val){
        QWidget *r = new QWidget(box);
        QHBoxLayout *h = new QHBoxLayout(r);
        h->setContentsMargins(25,0,25,0);
        QLabel *l1 = new QLabel(label, r);
        l1->setStyleSheet("color:#b8a070;font-size:15px;background:transparent;");
        QLabel *l2 = new QLabel(val, r);
        l2->setStyleSheet("color:#e8c87a;font-size:15px;font-weight:bold;background:transparent;");
        l2->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
        h->addWidget(l1); h->addStretch(1); h->addWidget(l2);
        v->addWidget(r);
    };
    statRow("斩妖数", QString::number(kills));
    statRow("修为值", QString::number(total));
    statRow("渡劫伤害", QString::number(dmg,'f',0));
    v->addStretch(1);

    // 图片按钮
    auto makeImgBtn = [&](const QString &path, int w, int h){
        QPushButton *b = new QPushButton(box);
        b->setFlat(true);
        b->setStyleSheet("QPushButton{border:none;background:transparent;}");
        QIcon ic; ic.addFile(path);
        b->setIcon(ic); b->setIconSize(QSize(w,h));
        b->setFixedSize(w,h);
        return b;
    };

    QPushButton *restartBtn = makeImgBtn(":/jm/img/jm/chong_ru_lun_hui.png", 240, 52);
    v->addWidget(restartBtn, 0, Qt::AlignHCenter);

    QPushButton *quitBtn = makeImgBtn(":/jm/img/jm/fan_hui_xian_men.png", 240, 52);
    v->addWidget(quitBtn, 0, Qt::AlignHCenter);

    connect(restartBtn, &QPushButton::clicked, dlg, [this,dlg](){
        dlg->accept();
        GameWidget1 *w = new GameWidget1; w->setWindowTitle("修仙升级"); w->resize(1024,768); w->show(); this->close();
    });
    connect(quitBtn, &QPushButton::clicked, dlg, [this,dlg](){
        dlg->reject();
        GameWidget *w = new GameWidget; w->setWindowTitle("修仙升级"); w->resize(1024,768); w->show(); this->close();
    });

    dlg->exec();
}

// ==================== 胜利弹窗（全图片版）====================
void GameWidget2::showVictoryDialog()
{
    int kills = 0, total = 0; float dmg = 0;
    if (player) {
        auto* score = player->getComponent<Score>();
        if (score) { kills=score->killCount; total=score->totalScore; dmg=score->damageDealt; }
    }
    if (GameWidget::s_userId > 0 && player) {
        auto* score = player->getComponent<Score>();
        if (score) {
            LeaderboardClient *client = new LeaderboardClient(this);
            client->submitScore(GameWidget::s_userId, score->totalScore, score->killCount, score->damageDealt);
        }
    }

    QDialog *dlg = new QDialog(this);
    dlg->setFixedSize(420, 480);
    dlg->setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    dlg->setAttribute(Qt::WA_TranslucentBackground);
    dlg->setAttribute(Qt::WA_DeleteOnClose);

    QWidget *box = new QWidget(dlg);
    box->setObjectName("vicBox");
    box->setStyleSheet("#vicBox{border-image:url(:/jm/img/jm/dialog_bg.png); background:transparent;}");
    QVBoxLayout *outer = new QVBoxLayout(dlg);
    outer->setContentsMargins(0,0,0,0); outer->addWidget(box);

    QVBoxLayout *v = new QVBoxLayout(box);
    v->setContentsMargins(35, 60, 35, 30);
    v->setSpacing(12);

    // 标题图
    QLabel *t = new QLabel(box);
    t->setFixedSize(340, 80);
    t->setStyleSheet("border-image:url(:/jm/img/jm/fei_sheng_cheng_xian.png); background:transparent;");
    v->addWidget(t, 0, Qt::AlignHCenter);
    v->addSpacing(8);

    auto statRow = [&](const QString &label, const QString &val){
        QWidget *r = new QWidget(box);
        QHBoxLayout *h = new QHBoxLayout(r);
        h->setContentsMargins(25,0,25,0);
        QLabel *l1 = new QLabel(label, r);
        l1->setStyleSheet("color:#b8a070;font-size:15px;background:transparent;");
        QLabel *l2 = new QLabel(val, r);
        l2->setStyleSheet("color:#e8c87a;font-size:15px;font-weight:bold;background:transparent;");
        l2->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
        h->addWidget(l1); h->addStretch(1); h->addWidget(l2);
        v->addWidget(r);
    };
    statRow("斩妖数", QString::number(kills));
    statRow("修为值", QString::number(total));
    statRow("渡劫伤害", QString::number(dmg,'f',0));
    v->addStretch(1);

    auto makeImgBtn = [&](const QString &path, int w, int h){
        QPushButton *b = new QPushButton(box);
        b->setFlat(true);
        b->setStyleSheet("QPushButton{border:none;background:transparent;}");
        QIcon ic; ic.addFile(path);
        b->setIcon(ic); b->setIconSize(QSize(w,h));
        b->setFixedSize(w,h);
        return b;
    };

    QPushButton *restartBtn = makeImgBtn(":/jm/img/jm/zai_du_yi_jie.png", 240, 52);
    v->addWidget(restartBtn, 0, Qt::AlignHCenter);

    QPushButton *quitBtn = makeImgBtn(":/jm/img/jm/fan_hui_xian_men.png", 240, 52);
    v->addWidget(quitBtn, 0, Qt::AlignHCenter);

    connect(restartBtn, &QPushButton::clicked, dlg, [this,dlg](){
        dlg->accept();
        timer->start();
    });
    connect(quitBtn, &QPushButton::clicked, dlg, [this,dlg](){
        dlg->reject();
        GameWidget *w = new GameWidget; w->setWindowTitle("修仙升级"); w->resize(1024,768); w->show(); this->close();
    });

    dlg->exec();
}

void GameWidget2::restartGame() {}

GameWidget::~GameWidget() {}
GameWidget1::~GameWidget1() {}
GameWidget2::~GameWidget2() {}
