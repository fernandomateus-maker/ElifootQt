#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTabWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QGroupBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setWindowTitle("Elifoot Classic Qt - Liga Portuguesa");
    resize(920, 620);

    setupUI();
    refreshAllViews();
}

void MainWindow::setupUI() {
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    // Barra Superior (Estilo Retro Verde Elifoot)
    QGroupBox *topBox = new QGroupBox("Clube & Campeonato", this);
    topBox->setStyleSheet("QGroupBox { background-color: #1b5e20; color: white; font-weight: bold; border-radius: 5px; padding: 8px; }");
    QHBoxLayout *topLayout = new QHBoxLayout(topBox);

    headerLabel = new QLabel("Escolhe a tua equipa:", this);
    headerLabel->setStyleSheet("color: #ffeb3b; font-size: 14px; font-weight: bold;");
    topLayout->addWidget(headerLabel);

    teamSelector = new QComboBox(this);
    const QVector<Team> &teams = league.getTeams();
    for (int i = 0; i < teams.size(); ++i) {
        teamSelector->addItem(teams[i].name);
    }
    topLayout->addWidget(teamSelector);

    startTeamBtn = new QPushButton("Assumir Clube", this);
    connect(startTeamBtn, SIGNAL(clicked()), this, SLOT(onSelectTeam()));
    topLayout->addWidget(startTeamBtn);

    topLayout->addStretch();

    playRoundBtn = new QPushButton("JOGAR JORNADA", this);
    playRoundBtn->setStyleSheet("background-color: #fbc02d; color: black; font-weight: bold; padding: 8px 16px;");
    connect(playRoundBtn, SIGNAL(clicked()), this, SLOT(onPlayRound()));
    topLayout->addWidget(playRoundBtn);

    newSeasonBtn = new QPushButton("Nova Epoca", this);
    newSeasonBtn->setVisible(false);
    connect(newSeasonBtn, SIGNAL(clicked()), this, SLOT(onNewSeason()));
    topLayout->addWidget(newSeasonBtn);

    mainLayout->addWidget(topBox);

    // Separadores principais
    QTabWidget *tabs = new QTabWidget(this);

    // --- TAB 1: PLANTEL E TÁTICA ---
    QWidget *squadTab = new QWidget(this);
    QVBoxLayout *squadLayout = new QVBoxLayout(squadTab);

    QLabel *squadHint = new QLabel("Os primeiros 11 jogadores da lista sao os TITULARES que entram em campo.", this);
    squadLayout->addWidget(squadHint);

    squadTable = new QTableWidget(0, 5, this);
    QStringList squadHeaders;
    squadHeaders << "Estado" << "Nome" << "Posicao" << "Forca" << "Golos";
    squadTable->setHorizontalHeaderLabels(squadHeaders);
    squadTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    squadTable->setSelectionMode(QAbstractItemView::SingleSelection);
    squadTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    squadTable->horizontalHeader()->setStretchLastSection(true);
    squadLayout->addWidget(squadTable);

    QHBoxLayout *squadBtnsLayout = new QHBoxLayout();
    QPushButton *upBtn = new QPushButton("Subir na Escalacao (Titular)", this);
    QPushButton *downBtn = new QPushButton("Descer na Escalacao (Suplente)", this);
    QPushButton *sellBtn = new QPushButton("Vender Jogador (80% Valor)", this);

    connect(upBtn, SIGNAL(clicked()), this, SLOT(onMovePlayerUp()));
    connect(downBtn, SIGNAL(clicked()), this, SLOT(onMovePlayerDown()));
    connect(sellBtn, SIGNAL(clicked()), this, SLOT(onSellPlayer()));

    squadBtnsLayout->addWidget(upBtn);
    squadBtnsLayout->addWidget(downBtn);
    squadBtnsLayout->addStretch();
    squadBtnsLayout->addWidget(sellBtn);
    squadLayout->addLayout(squadBtnsLayout);

    tabs->addTab(squadTab, "Meu Plantel");

    // --- TAB 2: CLASSIFICAÇÃO E RESULTADOS ---
    QWidget *leagueTab = new QWidget(this);
    QVBoxLayout *leagueLayout = new QVBoxLayout(leagueTab);

    standingsTable = new QTableWidget(0, 8, this);
    QStringList standHeaders;
    standHeaders << "Pos" << "Equipa" << "Pts" << "J" << "V" << "E" << "D" << "Golos (GM-GS)";
    standingsTable->setHorizontalHeaderLabels(standHeaders);
    standingsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    standingsTable->horizontalHeader()->setStretchLastSection(true);
    leagueLayout->addWidget(standingsTable);

    QLabel *logLabel = new QLabel("Resultados e Marcadores da Ultima Jornada:", this);
    leagueLayout->addWidget(logLabel);

    matchLogText = new QTextEdit(this);
    matchLogText->setReadOnly(true);
    matchLogText->setMaximumHeight(170);
    matchLogText->setStyleSheet("background-color: #111; color: #00e676; font-family: monospace;");
    leagueLayout->addWidget(matchLogText);

    tabs->addTab(leagueTab, "Classificacao & Resultados");

    // --- TAB 3: MERCADO DE TRANSFERÊNCIAS ---
    QWidget *marketTab = new QWidget(this);
    QVBoxLayout *marketLayout = new QVBoxLayout(marketTab);

    marketTable = new QTableWidget(0, 4, this);
    QStringList marketHeaders;
    marketHeaders << "Jogador" << "Posicao" << "Forca" << "Preco (Contos)";
    marketTable->setHorizontalHeaderLabels(marketHeaders);
    marketTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    marketTable->setSelectionMode(QAbstractItemView::SingleSelection);
    marketTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    marketTable->horizontalHeader()->setStretchLastSection(true);
    marketLayout->addWidget(marketTable);

    QPushButton *buyBtn = new QPushButton("Comprar Jogador Selecionado", this);
    buyBtn->setStyleSheet("background-color: #2e7d32; color: white; font-weight: bold; padding: 6px;");
    connect(buyBtn, SIGNAL(clicked()), this, SLOT(onBuyPlayer()));
    marketLayout->addWidget(buyBtn);

    tabs->addTab(marketTab, "Mercado de Transferencias");

    mainLayout->addWidget(tabs);
}

void MainWindow::onSelectTeam() {
    int idx = teamSelector->currentIndex();
    league.initNewSeason(idx);
    matchLogText->clear();
    newSeasonBtn->setVisible(false);
    playRoundBtn->setEnabled(true);
    refreshAllViews();
}

void MainWindow::onNewSeason() {
    league.initNewSeason(league.getPlayerTeamIndex());
    matchLogText->clear();
    newSeasonBtn->setVisible(false);
    playRoundBtn->setEnabled(true);
    refreshAllViews();
}

void MainWindow::onPlayRound() {
    if (league.isSeasonOver()) return;

    int roundNum = league.getCurrentRound() + 1;
    QVector<MatchResult> results = league.simulateCurrentRound();

    QString logOutput;
    logOutput += QString("=== JORNADA %1 / %2 ===\n").arg(roundNum).arg(league.getTotalRounds());
    for (int i = 0; i < results.size(); ++i) {
        const MatchResult &r = results[i];
        logOutput += QString("%1 %2 - %3 %4\n   -> %5\n")
                     .arg(r.homeTeam)
                     .arg(r.homeGoals)
                     .arg(r.awayGoals)
                     .arg(r.awayTeam)
                     .arg(r.eventsLog);
    }

    matchLogText->setPlainText(logOutput);
    refreshAllViews();

    if (league.isSeasonOver()) {
        QVector<Team> finalStandings = league.getSortedStandings();
        QString champion = finalStandings[0].name;
        QMessageBox::information(this, "Fim da Epoca!",
            QString("O campeonato terminou!\n\nCampeao Nacional: %1\nA tua equipa terminou com %2 pontos.")
            .arg(champion)
            .arg(league.getTeams()[league.getPlayerTeamIndex()].points));

        playRoundBtn->setEnabled(false);
        newSeasonBtn->setVisible(true);
    }
}

void MainWindow::onMovePlayerUp() {
    int row = squadTable->currentRow();
    if (row <= 0) return;

    Team &myTeam = league.getTeams()[league.getPlayerTeamIndex()];
    std::swap(myTeam.squad[row], myTeam.squad[row - 1]);
    refreshSquadTable();
    squadTable->selectRow(row - 1);
    refreshAllViews();
}

void MainWindow::onMovePlayerDown() {
    int row = squadTable->currentRow();
    Team &myTeam = league.getTeams()[league.getPlayerTeamIndex()];
    if (row < 0 || row >= myTeam.squad.size() - 1) return;

    std::swap(myTeam.squad[row], myTeam.squad[row + 1]);
    refreshSquadTable();
    squadTable->selectRow(row + 1);
    refreshAllViews();
}

void MainWindow::onSellPlayer() {
    int row = squadTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Aviso", "Seleciona um jogador do teu plantel para vender.");
        return;
    }

    QString err;
    if (league.sellPlayer(row, err)) {
        refreshAllViews();
    } else {
        QMessageBox::warning(this, "Transferencia Recusada", err);
    }
}

void MainWindow::onBuyPlayer() {
    int row = marketTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Aviso", "Seleciona um jogador no mercado para comprar.");
        return;
    }

    QString err;
    if (league.buyPlayer(row, err)) {
        refreshAllViews();
        QMessageBox::information(this, "Contratacao", "Jogador contratado com sucesso!");
    } else {
        QMessageBox::warning(this, "Transferencia Recusada", err);
    }
}

void MainWindow::refreshAllViews() {
    const Team &myTeam = league.getTeams()[league.getPlayerTeamIndex()];
    headerLabel->setText(
        QString("Clube: %1 | Forca Titular: %2 | Caixa: %3 Contos | Jornada: %4/%5")
        .arg(myTeam.name)
        .arg(myTeam.getOverallStrength())
        .arg(myTeam.budget)
        .arg(league.getCurrentRound())
        .arg(league.getTotalRounds())
    );

    refreshSquadTable();
    refreshStandingsTable();
    refreshMarketTable();
}

void MainWindow::refreshSquadTable() {
    const Team &myTeam = league.getTeams()[league.getPlayerTeamIndex()];
    squadTable->setRowCount(myTeam.squad.size());

    for (int i = 0; i < myTeam.squad.size(); ++i) {
        const Player &p = myTeam.squad[i];
        QString status = (i < 11) ? "TITULAR" : "Suplente";

        QTableWidgetItem *itemStatus = new QTableWidgetItem(status);
        if (i < 11) {
            itemStatus->setBackground(QColor(200, 230, 201));
        }

        squadTable->setItem(i, 0, itemStatus);
        squadTable->setItem(i, 1, new QTableWidgetItem(p.name));
        squadTable->setItem(i, 2, new QTableWidgetItem(p.position));
        squadTable->setItem(i, 3, new QTableWidgetItem(QString::number(p.skill)));
        squadTable->setItem(i, 4, new QTableWidgetItem(QString::number(p.goals)));
    }
}

void MainWindow::refreshStandingsTable() {
    QVector<Team> standings = league.getSortedStandings();
    standingsTable->setRowCount(standings.size());

    QString myTeamName = league.getTeams()[league.getPlayerTeamIndex()].name;

    for (int i = 0; i < standings.size(); ++i) {
        const Team &t = standings[i];
        bool isMine = (t.name == myTeamName);

        QStringList cols;
        cols << QString::number(i + 1)
             << t.name
             << QString::number(t.points)
             << QString::number(t.played)
             << QString::number(t.wins)
             << QString::number(t.draws)
             << QString::number(t.losses)
             << QString("%1 - %2").arg(t.goalsFor).arg(t.goalsAgainst);

        for (int c = 0; c < cols.size(); ++c) {
            QTableWidgetItem *item = new QTableWidgetItem(cols[c]);
            if (isMine) {
                item->setBackground(QColor(255, 249, 196));
            }
            standingsTable->setItem(i, c, item);
        }
    }
}

void MainWindow::refreshMarketTable() {
    const QVector<Player> &market = league.getTransferMarket();
    marketTable->setRowCount(market.size());

    for (int i = 0; i < market.size(); ++i) {
        const Player &p = market[i];
        marketTable->setItem(i, 0, new QTableWidgetItem(p.name));
        marketTable->setItem(i, 1, new QTableWidgetItem(p.position));
        marketTable->setItem(i, 2, new QTableWidgetItem(QString::number(p.skill)));
        marketTable->setItem(i, 3, new QTableWidgetItem(QString::number(p.price)));
    }
}
