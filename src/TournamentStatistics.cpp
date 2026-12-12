#include "TournamentStatistics.h"

TournamentStatistics::TournamentStatistics(int numberOfTeams) : statisticsByTeam(numberOfTeams) {}

void TournamentStatistics::addTournament(const TournamentResult& result) {
    ++numberOfSimulations;

    for (const auto& [groupName, groupResult] : result.groupResults) {
        for (size_t position = 0; position < groupResult.table.size(); ++position) {
            ++statisticsByTeam[groupResult.table[position].teamIndex].groupPositionCounts[position];
        }
    }

    for (const MatchResult& match : result.roundOf16Matches) {
        ++statisticsByTeam[match.homeTeamIndex].advancedFromGroupCount;
        ++statisticsByTeam[match.awayTeamIndex].advancedFromGroupCount;
    }
    for (const MatchResult& match : result.quarterFinalMatches) {
        ++statisticsByTeam[match.homeTeamIndex].quarterFinalCount;
        ++statisticsByTeam[match.awayTeamIndex].quarterFinalCount;
    }
    for (const MatchResult& match : result.semiFinalMatches) {
        ++statisticsByTeam[match.homeTeamIndex].semiFinalCount;
        ++statisticsByTeam[match.awayTeamIndex].semiFinalCount;
    }

    ++statisticsByTeam[result.finalMatch.homeTeamIndex].finalCount;
    ++statisticsByTeam[result.finalMatch.awayTeamIndex].finalCount;
    ++statisticsByTeam[result.championIndex].championCount;
}

int TournamentStatistics::getNumberOfSimulations() const {
    return numberOfSimulations;
}

const TeamStatistics& TournamentStatistics::getTeamStatistics(int teamIndex) const {
    return statisticsByTeam[teamIndex];
}

double TournamentStatistics::toProbability(int count) const {
    if (numberOfSimulations == 0) {
        return 0.0;
    }
    return static_cast<double>(count) / numberOfSimulations;
}
