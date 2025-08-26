#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include <string>
#include "database.h"

// Game logic and result handling functions
void result(int number, int guess, int num_attempt, int hints, DatabaseManager& db);

#endif // GAME_LOGIC_H
