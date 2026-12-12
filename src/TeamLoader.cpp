#include "TeamLoader.h"

#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>

#include "TournamentFormat.h"

namespace {

const int EXPECTED_COLUMN_COUNT = 5;

std::string trimWhitespace(const std::string& text) {
    const std::string whitespaceCharacters = " \t\r\n";
    const size_t firstCharacter = text.find_first_not_of(whitespaceCharacters);
    if (firstCharacter == std::string::npos) {
        return "";
    }
    const size_t lastCharacter = text.find_last_not_of(whitespaceCharacters);
    return text.substr(firstCharacter, lastCharacter - firstCharacter + 1);
}

// Pliki zapisane np. w Excelu mogą zaczynać się od znacznika BOM UTF-8.
void removeUtf8ByteOrderMark(std::string& line) {
    const std::string byteOrderMark = "\xEF\xBB\xBF";
    if (line.compare(0, byteOrderMark.size(), byteOrderMark) == 0) {
        line.erase(0, byteOrderMark.size());
    }
}

std::vector<std::string> splitLine(const std::string& line, char separator) {
    std::vector<std::string> columns;
    std::stringstream lineStream(line);
    std::string column;
    while (std::getline(lineStream, column, separator)) {
        columns.push_back(trimWhitespace(column));
    }
    return columns;
}

std::string lineErrorPrefix(const std::string& filePath, int lineNumber) {
    return filePath + ", wiersz " + std::to_string(lineNumber) + ": ";
}

double parseNumber(const std::string& text, const std::string& columnName, const std::string& errorPrefix) {
    try {
        size_t parsedCharacters = 0;
        const double value = std::stod(text, &parsedCharacters);
        if (parsedCharacters != text.size()) {
            throw std::invalid_argument(text);
        }
        return value;
    } catch (const std::exception&) {
        throw std::runtime_error(errorPrefix + "niepoprawna wartość w kolumnie '" + columnName + "': '" + text + "'");
    }
}

Team parseTeamLine(const std::string& line, const std::string& errorPrefix) {
    const std::vector<std::string> columns = splitLine(line, ',');
    if (static_cast<int>(columns.size()) != EXPECTED_COLUMN_COUNT) {
        throw std::runtime_error(errorPrefix + "oczekiwano " + std::to_string(EXPECTED_COLUMN_COUNT) +
                                 " kolumn, znaleziono " + std::to_string(columns.size()));
    }

    Team team;

    const std::string& groupText = columns[0];
    if (groupText.size() != 1 || groupText[0] < FIRST_GROUP_NAME || groupText[0] > LAST_GROUP_NAME) {
        throw std::runtime_error(errorPrefix + "grupa musi być jedną literą od " + std::string(1, FIRST_GROUP_NAME) +
                                 " do " + std::string(1, LAST_GROUP_NAME) + ", a jest '" + groupText + "'");
    }
    team.group = groupText[0];

    team.name = columns[1];
    if (team.name.empty()) {
        throw std::runtime_error(errorPrefix + "pusta nazwa drużyny");
    }

    team.eloRating = parseNumber(columns[2], "elo", errorPrefix);
    if (team.eloRating <= 0.0) {
        throw std::runtime_error(errorPrefix + "ranking ELO musi być dodatni");
    }

    team.formVolatility = parseNumber(columns[3], "zmiennosc_formy", errorPrefix);
    if (team.formVolatility < 0.0) {
        throw std::runtime_error(errorPrefix + "zmienność formy nie może być ujemna");
    }

    const std::string& hostText = columns[4];
    if (hostText != "0" && hostText != "1") {
        throw std::runtime_error(errorPrefix + "kolumna 'gospodarz' musi mieć wartość 0 lub 1");
    }
    team.isHost = (hostText == "1");

    return team;
}

}  // namespace

std::vector<Team> loadTeamsFromFile(const std::string& filePath) {
    std::ifstream inputFile(filePath);
    if (!inputFile.is_open()) {
        throw std::runtime_error("nie można otworzyć pliku z drużynami: " + filePath);
    }

    std::vector<Team> teams;
    std::string line;
    int lineNumber = 0;
    bool isHeaderSkipped = false;

    while (std::getline(inputFile, line)) {
        ++lineNumber;
        if (lineNumber == 1) {
            removeUtf8ByteOrderMark(line);
        }

        const std::string trimmedLine = trimWhitespace(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') {
            continue;
        }
        if (!isHeaderSkipped) {
            isHeaderSkipped = true;
            continue;
        }

        teams.push_back(parseTeamLine(trimmedLine, lineErrorPrefix(filePath, lineNumber)));
    }

    validateTeamsForTournament(teams);
    return teams;
}

void validateTeamsForTournament(const std::vector<Team>& teams) {
    if (static_cast<int>(teams.size()) != NUMBER_OF_TEAMS) {
        throw std::runtime_error("turniej wymaga " + std::to_string(NUMBER_OF_TEAMS) + " drużyn, wczytano " +
                                 std::to_string(teams.size()));
    }

    std::map<char, int> teamCountByGroup;
    std::set<std::string> teamNames;
    for (const Team& team : teams) {
        ++teamCountByGroup[team.group];
        if (!teamNames.insert(team.name).second) {
            throw std::runtime_error("drużyna '" + team.name + "' występuje w pliku więcej niż raz");
        }
    }

    for (char groupName = FIRST_GROUP_NAME; groupName <= LAST_GROUP_NAME; ++groupName) {
        const int teamCount = teamCountByGroup[groupName];
        if (teamCount != TEAMS_PER_GROUP) {
            throw std::runtime_error("grupa " + std::string(1, groupName) + " ma " + std::to_string(teamCount) +
                                     " drużyn, a powinna mieć " + std::to_string(TEAMS_PER_GROUP));
        }
    }
}
