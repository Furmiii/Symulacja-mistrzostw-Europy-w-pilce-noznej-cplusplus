#pragma once

#include <map>
#include <random>
#include <vector>

#include "GroupStage.h"
#include "MatchResult.h"
#include "SimulationSettings.h"
#include "Team.h"

// Pełny przebieg jednego turnieju.
struct TournamentResult {
    std::map<char, GroupResult> groupResults;
    std::vector<GroupStanding> thirdPlacedRanking;  // wszystkie 3. miejsca, pierwsze 4 awansują
    std::vector<MatchResult> roundOf16Matches;
    std::vector<MatchResult> quarterFinalMatches;
    std::vector<MatchResult> semiFinalMatches;
    MatchResult finalMatch;
    int championIndex = -1;
};

class Tournament {
public:
    Tournament(const std::vector<Team>& allTeams, const SimulationSettings& simulationSettings);

    // Symuluje cały turniej: fazę grupową i fazę pucharową.
    TournamentResult simulate(std::mt19937& randomGenerator) const;

private:
    const std::vector<Team>& teams;
    SimulationSettings settings;
    std::map<char, std::vector<int>> teamIndexesByGroup;
};
