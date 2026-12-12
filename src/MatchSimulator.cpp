#include "MatchSimulator.h"

#include <cmath>

#include "TournamentFormat.h"

MatchSimulator::MatchSimulator(const std::vector<Team>& allTeams, const SimulationSettings& simulationSettings,
                               std::mt19937& sharedRandomGenerator)
    : teams(allTeams), settings(simulationSettings), randomGenerator(sharedRandomGenerator) {}

double MatchSimulator::calculateWinExpectancy(double eloRating, double opponentEloRating) {
    return 1.0 / (1.0 + std::pow(10.0, (opponentEloRating - eloRating) / 400.0));
}

MatchResult MatchSimulator::playGroupMatch(int homeTeamIndex, int awayTeamIndex) {
    MatchResult result;
    result.homeTeamIndex = homeTeamIndex;
    result.awayTeamIndex = awayTeamIndex;

    const GoalChances goalChances = calculateGoalChances(homeTeamIndex, awayTeamIndex);
    result.homeGoals = simulateGoals(goalChances.homeGoalChance, REGULAR_TIME_INTERVALS);
    result.awayGoals = simulateGoals(goalChances.awayGoalChance, REGULAR_TIME_INTERVALS);
    return result;
}

MatchResult MatchSimulator::playKnockoutMatch(int homeTeamIndex, int awayTeamIndex) {
    MatchResult result;
    result.homeTeamIndex = homeTeamIndex;
    result.awayTeamIndex = awayTeamIndex;

    // Forma drużyn jest losowana raz na cały mecz, więc w dogrywce siła się nie zmienia.
    const GoalChances goalChances = calculateGoalChances(homeTeamIndex, awayTeamIndex);
    result.homeGoals = simulateGoals(goalChances.homeGoalChance, REGULAR_TIME_INTERVALS);
    result.awayGoals = simulateGoals(goalChances.awayGoalChance, REGULAR_TIME_INTERVALS);

    if (result.homeGoals == result.awayGoals) {
        result.wasExtraTimePlayed = true;
        result.homeGoals += simulateGoals(goalChances.homeGoalChance, EXTRA_TIME_INTERVALS);
        result.awayGoals += simulateGoals(goalChances.awayGoalChance, EXTRA_TIME_INTERVALS);
    }

    if (result.homeGoals == result.awayGoals) {
        playPenaltyShootout(result);
    }
    return result;
}

double MatchSimulator::drawMatchDayElo(int teamIndex) {
    const Team& team = teams[teamIndex];
    double matchDayElo = team.eloRating;

    if (team.isHost) {
        matchDayElo += settings.hostEloBonus;
    }
    if (team.formVolatility > 0.0) {
        std::normal_distribution<double> formDistribution(0.0, team.formVolatility);
        matchDayElo += formDistribution(randomGenerator);
    }
    return matchDayElo;
}

MatchSimulator::GoalChances MatchSimulator::calculateGoalChances(int homeTeamIndex, int awayTeamIndex) {
    const double homeMatchDayElo = drawMatchDayElo(homeTeamIndex);
    const double awayMatchDayElo = drawMatchDayElo(awayTeamIndex);
    const double homeWinExpectancy = calculateWinExpectancy(homeMatchDayElo, awayMatchDayElo);

    // Suma szans obu drużyn wynosi zawsze 2 * bazowa szansa, więc średnia liczba goli w meczu
    // jest stała, a różnica sił decyduje tylko o tym, która drużyna strzela częściej.
    GoalChances goalChances;
    goalChances.homeGoalChance = 2.0 * settings.baseGoalChancePerInterval * homeWinExpectancy;
    goalChances.awayGoalChance = 2.0 * settings.baseGoalChancePerInterval * (1.0 - homeWinExpectancy);
    return goalChances;
}

int MatchSimulator::simulateGoals(double goalChancePerInterval, int numberOfIntervals) {
    std::bernoulli_distribution isGoalScoredInInterval(goalChancePerInterval);
    int goals = 0;
    for (int interval = 0; interval < numberOfIntervals; ++interval) {
        if (isGoalScoredInInterval(randomGenerator)) {
            ++goals;
        }
    }
    return goals;
}

bool MatchSimulator::isPenaltyScored() {
    std::bernoulli_distribution penaltyDistribution(settings.penaltySuccessChance);
    return penaltyDistribution(randomGenerator);
}

void MatchSimulator::playPenaltyShootout(MatchResult& result) {
    result.wasPenaltyShootout = true;
    int homePenalties = 0;
    int awayPenalties = 0;

    // Seria 5 rzutów, przerywana gdy jedna drużyna nie może już dogonić drugiej.
    for (int round = 1; round <= REGULAR_PENALTY_ROUNDS; ++round) {
        if (isPenaltyScored()) {
            ++homePenalties;
        }
        const int awayKicksLeftAfterHomeKick = REGULAR_PENALTY_ROUNDS - round + 1;
        const int homeKicksLeft = REGULAR_PENALTY_ROUNDS - round;
        if (homePenalties > awayPenalties + awayKicksLeftAfterHomeKick || awayPenalties > homePenalties + homeKicksLeft) {
            break;
        }

        if (isPenaltyScored()) {
            ++awayPenalties;
        }
        const int awayKicksLeft = REGULAR_PENALTY_ROUNDS - round;
        if (homePenalties > awayPenalties + awayKicksLeft || awayPenalties > homePenalties + homeKicksLeft) {
            break;
        }
    }

    // Seria "nagłej śmierci" - po jednym rzucie, aż jedna drużyna strzeli, a druga nie.
    while (homePenalties == awayPenalties) {
        if (isPenaltyScored()) {
            ++homePenalties;
        }
        if (isPenaltyScored()) {
            ++awayPenalties;
        }
    }

    result.homePenaltyGoals = homePenalties;
    result.awayPenaltyGoals = awayPenalties;
}
