#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QComboBox>
#include "LeagueManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);

private slots:
    void onSelectTeam();
    void onPlayRound();
    void onMovePlayerUp();
    void onMovePlayerDown();
    void onSellPlayer();
    void onBuyPlayer();
    void onNewSeason();

private:
    LeagueManager league;

    QLabel *headerLabel;
    QComboBox *teamSelector;
    QPushButton *startTeamBtn;
    QPushButton *playRoundBtn;
    QPushButton *newSeasonBtn;

    QTableWidget *squadTable;
    QTableWidget *standingsTable;
    QTableWidget *marketTable;
    QTextEdit *matchLogText;

    void setupUI();
    void refreshAllViews();
    void refreshSquadTable();
    void refreshStandingsTable();
    void refreshMarketTable();
};

#endif // MAINWINDOW_H
