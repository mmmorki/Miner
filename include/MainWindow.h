#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "Enums.h"

#include <QMainWindow>

class Field;
class Host;
class Client;
class Timer;

class QWidget;
class QStackedWidget;
class QGridLayout;
class QPushButton;
class QHBoxLayout;
class QLabel;
class QLineEdit;
class QGraphicsView;
class QVBoxLayout;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

private slots:
    void gameOverVictorySlot();
    void gameOverDefeatSlot();

    void fromOnlineShareFieldSlot(const QByteArray& data);
    void fromOnlineShareTimerSlot(std::int64_t accumulatedTime);
    void fromOnlineRestartGameSlot(std::int8_t playerNum);
    void fromOnlineWaitFieldSlot(std::int8_t playerNum);

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

protected:
    void setupCentral();
    void setupMainPage();
    void setupSettingsPage();
    void setupConnectionPage();
    void setupWaitConnectionPage();
    void setupGamePage();
    void setupInfoBar();
    void setupInfoBarStatisticsPage();
    void setupInfoBarVictoryPage();
    void setupInfoBarDefeatPage();

    void startClient();
    void startHost();

    void stopClient();
    void stopHost();

    void connectClientToField();
    void connectHostToField();

    void disconnectClientFromField();
    void disconnectHostFromField();

    void createField(Field* field);

    void startGame();
    void endGame();
    void restartGame();

private:
    MainWindowEnums::Mode m_mode{ MainWindowEnums::None };
    Host* m_host{ nullptr };
    Client* m_client{ nullptr };

    QWidget* m_central{ nullptr };
    QHBoxLayout* m_centralLayout{ nullptr };
    QStackedWidget* m_centralStack{ nullptr };

    QWidget* m_mainPage{ nullptr };
    QVBoxLayout* m_mainLayout{ nullptr };
    QPushButton* m_singleplayerBtn{ nullptr };
    QPushButton* m_multiplayerHostBtn{ nullptr };
    QPushButton* m_multiplayerClientBtn{ nullptr };

    QWidget* m_settingsPage{ nullptr };
    QGridLayout* m_settingsLayout{ nullptr };
    QLabel* m_fieldWidthSettingLabel{ nullptr };
    QLineEdit* m_fieldWidthSettingLineEdit{ nullptr };
    QLabel* m_fieldHeightSettingLabel{ nullptr };
    QLineEdit* m_fieldHeightSettingLineEdit{ nullptr };
    QLabel* m_minesCountSettingLabel{ nullptr };
    QLineEdit* m_minesCountSettingLineEdit{ nullptr };
    QPushButton* m_acceptSettingsBtn{ nullptr };
    QPushButton* m_settingsBackBtn{ nullptr };

    QWidget* m_connectionPage{ nullptr };
    QGridLayout* m_connectionLayout{ nullptr };
    QLabel* m_connectionIpLabel{ nullptr };
    QLineEdit* m_connectionIpLineEdit{ nullptr };
    QPushButton* m_connectionAcceptBtn{ nullptr };
    QPushButton* m_connectionBackBtn{ nullptr };

    QWidget* m_waitConnectionPage{ nullptr };
    QVBoxLayout* m_waitConnectionLayout{ nullptr };
    QLabel* m_waitConnectionLabel{ nullptr };

    QWidget* m_gamePage{ nullptr };
    QHBoxLayout* m_gameLayout{ nullptr };
    Field* m_gameField{ nullptr };
    QGraphicsView* m_gameView{ nullptr };
    QStackedWidget* m_infoBar{ nullptr };

    QWidget* m_infoBarStatisticsPage{ nullptr };
    QVBoxLayout* m_infoBarStatisticsLayout{ nullptr };
    Timer* m_timer{ nullptr };
    QLabel* m_infoBarStatisticsDifficultLabel{ nullptr };

    QWidget* m_infoBarVictoryPage{ nullptr };
    QVBoxLayout* m_infoBarVictoryLayout{ nullptr };
    QPushButton* m_infoBarVictoryToMenuBtn{ nullptr };
    QPushButton* m_infoBarVictoryRestartBtn{ nullptr };
    QLabel* m_resultTimerLabel{ nullptr };
    QLabel* m_infoBarVictoryDifficultLabel{ nullptr };

    QWidget* m_infoBarDefeatPage{ nullptr };
    QVBoxLayout* m_infoBarDefeatLayout{ nullptr };
    QPushButton* m_infoBarDefeatToMenuBtn{ nullptr };
    QPushButton* m_infoBarDefeatRestartBtn{ nullptr };
};

#endif //MAINWINDOW_H