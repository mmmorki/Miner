#include "Functions.h"

#include "Client.h"

#include "ConnectionWorker.h"

#include <iostream>

void Client::toOnlineLeftClickSlot(const std::int32_t col,
    const std::int32_t row)
{
    if (m_connection->state() == QAbstractSocket::ConnectedState)
        m_connection->sendLeftClick(m_playerNum, col, row);
}

void Client::toOnlineRightClickSlot(const std::int32_t col,
    const std::int32_t row)
{
    if (m_connection->state() == QAbstractSocket::ConnectedState)
        m_connection->sendRightClick(m_playerNum, col, row);
}

void Client::toOnlineMousePosSlot(const qreal x, const qreal y)
{
    if (m_connection->state() == QAbstractSocket::ConnectedState)
        m_connection->sendMousePos(m_playerNum, x, y);
}

void Client::onConnected()
{
    DEBUG_LOG("Client: connected to the host");

    m_connection->sendWaitField(m_playerNum);
}

void Client::onDisconnected()
{
    DEBUG_LOG("Client: disconnected from the host");
}

void Client::receivedLeftClickSlot(const std::int8_t playerNum,
    const std::int32_t col, const std::int32_t row)
{
    DEBUG_LOG("Client: Player " + std::to_string(playerNum) + "click LMB to ("
        + std::to_string(col) + ", " + std::to_string(row) + ')');

    emit fromOnlineLeftClickSignal(playerNum, col, row);
}

void Client::receivedRightClickSlot(const std::int8_t playerNum,
    const std::int32_t col, const std::int32_t row)
{
    DEBUG_LOG("Client: Player " + std::to_string(playerNum) + "click RMB to ("
        + std::to_string(col) + ", " + std::to_string(row) + ')');

    emit fromOnlineRightClickSignal(playerNum, col, row);
}

void Client::receivedMousePosSlot(const std::int8_t playerNum,
    const qreal x, const qreal y)
{
    DEBUG_LOG("Client: Player " + std::to_string(playerNum) + " move mouse to ("
        + std::to_string(x) + ", " + std::to_string(y) + ')');

    emit fromOnlineMousePosSignal(playerNum, x, y);
}

void Client::receivedFieldSlot(const QByteArray& fieldData)
{
    DEBUG_LOG("Client: field was received");

    emit fromOnlineFieldSignal(fieldData);
}

void Client::receivedTimerSlot(const std::int64_t accumulatedTime)
{
    DEBUG_LOG("Client: timer was received");

    emit fromOnlineTimerSignal(accumulatedTime);
}

void Client::receivedAssignPlayerNumSlot(const std::int8_t assignablePlayerNum)
{
    DEBUG_LOG("Client: assigned player num "
        + std::to_string(assignablePlayerNum));

    setPlayerNum(assignablePlayerNum);
}

void Client::receivedRestartGameSlot(const std::int8_t playerNum)
{
    DEBUG_LOG("Client: Player " + std::to_string(playerNum) + " restart the game");

    emit fromOnlineRestartGameSignal(playerNum);
}

Client::Client(QObject* parent)
    : QObject{ parent }
    , m_connection{ new ConnectionWorker{ this } }
{
    connect(m_connection, &ConnectionWorker::connected,
            this, &Client::onConnected);
    connect(m_connection, &ConnectionWorker::disconnected,
            this, &Client::onDisconnected);

    connect(m_connection, &ConnectionWorker::receivedLeftClickSignal,
            this, &Client::receivedLeftClickSlot);
    connect(m_connection, &ConnectionWorker::receivedRightClickSignal,
            this, &Client::receivedRightClickSlot);
    connect(m_connection, &ConnectionWorker::receivedMousePosSignal,
            this, &Client::receivedMousePosSlot);
    connect(m_connection, &ConnectionWorker::receivedFieldSignal,
            this, &Client::receivedFieldSlot);
    connect(m_connection, &ConnectionWorker::receivedTimerSignal,
            this, &Client::receivedTimerSlot);
    connect(m_connection, &ConnectionWorker::receivedRestartGameSignal,
            this, &Client::receivedRestartGameSlot);
    connect(m_connection, &ConnectionWorker::receivedAssignPlayerNumSignal,
            this, &Client::receivedAssignPlayerNumSlot);
}

void Client::setPlayerNum(const std::int8_t playerNum)
{
    m_playerNum = playerNum;
}

void Client::connectToHost(const QHostAddress& address, quint16 port)
{
    m_connection->connectToHost(address, port);
}

void Client::restartGame()
{
    m_connection->sendRestartGame(m_playerNum);
}

void Client::waitField()
{
    m_connection->sendWaitField(m_playerNum);
}