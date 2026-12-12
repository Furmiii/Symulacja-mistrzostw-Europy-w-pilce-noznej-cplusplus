#pragma once

#include <map>
#include <random>
#include <vector>

#include "MatchResult.h"
#include "MatchSimulator.h"

// Jeden wiersz tabeli grupy.
struct GroupStanding {
    int teamIndex = -1;
    int matchesPlayed = 0;
    int wins = 0;
    int draws = 0;
    int losses = 0;
    int goalsFor = 0;
    int goalsAgainst = 0;
    int points = 0;

    int getGoalDifference() const { return goalsFor - goalsAgainst; }
};

// Wszystkie mecze i końcowa tabela jednej grupy.
struct GroupResult {
    char groupName = 'A';
    std::vector<MatchResult> matches;
    std::vector<GroupStanding> table;  // posortowana: table[0] to zwycięzca grupy
};

// Rozgrywa mecze "każdy z każdym" w grupie i zwraca posortowaną tabelę.
GroupResult playGroup(char groupName, const std::vector<int>& teamIndexes, MatchSimulator& matchSimulator,
                      std::mt19937& randomGenerator);

// Zwraca drużyny z trzecich miejsc we wszystkich grupach, posortowane od najlepszej.
std::vector<GroupStanding> rankThirdPlacedTeams(const std::map<char, GroupResult>& groupResults,
                                                std::mt19937& randomGenerator);

// Sortuje tabelę według kryteriów: punkty, różnica bramek, bramki zdobyte, zwycięstwa, losowanie.
void sortStandings(std::vector<GroupStanding>& standings, std::mt19937& randomGenerator);
