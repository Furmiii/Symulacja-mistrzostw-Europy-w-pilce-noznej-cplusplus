#include "ReportPrinter.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

#include "TournamentFormat.h"

namespace {

const size_t TEAM_NAME_WIDTH = 14;
const size_t PROBABILITY_COLUMN_WIDTH = 13;

// Nazwy drużyn mogą zawierać polskie znaki (UTF-8), które zajmują więcej niż jeden bajt,
// dlatego przy wyrównywaniu kolumn liczymy znaki, a nie bajty.
size_t countUtf8Characters(const std::string& text) {
    size_t characterCount = 0;
    for (unsigned char byte : text) {
        const bool isContinuationByte = (byte & 0xC0) == 0x80;
        if (!isContinuationByte) {
            ++characterCount;
        }
    }
    return characterCount;
}

std::string padRight(const std::string& text, size_t width) {
    const size_t length = countUtf8Characters(text);
    if (length >= width) {
        return text;
    }
    return text + std::string(width - length, ' ');
}

std::string padLeft(const std::string& text, size_t width) {
    const size_t length = countUtf8Characters(text);
    if (length >= width) {
        return text;
    }
    return std::string(width - length, ' ') + text;
}

std::string formatNumber(double value, int decimalPlaces) {
    std::ostringstream text;
    text << std::fixed << std::setprecision(decimalPlaces) << value;
    return text.str();
}

std::string formatPercent(double probability) {
    return formatNumber(probability * 100.0, 1) + "%";
}

std::string formatScore(int goalsFor, int goalsAgainst) {
    return std::to_string(goalsFor) + ":" + std::to_string(goalsAgainst);
}

std::string formatMatch(const MatchResult& match, const std::vector<Team>& teams) {
    std::string text = "  " + padRight(teams[match.homeTeamIndex].name, TEAM_NAME_WIDTH) + " " +
                       padLeft(formatScore(match.homeGoals, match.awayGoals), 4) + "   " +
                       teams[match.awayTeamIndex].name;

    if (match.wasPenaltyShootout) {
        text += "  (po dogr., karne " + formatScore(match.homePenaltyGoals, match.awayPenaltyGoals) + ")";
    } else if (match.wasExtraTimePlayed) {
        text += "  (po dogr.)";
    }
    return text;
}

void printSectionTitle(const std::string& title, std::ostream& output) {
    output << "\n" << std::string(50, '=') << "\n " << title << "\n" << std::string(50, '=') << "\n";
}

void printGroupTable(const GroupResult& groupResult, const std::vector<Team>& teams, std::ostream& output) {
    output << "\n  Lp. " << padRight("Drużyna", TEAM_NAME_WIDTH) << "  M  Z  R  P  Bramki  Pkt\n";

    for (size_t position = 0; position < groupResult.table.size(); ++position) {
        const GroupStanding& standing = groupResult.table[position];
        output << "  " << std::setw(2) << position + 1 << ". " << padRight(teams[standing.teamIndex].name, TEAM_NAME_WIDTH)
               << std::setw(3) << standing.matchesPlayed << std::setw(3) << standing.wins << std::setw(3)
               << standing.draws << std::setw(3) << standing.losses
               << padLeft(formatScore(standing.goalsFor, standing.goalsAgainst), 8) << std::setw(5) << standing.points
               << "\n";
    }
}

void printKnockoutRound(const std::string& roundName, const std::vector<MatchResult>& matches,
                        const std::vector<Team>& teams, std::ostream& output) {
    printSectionTitle(roundName, output);
    for (const MatchResult& match : matches) {
        output << formatMatch(match, teams) << "\n";
    }
}

}  // namespace

void printTournamentDetails(const TournamentResult& result, const std::vector<Team>& teams, std::ostream& output) {
    printSectionTitle("FAZA GRUPOWA", output);

    for (const auto& [groupName, groupResult] : result.groupResults) {
        output << "\nGrupa " << groupName << "\n";
        for (const MatchResult& match : groupResult.matches) {
            output << formatMatch(match, teams) << "\n";
        }
        printGroupTable(groupResult, teams, output);
    }

    output << "\nRanking drużyn z 3. miejsc (awansują " << NUMBER_OF_BEST_THIRD_PLACED_TEAMS << " najlepsze):\n";
    for (size_t position = 0; position < result.thirdPlacedRanking.size(); ++position) {
        const GroupStanding& standing = result.thirdPlacedRanking[position];
        const Team& team = teams[standing.teamIndex];
        const bool hasAdvanced = static_cast<int>(position) < NUMBER_OF_BEST_THIRD_PLACED_TEAMS;

        output << "  " << position + 1 << ". " << padRight(team.name + " (" + team.group + ")", TEAM_NAME_WIDTH + 4)
               << std::setw(2) << standing.points << " pkt   bramki "
               << padRight(formatScore(standing.goalsFor, standing.goalsAgainst), 6)
               << (hasAdvanced ? "awans" : "odpada") << "\n";
    }

    printKnockoutRound("1/8 FINAŁU", result.roundOf16Matches, teams, output);
    printKnockoutRound("ĆWIERĆFINAŁY", result.quarterFinalMatches, teams, output);
    printKnockoutRound("PÓŁFINAŁY", result.semiFinalMatches, teams, output);
    printKnockoutRound("FINAŁ", {result.finalMatch}, teams, output);

    output << "\nMistrz Europy: " << teams[result.championIndex].name << "\n";
}

void printSimulationSummary(const TournamentStatistics& statistics, const std::vector<Team>& teams,
                            std::ostream& output) {
    std::vector<int> teamOrder(teams.size());
    for (size_t teamIndex = 0; teamIndex < teams.size(); ++teamIndex) {
        teamOrder[teamIndex] = static_cast<int>(teamIndex);
    }

    // Kolejność według szansy na tytuł, a przy równych szansach według dalszych etapów.
    std::sort(teamOrder.begin(), teamOrder.end(), [&statistics](int firstTeamIndex, int secondTeamIndex) {
        const TeamStatistics& first = statistics.getTeamStatistics(firstTeamIndex);
        const TeamStatistics& second = statistics.getTeamStatistics(secondTeamIndex);
        if (first.championCount != second.championCount) {
            return first.championCount > second.championCount;
        }
        if (first.finalCount != second.finalCount) {
            return first.finalCount > second.finalCount;
        }
        return first.advancedFromGroupCount > second.advancedFromGroupCount;
    });

    printSectionTitle("PRAWDOPODOBIEŃSTWA (" + std::to_string(statistics.getNumberOfSimulations()) + " symulacji)",
                      output);
    output << "\n" << padRight("Drużyna", TEAM_NAME_WIDTH) << " Gr.   ELO" << padLeft("Wyjście z gr.", PROBABILITY_COLUMN_WIDTH + 1)
           << padLeft("Ćwierćfinał", PROBABILITY_COLUMN_WIDTH) << padLeft("Półfinał", PROBABILITY_COLUMN_WIDTH)
           << padLeft("Finał", PROBABILITY_COLUMN_WIDTH) << padLeft("Mistrzostwo", PROBABILITY_COLUMN_WIDTH) << "\n";

    for (int teamIndex : teamOrder) {
        const Team& team = teams[teamIndex];
        const TeamStatistics& teamStatistics = statistics.getTeamStatistics(teamIndex);

        output << padRight(team.name, TEAM_NAME_WIDTH) << "  " << team.group << "  "
               << padLeft(formatNumber(team.eloRating, 0), 5)
               << padLeft(formatPercent(statistics.toProbability(teamStatistics.advancedFromGroupCount)),
                          PROBABILITY_COLUMN_WIDTH + 1)
               << padLeft(formatPercent(statistics.toProbability(teamStatistics.quarterFinalCount)),
                          PROBABILITY_COLUMN_WIDTH)
               << padLeft(formatPercent(statistics.toProbability(teamStatistics.semiFinalCount)),
                          PROBABILITY_COLUMN_WIDTH)
               << padLeft(formatPercent(statistics.toProbability(teamStatistics.finalCount)), PROBABILITY_COLUMN_WIDTH)
               << padLeft(formatPercent(statistics.toProbability(teamStatistics.championCount)),
                          PROBABILITY_COLUMN_WIDTH)
               << "\n";
    }

    printSectionTitle("SZANSA ZAJĘCIA MIEJSCA W GRUPIE", output);
    const size_t positionColumnWidth = 9;

    for (char groupName = FIRST_GROUP_NAME; groupName <= LAST_GROUP_NAME; ++groupName) {
        output << "\n" << padRight("Grupa " + std::string(1, groupName), TEAM_NAME_WIDTH);
        for (int position = 1; position <= TEAMS_PER_GROUP; ++position) {
            output << padLeft(std::to_string(position) + ".", positionColumnWidth);
        }
        output << padLeft("Awans", positionColumnWidth) << "\n";

        for (int teamIndex : teamOrder) {
            const Team& team = teams[teamIndex];
            if (team.group != groupName) {
                continue;
            }
            const TeamStatistics& teamStatistics = statistics.getTeamStatistics(teamIndex);
            output << padRight(team.name, TEAM_NAME_WIDTH);
            for (int positionCount : teamStatistics.groupPositionCounts) {
                output << padLeft(formatPercent(statistics.toProbability(positionCount)), positionColumnWidth);
            }
            output << padLeft(formatPercent(statistics.toProbability(teamStatistics.advancedFromGroupCount)),
                              positionColumnWidth)
                   << "\n";
        }
    }
}

void saveStatisticsToCsv(const TournamentStatistics& statistics, const std::vector<Team>& teams,
                         const std::string& filePath) {
    std::ofstream outputFile(filePath);
    if (!outputFile.is_open()) {
        throw std::runtime_error("nie można zapisać pliku wynikowego: " + filePath);
    }

    outputFile << "druzyna,grupa,elo";
    for (int position = 1; position <= TEAMS_PER_GROUP; ++position) {
        outputFile << ",miejsce_" << position;
    }
    outputFile << ",awans_z_grupy,cwiercfinal,polfinal,final,mistrzostwo\n";

    outputFile << std::fixed << std::setprecision(4);
    for (size_t teamIndex = 0; teamIndex < teams.size(); ++teamIndex) {
        const Team& team = teams[teamIndex];
        const TeamStatistics& teamStatistics = statistics.getTeamStatistics(static_cast<int>(teamIndex));

        outputFile << team.name << "," << team.group << "," << formatNumber(team.eloRating, 0);
        for (int positionCount : teamStatistics.groupPositionCounts) {
            outputFile << "," << statistics.toProbability(positionCount);
        }
        outputFile << "," << statistics.toProbability(teamStatistics.advancedFromGroupCount) << ","
                   << statistics.toProbability(teamStatistics.quarterFinalCount) << ","
                   << statistics.toProbability(teamStatistics.semiFinalCount) << ","
                   << statistics.toProbability(teamStatistics.finalCount) << ","
                   << statistics.toProbability(teamStatistics.championCount) << "\n";
    }
}
