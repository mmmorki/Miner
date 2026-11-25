#ifndef CONNECTIONWORKER_H
#define CONNECTIONWORKER_H

#include <QTcpSocket>

/* Схемы сообщений:
 * LeftClick:       ****(length) *(type) *(playerNum) ****(col) ****(row)
 * RightClick:      ****(length) *(type) *(playerNum) ****(col) ****(row)
 * ShareField:      ****(length) *(type) ****(width) ****(height)
 *                  ****(minesMapLength) ****...(mines)
 *                  ****(checkedMapLength) ****...(checked)
 *                  ****(markedMapLength) ****...(marked)
 * ShareTimer:      ****(length) *(type) ********(time)
 * WaitField:       ****(length) *(type) *(playerNum)
 * RestartGame:     ****(length) *(type) *(playerNum)
 * MousePos:        ****(length) *(type) *(playerNum) ********(x) ********(y)
 * AssignPlayerNum: ****(length) *(type) *(assignableNum)
 */

class ConnectionWorker final : public QTcpSocket
{
    Q_OBJECT

public: signals:
    void receivedLeftClickSignal(std::int8_t playerNum, std::int32_t col,
        std::int32_t row);
    void receivedRightClickSignal(std::int8_t playerNum, std::int32_t col,
        std::int32_t row);
    void receivedFieldSignal(const QByteArray& fieldData); //Только для клиента
    void receivedTimerSignal(std::int64_t accumulatedTime); //Только для клиента
    void receivedAssignPlayerNumSignal(std::int8_t assignablePlayerNum);
    void receivedWaitFieldSignal(std::int8_t playerNum); //Только для хоста
    void receivedRestartGameSignal(std::int8_t playerNum);
    void receivedMousePosSignal(std::int8_t playerNum, qreal x, qreal y);

private slots:
    void onReadyRead();

public:
    explicit ConnectionWorker(QObject* parent = nullptr);
    ~ConnectionWorker() override = default;

    void sendLeftClick(std::int8_t playerNum, std::int32_t col,
        std::int32_t row);
    void sendRightClick(std::int8_t playerNum, std::int32_t col,
        std::int32_t row);
    void sendField(const QByteArray& fieldData); //Только для хоста
    void sendTimer(std::int64_t accumulatedTime); //Только для хоста
    void sendAssignPlayerNum(std::int8_t assignablePlayerNum); //Только для хоста
    void sendWaitField(std::int8_t playerNum); //Только для клиента
    void sendRestartGame(std::int8_t playerNum);
    void sendMousePos(std::int8_t playerNum, qreal x, qreal y);

protected:
    void checkDataReady();
    void processMessage(QByteArray& message);

private:
    QByteArray m_data{};
};

#endif //CONNECTIONWORKER_H