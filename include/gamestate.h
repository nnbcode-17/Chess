#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <stdbool.h>
#include "types.h"

typedef struct 
{
	u8 board[BOARD_SIZE];
	u8 turn, w_king_pos, b_king_pos;
	bool w_castle_kside, w_castle_qside;
	bool b_castle_kside, b_castle_qside;
} GameState;

void fen_to_board(GameState *game, char *fen);
void board_to_fen(const GameState *game, char *str);
void print_board(const GameState *game);
void set_sqr(GameState *game, u8 sqr, u8 value);
u8 get_sqr(const GameState *game, u8 sqr);
u8 sqr(char *coord);
bool on_board(int sqr);


#endif // GAMESTATE_H
