#include "CommandLineOptions.h"

#include <stdexcept>

namespace {

// Zwraca wartość opcji (kolejny argument) i przesuwa indeks. Rzuca wyjątek, jeśli wartości brakuje.
std::string readOptionValue(int argumentCount, char* arguments[], int& argumentIndex) {
    const std::string optionName = arguments[argumentIndex];
    if (argumentIndex + 1 >= argumentCount) {
        throw std::invalid_argument("brak wartości dla opcji " + optionName);
    }
    ++argumentIndex;
    return arguments[argumentIndex];
}

long long parseInteger(const std::string& text, const std::string& optionName) {
    try {
        size_t parsedCharacters = 0;
        const long long value = std::stoll(text, &parsedCharacters);
        if (parsedCharacters == text.size()) {
            return value;
        }
    } catch (const std::exception&) {
    }
    throw std::invalid_argument("opcja " + optionName + " wymaga liczby całkowitej, podano '" + text + "'");
}

double parseDecimal(const std::string& text, const std::string& optionName) {
    try {
        size_t parsedCharacters = 0;
        const double value = std::stod(text, &parsedCharacters);
        if (parsedCharacters == text.size()) {
            return value;
        }
    } catch (const std::exception&) {
    }
    throw std::invalid_argument("opcja " + optionName + " wymaga liczby, podano '" + text + "'");
}

}  // namespace

CommandLineOptions parseCommandLine(int argumentCount, char* arguments[]) {
    CommandLineOptions options;

    for (int argumentIndex = 1; argumentIndex < argumentCount; ++argumentIndex) {
        const std::string argument = arguments[argumentIndex];

        if (argument == "-h" || argument == "--help") {
            options.isHelpRequested = true;
        } else if (argument == "-t" || argument == "--teams") {
            options.teamsFilePath = readOptionValue(argumentCount, arguments, argumentIndex);
        } else if (argument == "-n" || argument == "--simulations") {
            const long long numberOfSimulations =
                parseInteger(readOptionValue(argumentCount, arguments, argumentIndex), argument);
            if (numberOfSimulations < 1 || numberOfSimulations > 10000000) {
                throw std::invalid_argument("liczba symulacji musi być z zakresu 1 - 10000000");
            }
            options.numberOfSimulations = static_cast<int>(numberOfSimulations);
        } else if (argument == "-s" || argument == "--seed") {
            const long long seed = parseInteger(readOptionValue(argumentCount, arguments, argumentIndex), argument);
            if (seed < 0 || seed > 4294967295LL) {
                throw std::invalid_argument("ziarno musi być z zakresu 0 - 4294967295");
            }
            options.randomSeed = static_cast<unsigned int>(seed);
            options.isSeedProvided = true;
        } else if (argument == "--single") {
            options.isSingleTournamentMode = true;
        } else if (argument == "-o" || argument == "--output") {
            options.outputCsvPath = readOptionValue(argumentCount, arguments, argumentIndex);
        } else if (argument == "--host-bonus") {
            options.hostEloBonus = parseDecimal(readOptionValue(argumentCount, arguments, argumentIndex), argument);
        } else {
            throw std::invalid_argument("nieznana opcja '" + argument + "' (użyj --help, aby zobaczyć listę opcji)");
        }
    }
    return options;
}

void printUsage(const std::string& programName, std::ostream& output) {
    output << "Symulacja mistrzostw Europy w piłce nożnej\n\n"
           << "Użycie: " << programName << " [opcje]\n\n"
           << "Opcje:\n"
           << "  -t, --teams <plik>        plik CSV z drużynami (domyślnie data/euro2024.csv)\n"
           << "  -n, --simulations <n>     liczba symulowanych turniejów (domyślnie 10000)\n"
           << "  -s, --seed <liczba>       ziarno generatora losowego, pozwala powtórzyć wyniki\n"
           << "      --single              symuluje jeden turniej i wypisuje wszystkie mecze\n"
           << "  -o, --output <plik>       zapisuje prawdopodobieństwa do pliku CSV\n"
           << "      --host-bonus <elo>    premia ELO dla gospodarza turnieju (domyślnie 100)\n"
           << "  -h, --help                wyświetla tę pomoc\n\n"
           << "Przykłady:\n"
           << "  " << programName << " -n 100000 -s 2024\n"
           << "  " << programName << " --single --seed 7\n"
           << "  " << programName << " -t data/rowne_druzyny.csv -o wyniki.csv\n";
}
