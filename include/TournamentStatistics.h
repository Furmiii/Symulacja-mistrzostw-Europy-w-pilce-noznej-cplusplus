#pragma once

#include <array>
#include <vector>

#include "Tournament.h"
#include "TournamentFormat.h"

// Liczniki jednej drużyny zbierane z wielu symulacji turnieju.
struct TeamStatistics {
    std::array<int, TEAMS_PER_GROUP> groupPositionCounts{};  // ile razy zajęła 1., 2., 3., 4. miejsce
    int advancedFromGroupCount = 0;                          // awans do 1/8 finału
    int quarterFinalCount = 0;
    int semiFinalCount = 0;
    int finalCount = 0;
    int championCount = 0;
};

// Zbiera wyniki wielu turniejów i zamienia liczniki na prawdopodobieństwa.
class TournamentStatistics {
public:
    explicit TournamentStatistics(int numberOfTeams);

    void addTournament(const TournamentResult& result);

    int getNumberOfSimulations() const;
    const TeamStatistics& getTeamStatistics(int teamIndex) const;

    // Zamienia liczbę wystąpień na prawdopodobieństwo (0..1) względem liczby symulacji.
    double toProbability(int count) const;

private:
    std::vector<TeamStatistics> statisticsByTeam;
    int numberOfSimulations = 0;
};
