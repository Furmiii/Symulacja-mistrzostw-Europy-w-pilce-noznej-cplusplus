#pragma once

#include <string>

// Parametry jednej drużyny wczytane z pliku wejściowego.
struct Team {
    std::string name;
    char group = 'A';
    double eloRating = 1500.0;

    // Odchylenie standardowe (w punktach ELO) losowej formy drużyny w pojedynczym meczu.
    // 0 oznacza drużynę grającą zawsze na poziomie swojego rankingu.
    double formVolatility = 0.0;

    // Gospodarz turnieju gra wszystkie mecze u siebie i dostaje premię do ELO.
    bool isHost = false;
};
