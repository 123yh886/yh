#include "logindialog.h"
#include "leaderboardclient.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QLabel>
#include <QGraphicsDropShadowEffect>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("登入仙门");
    setFixedSize(380, 480);
    // 无边框 + 半透明深色背景，营造仙门秘境感
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setAttribute(Qt::WA_TranslucentBackground);

    // ===== 外层容器（带圆角+金色描边+阴影）=====
    QWidget *container = new QWidget(this);
    container->setObjectName("container");
    container->setStyleSheet(
        "#container{"
        "  background: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
        "    stop:0 #1a1428, stop:0.5 #241a3a, stop:1 #0f0a1e);"
        "  border: 2px solid #c9a961;"
        "  border-radius: 12px;"
        "}"
    );
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(30);
    shadow->setColor(QColor(201, 169, 97, 120));
    shadow->setOffset(0, 0);
    container->setGraphicsEffect(shadow);

    QVBoxLayout *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->addWidget(container);

    QVBoxLayout *mainLayout = new QVBoxLayout(container);
    mainLayout->setContentsMargins(35, 30, 35, 30);
    mainLayout->setSpacing(18);

    // ===== 标题：修仙风 =====
    QLabel *titleLabel = new QLabel("登 仙 录", container);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "color: #e8c87a;"
        "font-size: 28px;"
        "font-weight: bold;"
        "letter-spacing: 8px;"
        "background: transparent;"
    );
    // 标题金色光晕
    QGraphicsDropShadowEffect *titleGlow = new QGraphicsDropShadowEffect(this);
    titleGlow->setBlurRadius(20);
    titleGlow->setColor(QColor(232, 200, 122, 150));
    titleGlow->setOffset(0, 0);
    titleLabel->setGraphicsEffect(titleGlow);
    mainLayout->addWidget(titleLabel);

    // 标题下方装饰线（金线）
    QFrame *line = new QFrame(container);
    line->setFixedHeight(1);
    line->setStyleSheet(
        "background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "  stop:0 transparent, stop:0.5 #c9a961, stop:1 transparent);"
        "border: none;"
    );
    mainLayout->addWidget(line);

    mainLayout->addSpacing(10);

    // ===== 用户名输入框 =====
    m_usernameEdit = new QLineEdit(container);
    m_usernameEdit->setPlaceholderText("道号");
    m_usernameEdit->setFixedHeight(42);
    m_usernameEdit->setStyleSheet(
        "QLineEdit{"
        "  background: rgba(255,255,255,8);"
        "  color: #e8d9b0;"
        "  font-size: 15px;"
        "  border: 1px solid #8a7340;"
        "  border-radius: 6px;"
        "  padding: 0 12px;"
        "}"
        "QLineEdit:focus{"
        "  border: 1px solid #e8c87a;"
        "  background: rgba(255,255,255,15);"
        "}"
        "QLineEdit::placeholder{ color: #7a6b4a; }"
    );
    mainLayout->addWidget(m_usernameEdit);

    // ===== 密码输入框 =====
    m_passwordEdit = new QLineEdit(container);
    m_passwordEdit->setPlaceholderText("心诀");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setFixedHeight(42);
    m_passwordEdit->setStyleSheet(m_usernameEdit->styleSheet());
    mainLayout->addWidget(m_passwordEdit);

    // ===== 提示信息 =====
    m_infoLabel = new QLabel("", container);
    m_infoLabel->setAlignment(Qt::AlignCenter);
    m_infoLabel->setFixedHeight(24);
    m_infoLabel->setStyleSheet("color: #d4756a; font-size: 13px; background: transparent;");
    mainLayout->addWidget(m_infoLabel);

    mainLayout->addStretch(1);

    // ===== 按钮区 =====
    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->setSpacing(20);

    QString btnStyle =
        "QPushButton{"
        "  color: #e8c87a;"
        "  font-size: 16px;"
        "  font-weight: bold;"
        "  letter-spacing: 4px;"
        "  background: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
        "    stop:0 #3d2f5e, stop:1 #241a3a);"
        "  border: 1px solid #c9a961;"
        "  border-radius: 6px;"
        "  padding: 10px 0;"
        "}"
        "QPushButton:hover{"
        "  color: #fff5d6;"
        "  background: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
        "    stop:0 #5a4480, stop:1 #3d2f5e);"
        "  border: 1px solid #f0d890;"
        "}"
        "QPushButton:pressed{"
        "  background: #1a1428;"
        "  border: 1px solid #8a7340;"
        "}";

    QPushButton *loginBtn = new QPushButton("入  门", container);
    loginBtn->setFixedHeight(44);
    loginBtn->setStyleSheet(btnStyle);
    btnLayout->addWidget(loginBtn);

    QPushButton *registerBtn = new QPushButton("开  宗", container);
    registerBtn->setFixedHeight(44);
    registerBtn->setStyleSheet(btnStyle);
    btnLayout->addWidget(registerBtn);

    mainLayout->addLayout(btnLayout);

    // ===== 关闭按钮（右上角，因为无边框了）=====
    QPushButton *closeBtn = new QPushButton("×", container);
    closeBtn->setFixedSize(28, 28);
    closeBtn->move(340, 10);
    closeBtn->setStyleSheet(
        "QPushButton{"
        "  color: #c9a961; font-size: 20px; border: none;"
        "  background: transparent;"
        "}"
        "QPushButton:hover{ color: #fff5d6; }"
    );
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::reject);

    // ===== 信号连接 =====
    connect(loginBtn, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    connect(registerBtn, &QPushButton::clicked, this, &LoginDialog::onRegisterClicked);
}

void LoginDialog::onLoginClicked()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();
    if (username.isEmpty() || password.isEmpty()) {
        m_infoLabel->setText("道号与心诀不可空缺");
        return;
    }
    LeaderboardClient *client = new LeaderboardClient(this);
    connect(client, &LeaderboardClient::loginResult, this, [this](bool success, int userId, const QString &msg) {
        if (success) {
            m_userId = userId;
            m_username = m_usernameEdit->text().trimmed();
            accept();
        } else {
            m_infoLabel->setText(msg);
        }
    });
    client->login(username, password);
}

void LoginDialog::onRegisterClicked()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();
    if (username.isEmpty() || password.isEmpty()) {
        m_infoLabel->setText("道号与心诀不可空缺");
        return;
    }
    LeaderboardClient *client = new LeaderboardClient(this);
    connect(client, &LeaderboardClient::registerResult, this, [this](bool success, const QString &msg) {
        if (success) m_infoLabel->setText("开宗成功，请入门修行");
        else m_infoLabel->setText(msg);
    });
    client->registerUser(username, password);
}
