#pragma once

#include <ostream>
#include <string>

// Ustawienia programu podawane w wierszu poleceń.
struct CommandLineOptions {
    std::string teamsFilePath = "data/euro2024.csv";
    int numberOfSimulations = 10000;
    bool isSeedProvided = false;
    unsigned int randomSeed = 0;
    bool isSingleTournamentMode = false;
    std::string outputCsvPath;  // pusty napis = nie zapisujemy wyników do pliku
    double hostEloBonus = 100.0;
    bool isHelpRequested = false;
};

// Rzuca std::invalid_argument przy nieznanej opcji lub niepoprawnej wartości.
CommandLineOptions parseCommandLine(int argumentCount, char* arguments[]);

void printUsage(const std::string& programName, std::ostream& output);
