#include "Tournament.h"

#include "KnockoutStage.h"
#include "MatchSimulator.h"
#include "TournamentFormat.h"

Tournament::Tournament(const std::vector<Team>& allTeams, const SimulationSettings& simulationSettings)
    : teams(allTeams), settings(simulationSettings) {
    for (size_t teamIndex = 0; teamIndex < teams.size(); ++teamIndex) {
        teamIndexesByGroup[teams[teamIndex].group].push_back(static_cast<int>(teamIndex));
    }
}

TournamentResult Tournament::simulate(std::mt19937& randomGenerator) const {
    MatchSimulator matchSimulator(teams, settings, randomGenerator);
    TournamentResult result;

    for (const auto& [groupName, groupTeamIndexes] : teamIndexesByGroup) {
        result.groupResults[groupName] = playGroup(groupName, groupTeamIndexes, matchSimulator, randomGenerator);
    }

    result.thirdPlacedRanking = rankThirdPlacedTeams(result.groupResults, randomGenerator);
    const std::vector<GroupStanding> qualifiedThirdPlacedTeams(
        result.thirdPlacedRanking.begin(), result.thirdPlacedRanking.begin() + NUMBER_OF_BEST_THIRD_PLACED_TEAMS);

    std::vector<int> remainingTeams = buildRoundOf16Bracket(result.groupResults, qualifiedThirdPlacedTeams, teams);
    remainingTeams = playKnockoutRound(remainingTeams, matchSimulator, result.roundOf16Matches);
    remainingTeams = playKnockoutRound(remainingTeams, matchSimulator, result.quarterFinalMatches);
    remainingTeams = playKnockoutRound(remainingTeams, matchSimulator, result.semiFinalMatches);

    result.finalMatch = matchSimulator.playKnockoutMatch(remainingTeams[0], remainingTeams[1]);
    result.championIndex = result.finalMatch.getWinnerIndex();
    return result;
}
