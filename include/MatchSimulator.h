#pragma once

#include <random>
#include <vector>

#include "MatchResult.h"
#include "SimulationSettings.h"
#include "Team.h"

// Symuluje pojedyncze mecze na podstawie rankingu ELO drużyn.
//
// Model: mecz dzielimy na 15-minutowe przedziały. W każdym przedziale drużyna może strzelić
// gola z prawdopodobieństwem zależnym od jej oczekiwanego wyniku według ELO.
// Siła drużyny w danym meczu = ELO + premia gospodarza + losowa forma (rozkład normalny).
class MatchSimulator {
public:
    MatchSimulator(const std::vector<Team>& allTeams, const SimulationSettings& simulationSettings,
                   std::mt19937& sharedRandomGenerator);

    // Mecz grupowy: 90 minut, remis jest możliwy.
    MatchResult playGroupMatch(int homeTeamIndex, int awayTeamIndex);

    // Mecz pucharowy: przy remisie dogrywka, a potem rzuty karne.
    MatchResult playKnockoutMatch(int homeTeamIndex, int awayTeamIndex);

    // Oczekiwany wynik drużyny (od 0 do 1) według wzoru ELO.
    static double calculateWinExpectancy(double eloRating, double opponentEloRating);

private:
    struct GoalChances {
        double homeGoalChance = 0.0;
        double awayGoalChance = 0.0;
    };

    double drawMatchDayElo(int teamIndex);
    GoalChances calculateGoalChances(int homeTeamIndex, int awayTeamIndex);
    int simulateGoals(double goalChancePerInterval, int numberOfIntervals);
    void playPenaltyShootout(MatchResult& result);
    bool isPenaltyScored();

    const std::vector<Team>& teams;
    SimulationSettings settings;
    std::mt19937& randomGenerator;
};
