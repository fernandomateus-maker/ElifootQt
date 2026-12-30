#ifndef LEAGUEMANAGER_H
#define LEAGUEMANAGER_H

#include "Models.h"
#include <QVector>
#include <QStringList>

struct Fixture {
    int homeIndex;
    int awayIndex;
    Fixture() : homeIndex(0), awayIndex(0) {}
    Fixture(int h, int a) : homeIndex(h), awayIndex(a) {}
};

class LeagueManager {
public:
    LeagueManager();
    void initNewSeason(int chosenTeamIndex);

    QVector<Team>& getTeams();
    const QVector<Team>& getTeams() const;
    int getPlayerTeamIndex() const;
    int getCurrentRound() const;
    int getTotalRounds() const;
    bool isSeasonOver() const;

    QVector<MatchResult> simulateCurrentRound();
    QVector<Player>& getTransferMarket();
    bool buyPlayer(int marketIndex, QString &errorMsg);
    bool sellPlayer(int squadIndex, QString &errorMsg);

    QVector<Team> getSortedStandings() const;

private:
    QVector<Team> teams;
    QVector<Player> transferMarket;
    QVector< QVector<Fixture> > schedule;
    int playerTeamIndex;
    int currentRound;

    void createTeamsAndSquads();
    void createTransferMarket();
    void generateDoubleRoundRobin();
    MatchResult simulateSingleMatch(Team &home, Team &away);
};

#endif // LEAGUEMANAGER_H
