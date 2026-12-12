#pragma once

#include <map>
#include <vector>

#include "GroupStage.h"
#include "MatchResult.h"
#include "MatchSimulator.h"

// Tworzy drabinkę 1/8 finału według schematu Euro 2016/2020/2024.
// Zwraca 16 indeksów drużyn: mecze to pary (0, 1), (2, 3), ... Kolejność par jest taka,
// że zwycięzcy kolejnych par spotykają się w następnej rundzie.
std::vector<int> buildRoundOf16Bracket(const std::map<char, GroupResult>& groupResults,
                                       const std::vector<GroupStanding>& qualifiedThirdPlacedTeams,
                                       const std::vector<Team>& teams);

// Rozgrywa jedną rundę fazy pucharowej. Mecze zapisuje do playedMatches,
// a zwraca zwycięzców w kolejności drabinki.
std::vector<int> playKnockoutRound(const std::vector<int>& bracketTeamIndexes, MatchSimulator& matchSimulator,
                                   std::vector<MatchResult>& playedMatches);
