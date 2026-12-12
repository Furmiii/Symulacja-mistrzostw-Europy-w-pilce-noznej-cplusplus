#pragma once

// Format mistrzostw Europy obowiązujący od Euro 2016:
// 24 drużyny w 6 grupach po 4, awans uzyskują dwie najlepsze drużyny z każdej grupy
// oraz 4 najlepsze drużyny z trzecich miejsc, potem 1/8 finału, ćwierćfinały, półfinały i finał.
constexpr int NUMBER_OF_GROUPS = 6;
constexpr int TEAMS_PER_GROUP = 4;
constexpr int NUMBER_OF_TEAMS = NUMBER_OF_GROUPS * TEAMS_PER_GROUP;
constexpr int NUMBER_OF_BEST_THIRD_PLACED_TEAMS = 4;
constexpr char FIRST_GROUP_NAME = 'A';
constexpr char LAST_GROUP_NAME = static_cast<char>(FIRST_GROUP_NAME + NUMBER_OF_GROUPS - 1);

// Punktacja w fazie grupowej.
constexpr int POINTS_FOR_WIN = 3;
constexpr int POINTS_FOR_DRAW = 1;

// Mecz dzielimy na przedziały po 15 minut: 6 w regulaminowym czasie gry i 2 w dogrywce.
constexpr int INTERVAL_LENGTH_MINUTES = 15;
constexpr int REGULAR_TIME_INTERVALS = 90 / INTERVAL_LENGTH_MINUTES;
constexpr int EXTRA_TIME_INTERVALS = 30 / INTERVAL_LENGTH_MINUTES;

constexpr int REGULAR_PENALTY_ROUNDS = 5;
