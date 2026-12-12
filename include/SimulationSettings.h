#pragma once

// Parametry modelu symulacji wspólne dla wszystkich meczów.
struct SimulationSettings {
    // Szansa na gola w jednym 15-minutowym przedziale dla dwóch drużyn o równej sile.
    // 0.20 daje średnio 6 * 0.20 = 1.2 gola na drużynę, czyli ok. 2.4 gola na mecz.
    double baseGoalChancePerInterval = 0.20;

    // Premia do ELO dla gospodarza turnieju (eloratings.net przyjmuje 100 punktów za grę u siebie).
    double hostEloBonus = 100.0;

    // Prawdopodobieństwo wykorzystania pojedynczego rzutu karnego.
    double penaltySuccessChance = 0.75;
};
