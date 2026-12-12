#pragma once

#include <ostream>
#include <string>
#include <vector>

#include "Team.h"
#include "Tournament.h"
#include "TournamentStatistics.h"

// Wypisuje szczegółowy przebieg jednego turnieju: mecze, tabele grup i fazę pucharową.
void printTournamentDetails(const TournamentResult& result, const std::vector<Team>& teams, std::ostream& output);

// Wypisuje prawdopodobieństwa obliczone z wielu symulacji.
void printSimulationSummary(const TournamentStatistics& statistics, const std::vector<Team>& teams,
                            std::ostream& output);

// Zapisuje prawdopodobieństwa do pliku CSV (wartości od 0 do 1).
void saveStatisticsToCsv(const TournamentStatistics& statistics, const std::vector<Team>& teams,
                         const std::string& filePath);
