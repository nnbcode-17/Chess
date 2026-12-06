#ifndef CHESS_CORE_H
#define CHESS_CORE_H

#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include <stdbool.h>


typedef struct {
	char board[64];									// A single row matrix
	const int32_t rank, col;						// Boards dimensions
	bool turn;										// True -> white, false -> black
	bool b_castling_kside, b_castling_qside;		// Black castling rights
	bool w_castling_kside, w_castling_qside;		// White castling rights
}GameState;

GameState init_game();
GameState str_to_board(const char *fen);
void print_board(const GameState *game);
char idx_board(const GameState *game, const char *pos);
void set_board(GameState *game, const char *pos, char val);

#endif // CHESS_CORE_H
