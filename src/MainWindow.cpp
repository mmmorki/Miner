#include "Enums.h"
#include "Constants.h"
#include "Functions.h"

#include "MainWindow.h"

#include "Field.h"
#include "Host.h"
#include "Client.h"
#include "Timer.h"

#include <QWidget>
#include <QStackedWidget>
#include <QPushButton>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QVBoxLayout>

void MainWindow::gameOverVictorySlot()
{
    m_infoBar->setCurrentIndex(MainWindowEnums::Victory);
    m_resultTimerLabel->setText(m_timer->text());
}

void MainWindow::gameOverDefeatSlot()
{
    m_infoBar->setCurrentIndex(MainWindowEnums::Defeat);
}

void MainWindow::fromOnlineShareFieldSlot(const QByteArray& data)
{
    createField(new Field{ data });

    m_centralStack->setCurrentIndex(MainWindowEnums::Game);
    m_infoBar->setCurrentIndex(MainWindowEnums::Statistics);
}

void MainWindow::fromOnlineShareTimerSlot(const std::int64_t accumulatedTime)
{
    m_timer->setAccumulatedTime(accumulatedTime);
}

void MainWindow::fromOnlineRestartGameSlot(const std::int8_t playerNum)
{
    if (m_mode == MainWindowEnums::Host)
    {
        const int fieldWidth{ toInt(m_fieldWidthSettingLineEdit->text()) };
        const int fieldHeight{ toInt(m_fieldHeightSettingLineEdit->text()) };
        const int minesCount{ toInt(m_minesCountSettingLineEdit->text()) };

        createField(new Field{ fieldWidth, fieldHeight, minesCount });

        m_infoBar->setCurrentIndex(MainWindowEnums::Statistics);
    }

    else if (m_mode == MainWindowEnums::Client)
    {
        m_centralStack->setCurrentIndex(MainWindowEnums::WaitConnection);
        m_client->waitField();
    }
}

void MainWindow::fromOnlineWaitFieldSlot(const std::int8_t playerNum)
{
    const QByteArray fieldData{ m_gameField->toByteArray() };
    m_host->shareField(fieldData);
    m_host->shareTimer(m_timer->getAccumulatedTime());
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow{ parent }
    , m_host{ new Host{ this } }
    , m_client{ new Client{ this } }

    , m_central{ new QWidget{ this } }
    , m_centralLayout{ new QHBoxLayout{ m_central } }
    , m_centralStack{ new QStackedWidget{ m_central } }

    , m_mainPage{ new QWidget{ m_centralStack } }
    , m_mainLayout{ new QVBoxLayout{ m_mainPage } }
    , m_singleplayerBtn{ new QPushButton{ "Одиночная игра", m_mainPage } }
    , m_multiplayerHostBtn{ new QPushButton{ "Создать игру", m_mainPage } }
    , m_multiplayerClientBtn{
        new QPushButton{"Присоединиться к игре", m_mainPage } }

    , m_settingsPage{ new QWidget{ m_centralStack } }
    , m_settingsLayout{ new QGridLayout{ m_settingsPage } }
    , m_fieldWidthSettingLabel{ new QLabel{ "Ширина поля:", m_settingsPage } }
    , m_fieldWidthSettingLineEdit{
        new QLineEdit{ Constants::DEFAULT_FIELD_WIDTH_CELLS_STR,
                       m_settingsPage } }
    , m_fieldHeightSettingLabel{ new QLabel{ "Высота поля:", m_settingsPage } }
    , m_fieldHeightSettingLineEdit{
        new QLineEdit{ Constants::DEFAULT_FIELD_HEIGHT_CELLS_STR,
                       m_settingsPage } }
    , m_minesCountSettingLabel{
        new QLabel{ "Количество мин:", m_settingsPage } }
    , m_minesCountSettingLineEdit{
        new QLineEdit{ Constants::DEFAULT_MINES_COUNT_STR, m_settingsPage } }
    , m_acceptSettingsBtn{
        new QPushButton{ "Принять настройки", m_settingsPage } }
    , m_settingsBackBtn{ new QPushButton{ "Назад", m_settingsPage } }

    , m_connectionPage{ new QWidget{ m_centralStack } }
    , m_connectionLayout{ new QGridLayout{ m_connectionPage } }
    , m_connectionIpLabel{ new QLabel{ "IP-адрес хоста:", m_connectionPage } }
    , m_connectionIpLineEdit{ new QLineEdit{ m_connectionPage } }
    , m_connectionAcceptBtn{
        new QPushButton{ "Подключиться", m_connectionPage } }
    , m_connectionBackBtn{ new QPushButton{ "Назад", m_connectionPage } }

    , m_waitConnectionPage{ new QWidget{ m_centralStack } }
    , m_waitConnectionLayout{ new QVBoxLayout{ m_waitConnectionPage } }
    , m_waitConnectionLabel{
        new QLabel{ "Подключение...", m_waitConnectionPage } }

    , m_gamePage{ new QWidget{ m_centralStack } }
    , m_gameLayout{ new QHBoxLayout{ m_gamePage } }
    , m_gameView{ new QGraphicsView{ m_gamePage } }
    , m_infoBar{ new QStackedWidget{ m_gamePage } }

    , m_infoBarStatisticsPage{ new QWidget{ m_infoBar } }
    , m_infoBarStatisticsLayout{ new QVBoxLayout{ m_infoBarStatisticsPage } }
    , m_timer{ new Timer{ m_infoBarStatisticsPage } }
    , m_infoBarStatisticsDifficultLabel{ new QLabel{ m_infoBarStatisticsPage } }

    , m_infoBarVictoryPage{ new QWidget{ m_infoBar } }
    , m_infoBarVictoryLayout{ new QVBoxLayout{ m_infoBarVictoryPage } }
    , m_infoBarVictoryToMenuBtn{
        new QPushButton{ "Меню", m_infoBarVictoryPage } }
    , m_infoBarVictoryRestartBtn{
        new QPushButton{ "Играть снова", m_infoBarVictoryPage } }
    , m_resultTimerLabel{ new QLabel{ m_infoBarVictoryPage } }
    , m_infoBarVictoryDifficultLabel{ new QLabel{ m_infoBarVictoryPage } }

    , m_infoBarDefeatPage{ new QWidget{ m_infoBar } }
    , m_infoBarDefeatLayout{ new QVBoxLayout{ m_infoBarDefeatPage } }
    , m_infoBarDefeatToMenuBtn{ new QPushButton{ "Меню", m_infoBarDefeatPage } }
    , m_infoBarDefeatRestartBtn{
        new QPushButton{ "Играть снова", m_infoBarDefeatPage } }
{
    setupCentral();
    setupMainPage();
    setupSettingsPage();
    setupConnectionPage();
    setupWaitConnectionPage();
    setupGamePage();
    setupInfoBar();
}

void MainWindow::startGame()
{
    if (m_mode == MainWindowEnums::Single || m_mode == MainWindowEnums::Host)
    {
        if (m_mode == MainWindowEnums::Host)
        {
            startHost();
            m_host->listen(QHostAddress::Any, Constants::NETWORK_PORT);
        }

        const int fieldWidth{ toInt(m_fieldWidthSettingLineEdit->text()) };
        const int fieldHeight{ toInt(m_fieldHeightSettingLineEdit->text()) };
        const int minesCount{ toInt(m_minesCountSettingLineEdit->text()) };

        createField(new Field{ fieldWidth, fieldHeight, minesCount });

        m_centralStack->setCurrentIndex(MainWindowEnums::Game);
        m_infoBar->setCurrentIndex(MainWindowEnums::Statistics);
        m_timer->start();
    }

    else if (m_mode == MainWindowEnums::Client)
    {
        m_centralStack->setCurrentIndex(MainWindowEnums::WaitConnection);
        m_timer->start();
        startClient();
        m_client->connectToHost(QHostAddress{ m_connectionIpLineEdit->text() },
                                Constants::NETWORK_PORT);
    }
}

void MainWindow::endGame()
{
    switch (m_mode)
    {
    case MainWindowEnums::Single:
    {
        m_fieldWidthSettingLineEdit->setText(
            Constants::DEFAULT_FIELD_WIDTH_CELLS_STR);
        m_fieldHeightSettingLineEdit->setText(
            Constants::DEFAULT_FIELD_HEIGHT_CELLS_STR);
        m_minesCountSettingLineEdit->setText(
            Constants::DEFAULT_MINES_COUNT_STR);

        break;
    }

    case MainWindowEnums::Host:
    {
        disconnectHostFromField();
        stopHost();

        m_fieldWidthSettingLineEdit->setText(
            Constants::DEFAULT_FIELD_WIDTH_CELLS_STR);
        m_fieldHeightSettingLineEdit->setText(
            Constants::DEFAULT_FIELD_HEIGHT_CELLS_STR);
        m_minesCountSettingLineEdit->setText(
            Constants::DEFAULT_MINES_COUNT_STR);

        break;
    }

    case MainWindowEnums::Client:
    {
        disconnectClientFromField();
        stopClient();

        break;
    }

    default:;
    }

    m_gameField->deleteLater();
    m_gameField = nullptr;
    m_mode = MainWindowEnums::None;
    m_centralStack->setCurrentIndex(MainWindowEnums::Main);
    m_infoBar->setCurrentIndex(MainWindowEnums::Statistics);
}

void MainWindow::restartGame()
{
    if (m_mode == MainWindowEnums::Single || m_mode == MainWindowEnums::Host)
    {
        const int fieldWidth{ toInt(m_fieldWidthSettingLineEdit->text()) };
        const int fieldHeight{ toInt(m_fieldHeightSettingLineEdit->text()) };
        const int minesCount{ toInt(m_minesCountSettingLineEdit->text()) };

        createField(new Field{ fieldWidth, fieldHeight, minesCount });

        m_infoBar->setCurrentIndex(MainWindowEnums::Statistics);
        m_timer->start();

        if (m_mode == MainWindowEnums::Host)
            m_host->restartGame();
    }

    else if (m_mode == MainWindowEnums::Client)
    {
        m_centralStack->setCurrentIndex(MainWindowEnums::WaitConnection);
        m_client->restartGame();
        m_client->waitField();
    }
}

void MainWindow::setupCentral()
{
    setCentralWidget(m_central);
    m_centralLayout->addWidget(m_centralStack);
}

void MainWindow::setupMainPage()
{
    m_centralStack->insertWidget(MainWindowEnums::Main, m_mainPage);

    m_mainLayout->addWidget(m_singleplayerBtn, Qt::AlignCenter);
    auto singleplayerBtnLambda{
        [this] {
            m_mode = MainWindowEnums::Single;
            m_centralStack->setCurrentIndex(MainWindowEnums::Settings);
        }
    };
    connect(m_singleplayerBtn, &QPushButton::clicked, singleplayerBtnLambda);

    m_mainLayout->addWidget(m_multiplayerHostBtn, Qt::AlignCenter);
    auto multiplayerHostBtnLambda{
        [this] {
            m_mode = MainWindowEnums::Host;
            m_centralStack->setCurrentIndex(MainWindowEnums::Settings);
        }
    };
    connect(m_multiplayerHostBtn, &QPushButton::clicked,
            multiplayerHostBtnLambda);

    m_mainLayout->addWidget(m_multiplayerClientBtn, Qt::AlignCenter);
    auto multiplayerClientBtnLambda{
        [this] {
            m_mode = MainWindowEnums::Client;
            m_centralStack->setCurrentIndex(MainWindowEnums::Connection);
        }
    };
    connect(m_multiplayerClientBtn, &QPushButton::clicked,
            multiplayerClientBtnLambda);
}

void MainWindow::setupSettingsPage()
{
    m_centralStack->insertWidget(MainWindowEnums::Settings, m_settingsPage);

    m_settingsLayout->addWidget(m_fieldWidthSettingLabel, 0, 0, 1, 1);
    m_settingsLayout->addWidget(m_fieldWidthSettingLineEdit, 0, 1, 1, 1);
    m_settingsLayout->addWidget(m_fieldHeightSettingLabel, 1, 0, 1, 1);
    m_settingsLayout->addWidget(m_fieldHeightSettingLineEdit, 1, 1, 1, 1);
    m_settingsLayout->addWidget(m_minesCountSettingLabel, 2, 0, 1, 1);
    m_settingsLayout->addWidget(m_minesCountSettingLineEdit, 2, 1, 1, 1);
    m_settingsLayout->addWidget(m_acceptSettingsBtn, 3, 0, 1, 2);
    m_settingsLayout->addWidget(m_settingsBackBtn, 4, 0, 1, 2);

    connect(m_acceptSettingsBtn, &QPushButton::clicked,
            this, &MainWindow::startGame);

    auto settingsBackBtnLambda{
        [this] {
            m_mode = MainWindowEnums::None;
            m_centralStack->setCurrentIndex(MainWindowEnums::Main);
        }
    };
    connect(m_settingsBackBtn, &QPushButton::clicked, settingsBackBtnLambda);
}

void MainWindow::setupConnectionPage()
{
    m_centralStack->insertWidget(MainWindowEnums::Connection, m_connectionPage);

    m_connectionLayout->addWidget(m_connectionIpLabel, 0, 0, 1, 1);
    m_connectionLayout->addWidget(m_connectionIpLineEdit, 0, 1, 1, 1);
    m_connectionLayout->addWidget(m_connectionAcceptBtn, 1, 0, 1, 2);
    m_connectionLayout->addWidget(m_connectionBackBtn, 2, 0, 1, 2);

    auto connectionAcceptBtnLambda{
        [this] {
            startGame();

            m_connectionIpLineEdit->clear();
        }
    };
    connect(m_connectionAcceptBtn, &QPushButton::clicked,
            connectionAcceptBtnLambda);

    auto connectionBackBtnLambda{
        [this] {
            m_mode = MainWindowEnums::None;
            m_centralStack->setCurrentIndex(MainWindowEnums::Main);
        }
    };
    connect(m_connectionBackBtn, &QPushButton::clicked, connectionBackBtnLambda);
}

void MainWindow::setupWaitConnectionPage()
{
    m_centralStack->insertWidget(MainWindowEnums::WaitConnection,
                                 m_waitConnectionPage);

    m_waitConnectionLayout->addWidget(m_waitConnectionLabel);
}

void MainWindow::setupGamePage()
{
    m_centralStack->insertWidget(MainWindowEnums::Game, m_gamePage);

    m_gameLayout->addWidget(m_gameView, 4);
    m_gameLayout->addWidget(m_infoBar, 1);

    m_gameView->setMinimumSize(800, 600);
    m_gameView->setScene(m_gameField);
    m_gameView->setMouseTracking(true);
}

void MainWindow::setupInfoBar()
{
    m_infoBar->setMinimumSize(200, 600);

    setupInfoBarStatisticsPage();
    setupInfoBarVictoryPage();
    setupInfoBarDefeatPage();
}

void MainWindow::setupInfoBarStatisticsPage()
{
    m_infoBar->insertWidget(MainWindowEnums::Statistics, m_infoBarStatisticsPage);

    m_infoBarStatisticsLayout->addWidget(m_infoBarStatisticsDifficultLabel, 0,
                                         Qt::AlignCenter);
    m_infoBarStatisticsLayout->addWidget(m_timer, 0, Qt::AlignCenter);
    m_infoBarStatisticsLayout->addStretch(1);
}

void MainWindow::setupInfoBarVictoryPage()
{
    m_infoBar->insertWidget(MainWindowEnums::Victory, m_infoBarVictoryPage);

    m_infoBarVictoryLayout->addWidget(m_infoBarVictoryDifficultLabel, 0,
                                      Qt::AlignCenter);
    m_infoBarVictoryLayout->addWidget(m_resultTimerLabel, 0,
                                      Qt::AlignCenter);
    m_infoBarVictoryLayout->addWidget(m_infoBarVictoryToMenuBtn, 0,
                                      Qt::AlignCenter);
    m_infoBarVictoryLayout->addWidget(m_infoBarVictoryRestartBtn, 0,
                                      Qt::AlignCenter);
    m_infoBarVictoryLayout->addStretch(1);

    connect(m_infoBarVictoryToMenuBtn, &QPushButton::clicked,
            this, &MainWindow::endGame);
    connect(m_infoBarVictoryRestartBtn, &QPushButton::clicked,
            this, &MainWindow::restartGame);
}

void MainWindow::setupInfoBarDefeatPage()
{
    m_infoBar->insertWidget(MainWindowEnums::Defeat, m_infoBarDefeatPage);

    m_infoBarDefeatLayout->addWidget(m_infoBarDefeatToMenuBtn, 0, Qt::AlignCenter);
    m_infoBarDefeatLayout->addWidget(m_infoBarDefeatRestartBtn, 0, Qt::AlignCenter);
    m_infoBarDefeatLayout->addStretch(1);

    connect(m_infoBarDefeatToMenuBtn, &QPushButton::clicked,
            this, &MainWindow::endGame);
    connect(m_infoBarDefeatRestartBtn, &QPushButton::clicked,
            this, &MainWindow::restartGame);
}

void MainWindow::startClient()
{
    connect(m_client, &Client::fromOnlineFieldSignal,
            this, &MainWindow::fromOnlineShareFieldSlot);
    connect(m_client, &Client::fromOnlineRestartGameSignal,
            this, &MainWindow::fromOnlineRestartGameSlot);
    connect(m_client, &Client::fromOnlineTimerSignal,
            this, &MainWindow::fromOnlineShareTimerSlot);
}

void MainWindow::connectClientToField()
{
    connect(m_gameField, &Field::toOnlineLeftClickSignal,
            m_client, &Client::toOnlineLeftClickSlot);
    connect(m_gameField, &Field::toOnlineRightClickSignal,
            m_client, &Client::toOnlineRightClickSlot);
    connect(m_gameField, &Field::toOnlineMousePosSignal,
            m_client, &Client::toOnlineMousePosSlot);

    connect(m_client, &Client::fromOnlineLeftClickSignal,
            m_gameField, &Field::fromOnlineLeftClickSlot);
    connect(m_client, &Client::fromOnlineRightClickSignal,
            m_gameField, &Field::fromOnlineRightClickSlot);
    connect(m_client, &Client::fromOnlineMousePosSignal,
            m_gameField, &Field::fromOnlineMousePosSlot);
}

void MainWindow::startHost()
{
    connect(m_host, &Host::fromOnlineWaitFieldSignal,
            this, &MainWindow::fromOnlineWaitFieldSlot);
    connect(m_host, &Host::fromOnlineRestartGameSignal,
            this, &MainWindow::fromOnlineRestartGameSlot);
}

void MainWindow::connectHostToField()
{
    connect(m_gameField, &Field::toOnlineLeftClickSignal,
            m_host, &Host::toOnlineLeftClickSlot);
    connect(m_gameField, &Field::toOnlineRightClickSignal,
            m_host, &Host::toOnlineRightClickSlot);
    connect(m_gameField, &Field::toOnlineMousePosSignal,
            m_host, &Host::toOnlineMousePosSlot);

    connect(m_host, &Host::fromOnlineLeftClickSignal,
            m_gameField, &Field::fromOnlineLeftClickSlot);
    connect(m_host, &Host::fromOnlineRightClickSignal,
            m_gameField, &Field::fromOnlineRightClickSlot);
    connect(m_host, &Host::fromOnlineMousePosSignal,
            m_gameField, &Field::fromOnlineMousePosSlot);
}

void MainWindow::stopClient()
{
    disconnect(m_client, &Client::fromOnlineFieldSignal,
            this, &MainWindow::fromOnlineShareFieldSlot);
    disconnect(m_client, &Client::fromOnlineRestartGameSignal,
            this, &MainWindow::fromOnlineRestartGameSlot);
    disconnect(m_client, &Client::fromOnlineTimerSignal,
            this, &MainWindow::fromOnlineShareTimerSlot);
}

void MainWindow::disconnectClientFromField()
{
    disconnect(m_gameField, &Field::toOnlineLeftClickSignal,
            m_client, &Client::toOnlineLeftClickSlot);
    disconnect(m_gameField, &Field::toOnlineRightClickSignal,
            m_client, &Client::toOnlineRightClickSlot);
    disconnect(m_gameField, &Field::toOnlineMousePosSignal,
            m_client, &Client::toOnlineMousePosSlot);

    disconnect(m_client, &Client::fromOnlineLeftClickSignal,
            m_gameField, &Field::fromOnlineLeftClickSlot);
    disconnect(m_client, &Client::fromOnlineRightClickSignal,
            m_gameField, &Field::fromOnlineRightClickSlot);
    disconnect(m_client, &Client::fromOnlineMousePosSignal,
            m_gameField, &Field::fromOnlineMousePosSlot);
}

void MainWindow::stopHost()
{
    disconnect(m_host, &Host::fromOnlineWaitFieldSignal,
            this, &MainWindow::fromOnlineWaitFieldSlot);
    disconnect(m_host, &Host::fromOnlineRestartGameSignal,
            this, &MainWindow::fromOnlineRestartGameSlot);
}

void MainWindow::disconnectHostFromField()
{
    disconnect(m_gameField, &Field::toOnlineLeftClickSignal,
            m_host, &Host::toOnlineLeftClickSlot);
    disconnect(m_gameField, &Field::toOnlineRightClickSignal,
            m_host, &Host::toOnlineRightClickSlot);
    disconnect(m_gameField, &Field::toOnlineMousePosSignal,
            m_host, &Host::toOnlineMousePosSlot);

    disconnect(m_host, &Host::fromOnlineLeftClickSignal,
            m_gameField, &Field::fromOnlineLeftClickSlot);
    disconnect(m_host, &Host::fromOnlineRightClickSignal,
            m_gameField, &Field::fromOnlineRightClickSlot);
    disconnect(m_host, &Host::fromOnlineMousePosSignal,
            m_gameField, &Field::fromOnlineMousePosSlot);
}

void MainWindow::createField(Field* field)
{
    if (m_gameField)
    {
        m_gameField->deleteLater();
        m_gameField = nullptr;
    }

    m_gameField = field;
    m_gameView->setScene(m_gameField);

    switch (m_mode)
    {
        case MainWindowEnums::Host:
            connectHostToField();
            break;

        case MainWindowEnums::Client:
            connectClientToField();

        default:;
    }

    connect(m_gameField, &Field::gameOverVictorySignal,
            this, &MainWindow::gameOverVictorySlot);
    connect(m_gameField, &Field::gameOverDefeatSignal,
            this, &MainWindow::gameOverDefeatSlot);

    m_infoBarStatisticsDifficultLabel->setText("Сложность: " +
        QString::number(m_gameField->getDifficult(), 'f', 3));
    m_infoBarVictoryDifficultLabel->setText("Сложность: " +
        QString::number(m_gameField->getDifficult(), 'f', 3));
}