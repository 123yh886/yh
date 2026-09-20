#include "leaderboardclient.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QCoreApplication>
#include <QFile>

LeaderboardClient::LeaderboardClient(QObject *parent)
    : QObject(parent), m_socket(new QTcpSocket(this))
{
    loadConfig();  // 读取配置文件

    connect(m_socket, &QTcpSocket::readyRead, this, &LeaderboardClient::onReadyRead);
    // 兼容 Qt 5.5 的错误信号
    connect(m_socket, static_cast<void(QAbstractSocket::*)(QAbstractSocket::SocketError)>(&QAbstractSocket::error),
            this, &LeaderboardClient::onError);
}

void LeaderboardClient::loadConfig()
{
    QString configPath = QCoreApplication::applicationDirPath() + "/config.json";
    QFile file(configPath);
    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isObject()) {
            QJsonObject obj = doc.object();
            m_serverIp = obj.value("server_ip").toString("127.0.0.1");
            m_serverPort = (quint16)obj.value("server_port").toInt(12345);
        }
        file.close();
    }
}

void LeaderboardClient::registerUser(const QString &username, const QString &password)
{
    QJsonObject req;
    req["action"] = "register";
    req["username"] = username;
    req["password"] = password;
    m_pendingAction = "register";
    m_socket->abort();
    m_socket->connectToHost(m_serverIp, m_serverPort);
    if (m_socket->waitForConnected(3000)) {
        m_socket->write(QJsonDocument(req).toJson());
    } else {
        emit registerResult(false, "无法连接服务器");
    }
}

void LeaderboardClient::login(const QString &username, const QString &password)
{
    QJsonObject req;
    req["action"] = "login";
    req["username"] = username;
    req["password"] = password;
    m_pendingAction = "login";
    m_socket->abort();
    m_socket->connectToHost(m_serverIp, m_serverPort);
    if (m_socket->waitForConnected(3000)) {
        m_socket->write(QJsonDocument(req).toJson());
    } else {
        emit loginResult(false, -1, "无法连接服务器");
    }
}

void LeaderboardClient::submitScore(int userId, int score, int kills, float damage)
{
    QJsonObject req;
    req["action"] = "submit";
    req["user_id"] = userId;
    req["score"] = score;
    req["kills"] = kills;
    req["damage"] = damage;
    m_pendingAction = "submit";
    m_socket->abort();
    m_socket->connectToHost(m_serverIp, m_serverPort);
    if (m_socket->waitForConnected(3000)) {
        m_socket->write(QJsonDocument(req).toJson());
    } else {
        emit submitResult(false, "无法连接服务器");
    }
}

void LeaderboardClient::fetchLeaderboard()
{
    QJsonObject req;
    req["action"] = "leaderboard";
    m_pendingAction = "leaderboard";
    m_socket->abort();
    m_socket->connectToHost(m_serverIp, m_serverPort);
    if (m_socket->waitForConnected(3000)) {
        m_socket->write(QJsonDocument(req).toJson());
    } else {
        emit leaderboardReceived(QJsonArray());
    }
}

void LeaderboardClient::onReadyRead()
{
    QByteArray data = m_socket->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return;

    QJsonObject resp = doc.object();
    QString status = resp.value("status").toString();
    QString message = resp.value("message").toString();

    if (m_pendingAction == "register") {
        emit registerResult(status == "ok", message);
    }
    else if (m_pendingAction == "login") {
        int userId = resp.value("user_id").toInt(-1);
        emit loginResult(status == "ok", userId, message);
    }
    else if (m_pendingAction == "submit") {
        emit submitResult(status == "ok", message);
    }
    else if (m_pendingAction == "leaderboard") {
        if (status == "ok") emit leaderboardReceived(resp.value("data").toArray());
        else emit leaderboardReceived(QJsonArray());
    }
}

void LeaderboardClient::onError(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error);
    if (m_pendingAction == "register") emit registerResult(false, "网络错误");
    else if (m_pendingAction == "login") emit loginResult(false, -1, "网络错误");
    else if (m_pendingAction == "submit") emit submitResult(false, "网络错误");
    else if (m_pendingAction == "leaderboard") emit leaderboardReceived(QJsonArray());
}
