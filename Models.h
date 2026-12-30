#ifndef MODELS_H
#define MODELS_H

#include <QString>
#include <QVector>

struct Player {
    QString name;
    QString position; // GR, DEF, MED, AVA
    int skill;        // 1 a 99
    int price;
    int goals;

    Player() : skill(50), price(100), goals(0) {}
    Player(const QString &n, const QString &pos, int sk, int pr)
        : name(n), position(pos), skill(sk), price(pr), goals(0) {}
};

struct Team {
    QString name;
    int budget;
    int points;
    int played;
    int wins;
    int draws;
    int losses;
    int goalsFor;
    int goalsAgainst;
    QVector<Player> squad;

    Team() : budget(1000), points(0), played(0), wins(0), draws(0), losses(0), goalsFor(0), goalsAgainst(0) {}
    Team(const QString &n, int b)
        : name(n), budget(b), points(0), played(0), wins(0), draws(0), losses(0), goalsFor(0), goalsAgainst(0) {}

    int getOverallStrength() const {
        if (squad.isEmpty()) return 40;
        int total = 0;
        int count = (squad.size() > 11) ? 11 : squad.size();
        for (int i = 0; i < count; ++i) {
            total += squad[i].skill;
        }
        return total / count;
    }

    int getGoalDifference() const {
        return goalsFor - goalsAgainst;
    }
};

struct MatchResult {
    QString homeTeam;
    QString awayTeam;
    int homeGoals;
    int awayGoals;
    QString eventsLog;

    MatchResult() : homeGoals(0), awayGoals(0) {}
};

#endif // MODELS_H
