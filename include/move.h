#ifndef MOVE_GEN_H
#define MOVE_GEN_H

#include <stdint.h>
#include "chess_core.h"

size_t gen_pawn(const GameState *game, const char *pos, char list[][4]);
size_t gen_knight(const GameState *game, const char *pos, char list[][4]);
size_t gen_rook(const GameState *game, const char *pos, char list[][4]);
size_t gen_bishop(const GameState *game, const char *pos, char list[][4]);
size_t gen_queen(const GameState *game, const char *pos, char list[][4]);
size_t gen_king(const GameState *game, const char *pos, char list[][4]);
size_t filter_moves(const GameState *game, const char *pos, char list[][4], int32_t size);
size_t gen_moves(const GameState *game, const char *pos, char list[][4]);
bool is_ongoing(GameState *game);
void rand_move(const GameState *g, char *move);
#endif //MOVE_GEN_H
