#pragma once

#include <string>
#include <vector>

#include "Team.h"

// Wczytuje drużyny z pliku CSV w formacie:
//   grupa,nazwa,elo,zmiennosc_formy,gospodarz
// Pierwszy niepusty wiersz to nagłówek i jest pomijany. Wiersze zaczynające się od '#' są komentarzami.
// Rzuca std::runtime_error, jeśli pliku nie da się otworzyć lub dane są niepoprawne.
std::vector<Team> loadTeamsFromFile(const std::string& filePath);

// Sprawdza, czy drużyny pasują do formatu turnieju (24 drużyny, grupy A-F po 4 drużyny,
// unikalne nazwy). Rzuca std::runtime_error z opisem problemu.
void validateTeamsForTournament(const std::vector<Team>& teams);
