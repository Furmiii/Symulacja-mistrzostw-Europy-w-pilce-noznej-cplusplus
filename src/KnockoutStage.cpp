#include "KnockoutStage.h"

#include <algorithm>
#include <stdexcept>
#include <string>

#include "TournamentFormat.h"

namespace {

// Miejsce w drabince 1/8 finału: zwycięzca grupy, wicemistrz grupy albo drużyna z 3. miejsca.
struct BracketSlot {
    int groupPosition;            // 1 = zwycięzca grupy, 2 = drugie miejsce, 3 = trzecie miejsce
    char groupName;               // dla pozycji 1 i 2
    std::string allowedGroups;    // dla pozycji 3: z których grup może pochodzić rywal
};

// Drabinka Euro 2024 (numery meczów UEFA w komentarzach). Zwycięzcy par (0,1) i (2,3)
// grają w pierwszym ćwierćfinale, (4,5) i (6,7) w drugim itd.
const std::vector<BracketSlot> ROUND_OF_16_SLOTS = {
    {1, 'B', ""}, {3, ' ', "ADEF"},  // mecz 39
    {1, 'A', ""}, {2, 'C', ""},      // mecz 37
    {1, 'F', ""}, {3, ' ', "ABC"},   // mecz 41
    {2, 'D', ""}, {2, 'E', ""},      // mecz 42
    {1, 'E', ""}, {3, ' ', "ABCD"},  // mecz 43
    {1, 'D', ""}, {2, 'F', ""},      // mecz 44
    {1, 'C', ""}, {3, ' ', "DEF"},   // mecz 40
    {2, 'A', ""}, {2, 'B', ""},      // mecz 38
};

bool isAllowedGroup(const std::string& allowedGroups, char groupName) {
    return allowedGroups.find(groupName) != std::string::npos;
}

// Szuka przydziału drużyn z 3. miejsc do wolnych miejsc w drabince, tak aby każda trafiła
// do pary dozwolonej przez regulamin. Sprawdzamy kolejne permutacje, aż znajdziemy poprawną.
std::vector<int> assignThirdPlacedTeams(const std::vector<GroupStanding>& qualifiedThirdPlacedTeams,
                                        const std::vector<Team>& teams) {
    std::vector<std::string> allowedGroupsPerSlot;
    for (const BracketSlot& slot : ROUND_OF_16_SLOTS) {
        if (slot.groupPosition == 3) {
            allowedGroupsPerSlot.push_back(slot.allowedGroups);
        }
    }

    std::vector<int> thirdPlacedTeamIndexes;
    for (const GroupStanding& standing : qualifiedThirdPlacedTeams) {
        thirdPlacedTeamIndexes.push_back(standing.teamIndex);
    }

    // Permutacje sprawdzamy w kolejności liter grup, żeby wynik zależał tylko od tego,
    // z których grup awansowały drużyny. next_permutation wymaga posortowanego początku.
    auto isEarlierGroup = [&teams](int firstTeamIndex, int secondTeamIndex) {
        return teams[firstTeamIndex].group < teams[secondTeamIndex].group;
    };
    std::sort(thirdPlacedTeamIndexes.begin(), thirdPlacedTeamIndexes.end(), isEarlierGroup);

    do {
        bool isValidAssignment = true;
        for (size_t slotNumber = 0; slotNumber < allowedGroupsPerSlot.size(); ++slotNumber) {
            const char teamGroup = teams[thirdPlacedTeamIndexes[slotNumber]].group;
            if (!isAllowedGroup(allowedGroupsPerSlot[slotNumber], teamGroup)) {
                isValidAssignment = false;
                break;
            }
        }
        if (isValidAssignment) {
            return thirdPlacedTeamIndexes;
        }
    } while (std::next_permutation(thirdPlacedTeamIndexes.begin(), thirdPlacedTeamIndexes.end(), isEarlierGroup));

    throw std::logic_error("nie udało się przydzielić drużyn z 3. miejsc do drabinki");
}

}  // namespace

std::vector<int> buildRoundOf16Bracket(const std::map<char, GroupResult>& groupResults,
                                       const std::vector<GroupStanding>& qualifiedThirdPlacedTeams,
                                       const std::vector<Team>& teams) {
    const std::vector<int> assignedThirdPlacedTeams = assignThirdPlacedTeams(qualifiedThirdPlacedTeams, teams);
    size_t nextThirdPlacedTeam = 0;

    std::vector<int> bracketTeamIndexes;
    for (const BracketSlot& slot : ROUND_OF_16_SLOTS) {
        if (slot.groupPosition == 3) {
            bracketTeamIndexes.push_back(assignedThirdPlacedTeams[nextThirdPlacedTeam]);
            ++nextThirdPlacedTeam;
        } else {
            const GroupResult& groupResult = groupResults.at(slot.groupName);
            bracketTeamIndexes.push_back(groupResult.table[slot.groupPosition - 1].teamIndex);
        }
    }
    return bracketTeamIndexes;
}

std::vector<int> playKnockoutRound(const std::vector<int>& bracketTeamIndexes, MatchSimulator& matchSimulator,
                                   std::vector<MatchResult>& playedMatches) {
    std::vector<int> winners;
    for (size_t pairStart = 0; pairStart + 1 < bracketTeamIndexes.size(); pairStart += 2) {
        const MatchResult match =
            matchSimulator.playKnockoutMatch(bracketTeamIndexes[pairStart], bracketTeamIndexes[pairStart + 1]);
        playedMatches.push_back(match);
        winners.push_back(match.getWinnerIndex());
    }
    return winners;
}
