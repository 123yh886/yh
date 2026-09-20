#pragma once

#include <QObject>
#include <QTcpSocket>
#include <QJsonArray>
#include <QJsonObject>

class LeaderboardClient : public QObject
{
    Q_OBJECT
public:
    explicit LeaderboardClient(QObject *parent = nullptr);

    void registerUser(const QString &username, const QString &password);
    void login(const QString &username, const QString &password);
    void submitScore(int userId, int score, int kills, float damage);
    void fetchLeaderboard();

signals:
    void registerResult(bool success, const QString &message);
    void loginResult(bool success, int userId, const QString &message);
    void submitResult(bool success, const QString &message);
    void leaderboardReceived(const QJsonArray &data);

private slots:
    void onReadyRead();
    void onError(QAbstractSocket::SocketError error);

private:
    QTcpSocket *m_socket;
    QString m_pendingAction;

    QString m_serverIp = "127.0.0.1";   // 默认 IP
    quint16 m_serverPort = 12345;       // 默认端口

    void loadConfig();                  // 从 config.json 读取服务器配置
};
