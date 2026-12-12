#include "GroupStage.h"

#include <algorithm>

#include "TournamentFormat.h"

namespace {

bool isRankedHigher(const GroupStanding& first, const GroupStanding& second) {
    if (first.points != second.points) {
        return first.points > second.points;
    }
    if (first.getGoalDifference() != second.getGoalDifference()) {
        return first.getGoalDifference() > second.getGoalDifference();
    }
    if (first.goalsFor != second.goalsFor) {
        return first.goalsFor > second.goalsFor;
    }
    return first.wins > second.wins;
}

void addMatchToStanding(GroupStanding& standing, int goalsScored, int goalsConceded) {
    ++standing.matchesPlayed;
    standing.goalsFor += goalsScored;
    standing.goalsAgainst += goalsConceded;

    if (goalsScored > goalsConceded) {
        ++standing.wins;
        standing.points += POINTS_FOR_WIN;
    } else if (goalsScored == goalsConceded) {
        ++standing.draws;
        standing.points += POINTS_FOR_DRAW;
    } else {
        ++standing.losses;
    }
}

GroupStanding& findStanding(std::vector<GroupStanding>& standings, int teamIndex) {
    for (GroupStanding& standing : standings) {
        if (standing.teamIndex == teamIndex) {
            return standing;
        }
    }
    // Nie powinno się zdarzyć - każda drużyna z meczu jest w tabeli swojej grupy.
    return standings.front();
}

}  // namespace

void sortStandings(std::vector<GroupStanding>& standings, std::mt19937& randomGenerator) {
    // Najpierw losowo mieszamy kolejność, a potem stosujemy sortowanie stabilne.
    // Dzięki temu drużyny równe pod każdym względem zostaną ustawione losowo.
    std::shuffle(standings.begin(), standings.end(), randomGenerator);
    std::stable_sort(standings.begin(), standings.end(), isRankedHigher);
}

GroupResult playGroup(char groupName, const std::vector<int>& teamIndexes, MatchSimulator& matchSimulator,
                      std::mt19937& randomGenerator) {
    GroupResult groupResult;
    groupResult.groupName = groupName;

    for (int teamIndex : teamIndexes) {
        GroupStanding standing;
        standing.teamIndex = teamIndex;
        groupResult.table.push_back(standing);
    }

    for (size_t firstTeam = 0; firstTeam < teamIndexes.size(); ++firstTeam) {
        for (size_t secondTeam = firstTeam + 1; secondTeam < teamIndexes.size(); ++secondTeam) {
            const MatchResult match = matchSimulator.playGroupMatch(teamIndexes[firstTeam], teamIndexes[secondTeam]);
            groupResult.matches.push_back(match);

            addMatchToStanding(findStanding(groupResult.table, match.homeTeamIndex), match.homeGoals, match.awayGoals);
            addMatchToStanding(findStanding(groupResult.table, match.awayTeamIndex), match.awayGoals, match.homeGoals);
        }
    }

    sortStandings(groupResult.table, randomGenerator);
    return groupResult;
}

std::vector<GroupStanding> rankThirdPlacedTeams(const std::map<char, GroupResult>& groupResults,
                                                std::mt19937& randomGenerator) {
    const int thirdPlaceIndex = 2;
    std::vector<GroupStanding> thirdPlacedTeams;
    for (const auto& [groupName, groupResult] : groupResults) {
        thirdPlacedTeams.push_back(groupResult.table[thirdPlaceIndex]);
    }
    sortStandings(thirdPlacedTeams, randomGenerator);
    return thirdPlacedTeams;
}
