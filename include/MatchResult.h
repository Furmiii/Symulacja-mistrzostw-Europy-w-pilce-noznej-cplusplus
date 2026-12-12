#pragma once

// Wynik jednego meczu. Drużyny są zapisane jako indeksy w wektorze wszystkich drużyn.
struct MatchResult {
    int homeTeamIndex = -1;
    int awayTeamIndex = -1;

    // Bramki po 90 minutach lub po dogrywce (bez rzutów karnych).
    int homeGoals = 0;
    int awayGoals = 0;

    bool wasExtraTimePlayed = false;
    bool wasPenaltyShootout = false;
    int homePenaltyGoals = 0;
    int awayPenaltyGoals = 0;

    // Zwraca -1, jeśli mecz zakończył się remisem (możliwe tylko w fazie grupowej).
    int getWinnerIndex() const {
        if (homeGoals > awayGoals) {
            return homeTeamIndex;
        }
        if (awayGoals > homeGoals) {
            return awayTeamIndex;
        }
        if (wasPenaltyShootout) {
            return homePenaltyGoals > awayPenaltyGoals ? homeTeamIndex : awayTeamIndex;
        }
        return -1;
    }

    int getLoserIndex() const {
        const int winnerIndex = getWinnerIndex();
        if (winnerIndex == -1) {
            return -1;
        }
        return winnerIndex == homeTeamIndex ? awayTeamIndex : homeTeamIndex;
    }
};
