#ifndef CLIENT_H
#define CLIENT_H

#include "qhostaddress.h"
#include <QObject>

class ConnectionWorker;

class Client final : public QObject
{
    Q_OBJECT

public: signals:
    /* Сигналы для отправки полученных от сокета команд на поле */
    void fromOnlineLeftClickSignal(std::int8_t playerNum, std::int32_t col,
        std::int32_t row);
    void fromOnlineRightClickSignal(std::int8_t playerNum, std::int32_t col,
        std::int32_t row);
    void fromOnlineMousePosSignal(std::int8_t playerNum, qreal x, qreal y);
    void fromOnlineFieldSignal(const QByteArray& fieldData);
    void fromOnlineTimerSignal(std::int64_t accumulatedTime);
    void fromOnlineRestartGameSignal(std::int8_t playerNum);

public slots:
    /* Слоты для получения сетевых команд от поля и последующей отправки в
     * сокет */
    void toOnlineLeftClickSlot(std::int32_t col, std::int32_t row);
    void toOnlineRightClickSlot(std::int32_t col, std::int32_t row);
    void toOnlineMousePosSlot(qreal x, qreal y);

private slots:
    void onConnected();
    void onDisconnected();

    /* Слоты для получения сетевых команд от сокета и последующей отправки
     * на поле при помощи "fromOnline" сигналов */
    void receivedLeftClickSlot(std::int8_t playerNum, std::int32_t col,
        std::int32_t row);
    void receivedRightClickSlot(std::int8_t playerNum, std::int32_t col,
        std::int32_t row);
    void receivedMousePosSlot(std::int8_t playerNum, qreal x, qreal y);
    void receivedFieldSlot(const QByteArray& fieldData);
    void receivedTimerSlot(std::int64_t accumulatedTime);
    void receivedAssignPlayerNumSlot(std::int8_t assignablePlayerNum);
    void receivedRestartGameSlot(std::int8_t playerNum);

public:
    explicit Client(QObject* parent = nullptr);
    ~Client() override = default;

    void setPlayerNum(std::int8_t playerNum);
    void connectToHost(const QHostAddress& address, quint16 port);

    void restartGame();
    void waitField();

private:
    ConnectionWorker* m_connection{ nullptr };
    std::int8_t m_playerNum{ 0 };
};

#endif //CLIENT_H