#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include "CommandLineOptions.h"
#include "ReportPrinter.h"
#include "SimulationSettings.h"
#include "Team.h"
#include "TeamLoader.h"
#include "Tournament.h"
#include "TournamentStatistics.h"

namespace {

void enableUtf8Console() {
#ifdef _WIN32
    // Konsola Windows domyślnie nie używa UTF-8, a nazwy drużyn zawierają polskie znaki.
    SetConsoleOutputCP(CP_UTF8);
#endif
}

void runSingleTournament(const Tournament& tournament, const std::vector<Team>& teams, std::mt19937& randomGenerator) {
    const TournamentResult result = tournament.simulate(randomGenerator);
    printTournamentDetails(result, teams, std::cout);
}

void runManyTournaments(const Tournament& tournament, const std::vector<Team>& teams, std::mt19937& randomGenerator,
                        const CommandLineOptions& options) {
    TournamentStatistics statistics(static_cast<int>(teams.size()));

    const auto startTime = std::chrono::steady_clock::now();
    for (int simulationNumber = 0; simulationNumber < options.numberOfSimulations; ++simulationNumber) {
        statistics.addTournament(tournament.simulate(randomGenerator));
    }
    const auto endTime = std::chrono::steady_clock::now();
    const double elapsedSeconds = std::chrono::duration<double>(endTime - startTime).count();

    printSimulationSummary(statistics, teams, std::cout);
    std::cout << "\nCzas obliczeń: " << std::fixed << std::setprecision(2) << elapsedSeconds << " s\n";

    if (!options.outputCsvPath.empty()) {
        saveStatisticsToCsv(statistics, teams, options.outputCsvPath);
        std::cout << "Wyniki zapisano do pliku: " << options.outputCsvPath << "\n";
    }
}

}  // namespace

int main(int argumentCount, char* arguments[]) {
    enableUtf8Console();

    try {
        const CommandLineOptions options = parseCommandLine(argumentCount, arguments);
        if (options.isHelpRequested) {
            printUsage(arguments[0], std::cout);
            return 0;
        }

        const std::vector<Team> teams = loadTeamsFromFile(options.teamsFilePath);

        SimulationSettings settings;
        settings.hostEloBonus = options.hostEloBonus;

        const unsigned int randomSeed = options.isSeedProvided ? options.randomSeed : std::random_device{}();
        std::mt19937 randomGenerator(randomSeed);

        std::cout << "Plik z drużynami: " << options.teamsFilePath << "\n"
                  << "Ziarno losowania: " << randomSeed << " (aby powtórzyć wynik, użyj --seed " << randomSeed
                  << ")\n";

        const Tournament tournament(teams, settings);
        if (options.isSingleTournamentMode) {
            runSingleTournament(tournament, teams, randomGenerator);
        } else {
            runManyTournaments(tournament, teams, randomGenerator, options);
        }
    } catch (const std::exception& error) {
        std::cerr << "Błąd: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
