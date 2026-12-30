#include "LeagueManager.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

static bool compareStandings(const Team &a, const Team &b) {
    if (a.points != b.points) return a.points > b.points;
    if (a.getGoalDifference() != b.getGoalDifference()) return a.getGoalDifference() > b.getGoalDifference();
    return a.goalsFor > b.goalsFor;
}

LeagueManager::LeagueManager() : playerTeamIndex(0), currentRound(0) {
    std::srand(static_cast<unsigned int>(std::time(0)));
    createTeamsAndSquads();
    createTransferMarket();
    generateDoubleRoundRobin();
}

void LeagueManager::initNewSeason(int chosenTeamIndex) {
    playerTeamIndex = chosenTeamIndex;
    currentRound = 0;
    createTeamsAndSquads();
    createTransferMarket();
    generateDoubleRoundRobin();
}

void LeagueManager::createTeamsAndSquads() {
    teams.clear();

    // 8 Equipas Portuguesas
    Team t0("SL Benfica", 2500);
    t0.squad.append(Player("Trubin", "GR", 82, 600));
    t0.squad.append(Player("Antonio Silva", "DEF", 83, 700));
    t0.squad.append(Player("Otamendi", "DEF", 81, 500));
    t0.squad.append(Player("Bah", "DEF", 79, 450));
    t0.squad.append(Player("Carreras", "DEF", 78, 420));
    t0.squad.append(Player("Florentino", "MED", 80, 500));
    t0.squad.append(Player("Kokcu", "MED", 82, 650));
    t0.squad.append(Player("Aursnes", "MED", 81, 550));
    t0.squad.append(Player("Di Maria", "AVA", 85, 800));
    t0.squad.append(Player("Aktürkoglu", "AVA", 81, 600));
    t0.squad.append(Player("Pavlidis", "AVA", 80, 580));
    t0.squad.append(Player("Barreiro", "MED", 76, 350));

    Team t1("FC Porto", 2400);
    t1.squad.append(Player("Diogo Costa", "GR", 85, 800));
    t1.squad.append(Player("Nehuen Perez", "DEF", 80, 520));
    t1.squad.append(Player("Otavio", "DEF", 78, 420));
    t1.squad.append(Player("Martim Fernandes", "DEF", 77, 400));
    t1.squad.append(Player("Moura", "DEF", 78, 410));
    t1.squad.append(Player("Alan Varela", "MED", 82, 650));
    t1.squad.append(Player("Nico Gonzalez", "MED", 81, 600));
    t1.squad.append(Player("Fabio Vieira", "MED", 80, 580));
    t1.squad.append(Player("Galeno", "AVA", 81, 600));
    t1.squad.append(Player("Pepe", "AVA", 80, 550));
    t1.squad.append(Player("Samu Omorodion", "AVA", 82, 680));
    t1.squad.append(Player("Eustaquio", "MED", 77, 380));

    Team t2("Sporting CP", 2450);
    t2.squad.append(Player("Israel", "GR", 78, 420));
    t2.squad.append(Player("Goncalo Inacio", "DEF", 83, 700));
    t2.squad.append(Player("Diomande", "DEF", 82, 650));
    t2.squad.append(Player("Quenda", "DEF", 79, 500));
    t2.squad.append(Player("Nuno Santos", "DEF", 79, 450));
    t2.squad.append(Player("Hjulmand", "MED", 83, 720));
    t2.squad.append(Player("Morita", "MED", 81, 560));
    t2.squad.append(Player("Pedro Goncalves", "MED", 84, 780));
    t2.squad.append(Player("Trincao", "AVA", 82, 640));
    t2.squad.append(Player("Edwards", "AVA", 80, 540));
    t2.squad.append(Player("Gyokeres", "AVA", 87, 950));
    t2.squad.append(Player("Braganca", "MED", 78, 400));

    Team t3("SC Braga", 1600);
    t3.squad.append(Player("Matheus", "GR", 79, 430));
    t3.squad.append(Player("Niakate", "DEF", 77, 380));
    t3.squad.append(Player("Paulo Oliveira", "DEF", 76, 350));
    t3.squad.append(Player("Victor Gomez", "DEF", 77, 370));
    t3.squad.append(Player("Adrian Marin", "DEF", 75, 320));
    t3.squad.append(Player("Joao Moutinho", "MED", 79, 400));
    t3.squad.append(Player("Zalazar", "MED", 79, 440));
    t3.squad.append(Player("Carvalho", "MED", 76, 340));
    t3.squad.append(Player("Ricardo Horta", "AVA", 82, 620));
    t3.squad.append(Player("Bruma", "AVA", 80, 520));
    t3.squad.append(Player("El Ouazzani", "AVA", 77, 390));
    t3.squad.append(Player("Gabri Martinez", "AVA", 75, 310));

    Team t4("Vitoria SC", 1200);
    t4.squad.append(Player("Bruno Varela", "GR", 77, 360));
    t4.squad.append(Player("Borevkovic", "DEF", 75, 310));
    t4.squad.append(Player("Jorge Fernandes", "DEF", 75, 300));
    t4.squad.append(Player("Alberto", "DEF", 74, 280));
    t4.squad.append(Player("Joao Mendes", "DEF", 74, 280));
    t4.squad.append(Player("Tiago Silva", "MED", 78, 410));
    t4.squad.append(Player("Handel", "MED", 77, 380));
    t4.squad.append(Player("Samu", "MED", 75, 310));
    t4.squad.append(Player("Nuno Santos V", "AVA", 75, 300));
    t4.squad.append(Player("Kaio Cesar", "AVA", 76, 340));
    t4.squad.append(Player("Nelson Oliveira", "AVA", 76, 330));
    t4.squad.append(Player("Ramirez", "AVA", 74, 270));

    Team t5("Boavista FC", 900);
    t5.squad.append(Player("Joao Goncalves", "GR", 74, 260));
    t5.squad.append(Player("Abascal", "DEF", 74, 270));
    t5.squad.append(Player("Ferreira", "DEF", 72, 230));
    t5.squad.append(Player("Pedro Gomes", "DEF", 71, 210));
    t5.squad.append(Player("Onyemaechi", "DEF", 74, 270));
    t5.squad.append(Player("Perez", "MED", 75, 290));
    t5.squad.append(Player("Reisinho", "MED", 74, 270));
    t5.squad.append(Player("Vukotic", "MED", 73, 250));
    t5.squad.append(Player("Agra", "AVA", 74, 260));
    t5.squad.append(Player("Bozernik", "AVA", 75, 300));
    t5.squad.append(Player("Lourenco", "AVA", 72, 220));
    t5.squad.append(Player("Silva", "MED", 70, 190));

    Team t6("FC Famalicao", 1050);
    t6.squad.append(Player("Zlobin", "GR", 74, 260));
    t6.squad.append(Player("Mihaj", "DEF", 75, 290));
    t6.squad.append(Player("De Haas", "DEF", 74, 270));
    t6.squad.append(Player("Calegari", "DEF", 73, 250));
    t6.squad.append(Player("Rafa Soares", "DEF", 74, 260));
    t6.squad.append(Player("Topic", "MED", 75, 300));
    t6.squad.append(Player("Youssouf", "MED", 76, 330));
    t6.squad.append(Player("Gustavo Sa", "MED", 78, 420));
    t6.squad.append(Player("Sorriso", "AVA", 75, 290));
    t6.squad.append(Player("Rochinha", "AVA", 74, 270));
    t6.squad.append(Player("Aranda", "AVA", 75, 300));
    t6.squad.append(Player("Mario Gonzalez", "AVA", 74, 280));

    Team t7("Gil Vicente", 950);
    t7.squad.append(Player("Andrew", "GR", 75, 290));
    t7.squad.append(Player("Ruben Fernandes", "DEF", 74, 260));
    t7.squad.append(Player("Buatu", "DEF", 73, 240));
    t7.squad.append(Player("Ze Carlos", "DEF", 74, 270));
    t7.squad.append(Player("Kazu", "DEF", 72, 220));
    t7.squad.append(Player("Mory Gbane", "MED", 74, 270));
    t7.squad.append(Player("Fujimoto", "MED", 77, 380));
    t7.squad.append(Player("Santi Garcia", "MED", 73, 250));
    t7.squad.append(Player("Felix Correia", "AVA", 75, 300));
    t7.squad.append(Player("Touré", "AVA", 74, 270));
    t7.squad.append(Player("Jorge Aguirre", "AVA", 74, 260));
    t7.squad.append(Player("Cauê", "AVA", 72, 220));

    teams.append(t0);
    teams.append(t1);
    teams.append(t2);
    teams.append(t3);
    teams.append(t4);
    teams.append(t5);
    teams.append(t6);
    teams.append(t7);
}

void LeagueManager::createTransferMarket() {
    transferMarket.clear();
    transferMarket.append(Player("Cristiano Ronaldo", "AVA", 88, 1100));
    transferMarket.append(Player("Bernardo Silva", "MED", 88, 1200));
    transferMarket.append(Player("Bruno Fernandes", "MED", 87, 1150));
    transferMarket.append(Player("Ruben Dias", "DEF", 88, 1180));
    transferMarket.append(Player("Rafael Leao", "AVA", 86, 1050));
    transferMarket.append(Player("Joao Neves", "MED", 84, 900));
    transferMarket.append(Player("Vitinha", "MED", 85, 950));
    transferMarket.append(Player("Nuno Mendes", "DEF", 84, 880));
    transferMarket.append(Player("Rui Patricio", "GR", 79, 400));
    transferMarket.append(Player("Quaresma (Lenda)", "AVA", 80, 480));
    transferMarket.append(Player("Deco (Lenda)", "MED", 86, 980));
    transferMarket.append(Player("Eusebio (Lenda)", "AVA", 92, 1600));
}

void LeagueManager::generateDoubleRoundRobin() {
    schedule.clear();
    int n = teams.size();
    QVector<int> idx;
    for (int i = 0; i < n; ++i) idx.append(i);

    int roundsPerHalf = n - 1;
    // 1ª Volta
    for (int r = 0; r < roundsPerHalf; ++r) {
        QVector<Fixture> roundFixtures;
        for (int i = 0; i < n / 2; ++i) {
            int home = idx[i];
            int away = idx[n - 1 - i];
            if (r % 2 == 1) {
                std::swap(home, away);
            }
            roundFixtures.append(Fixture(home, away));
        }
        schedule.append(roundFixtures);

        // Rodar índices mantendo o primeiro fixo
        int last = idx.last();
        for (int i = n - 1; i > 1; --i) {
            idx[i] = idx[i - 1];
        }
        idx[1] = last;
    }

    // 2ª Volta (inverter casa/fora)
    for (int r = 0; r < roundsPerHalf; ++r) {
        QVector<Fixture> secondHalfFixtures;
        for (int i = 0; i < schedule[r].size(); ++i) {
            Fixture f = schedule[r][i];
            secondHalfFixtures.append(Fixture(f.awayIndex, f.homeIndex));
        }
        schedule.append(secondHalfFixtures);
    }
}

QVector<Team>& LeagueManager::getTeams() {
    return teams;
}

const QVector<Team>& LeagueManager::getTeams() const {
    return teams;
}

int LeagueManager::getPlayerTeamIndex() const {
    return playerTeamIndex;
}

int LeagueManager::getCurrentRound() const {
    return currentRound;
}

int LeagueManager::getTotalRounds() const {
    return schedule.size();
}

bool LeagueManager::isSeasonOver() const {
    return currentRound >= schedule.size();
}

MatchResult LeagueManager::simulateSingleMatch(Team &home, Team &away) {
    MatchResult res;
    res.homeTeam = home.name;
    res.awayTeam = away.name;

    int homeStr = home.getOverallStrength() + 3; // Fator casa (+3)
    int awayStr = away.getOverallStrength();

    int diff = homeStr - awayStr;

    // Probabilidade base de golos
    int homeChances = 3 + (diff / 4);
    int awayChances = 3 - (diff / 4);
    if (homeChances < 1) homeChances = 1;
    if (awayChances < 1) awayChances = 1;

    QStringList events;

    // Simular 90 minutos em blocos
    for (int min = 5; min <= 90; min += 5) {
        int roll = std::rand() % 100;
        if (roll < homeChances * 4) {
            res.homeGoals++;
            // Escolher marcador (mais provável avançados/médios)
            int scorerIdx = (std::rand() % home.squad.size());
            if (home.squad.size() >= 11) {
                scorerIdx = 5 + (std::rand() % 6);
            }
            home.squad[scorerIdx].goals++;
            events.append(QString("%1' GOLO %2 (%3)")
                          .arg(min).arg(home.name).arg(home.squad[scorerIdx].name));
        } else if (roll > 100 - (awayChances * 4)) {
            res.awayGoals++;
            int scorerIdx = (std::rand() % away.squad.size());
            if (away.squad.size() >= 11) {
                scorerIdx = 5 + (std::rand() % 6);
            }
            away.squad[scorerIdx].goals++;
            events.append(QString("%1' GOLO %2 (%3)")
                          .arg(min).arg(away.name).arg(away.squad[scorerIdx].name));
        }
    }

    // Atualizar estatísticas
    home.played++;
    away.played++;
    home.goalsFor += res.homeGoals;
    home.goalsAgainst += res.awayGoals;
    away.goalsFor += res.awayGoals;
    away.goalsAgainst += res.homeGoals;

    if (res.homeGoals > res.awayGoals) {
        home.wins++;
        home.points += 3;
        away.losses++;
        home.budget += 120; // Receita bilheteira + prémio vitória
        away.budget += 30;
    } else if (res.homeGoals < res.awayGoals) {
        away.wins++;
        away.points += 3;
        home.losses++;
        home.budget += 60;
        away.budget += 100;
    } else {
        home.draws++;
        away.draws++;
        home.points += 1;
        away.points += 1;
        home.budget += 80;
        away.budget += 60;
    }

    if (events.isEmpty()) {
        res.eventsLog = "Jogo disputado a meio-campo sem grandes oportunidades.";
    } else {
        res.eventsLog = events.join(" | ");
    }

    return res;
}

QVector<MatchResult> LeagueManager::simulateCurrentRound() {
    QVector<MatchResult> results;
    if (isSeasonOver()) return results;

    const QVector<Fixture> &roundFixtures = schedule[currentRound];
    for (int i = 0; i < roundFixtures.size(); ++i) {
        Fixture f = roundFixtures[i];
        MatchResult r = simulateSingleMatch(teams[f.homeIndex], teams[f.awayIndex]);
        results.append(r);
    }

    currentRound++;
    return results;
}

QVector<Player>& LeagueManager::getTransferMarket() {
    return transferMarket;
}

bool LeagueManager::buyPlayer(int marketIndex, QString &errorMsg) {
    if (marketIndex < 0 || marketIndex >= transferMarket.size()) {
        errorMsg = "Jogador invalido.";
        return false;
    }
    Team &myTeam = teams[playerTeamIndex];
    Player p = transferMarket[marketIndex];

    if (myTeam.budget < p.price) {
        errorMsg = "Orcamento insuficiente para contratar este jogador!";
        return false;
    }
    if (myTeam.squad.size() >= 18) {
        errorMsg = "Plantel cheio (maximo 18 jogadores). Vende alguem primeiro.";
        return false;
    }

    myTeam.budget -= p.price;
    myTeam.squad.append(p);
    transferMarket.remove(marketIndex);
    return true;
}

bool LeagueManager::sellPlayer(int squadIndex, QString &errorMsg) {
    Team &myTeam = teams[playerTeamIndex];
    if (squadIndex < 0 || squadIndex >= myTeam.squad.size()) {
        errorMsg = "Jogador invalido.";
        return false;
    }
    if (myTeam.squad.size() <= 11) {
        errorMsg = "Nao podes ter menos de 11 jogadores no plantel!";
        return false;
    }

    Player p = myTeam.squad[squadIndex];
    int sellValue = (p.price * 80) / 100; // Vende por 80% do valor
    myTeam.budget += sellValue;
    myTeam.squad.remove(squadIndex);
    transferMarket.append(p);
    return true;
}

QVector<Team> LeagueManager::getSortedStandings() const {
    QVector<Team> copy = teams;
    std::sort(copy.begin(), copy.end(), compareStandings);
    return copy;
}
