#ifndef CHESS_CORE_H
#define CHESS_CORE_H

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#define RANK 8
#define COL 8
#define WHITE true
#define BLACK false
#define EMPTY '.'
#define NONE '-'		// None capture move
#define CAPT '@'		// Regular capture move
#define PASS '%'		// En passent capture move
#define KCAST '>'		// Kingside castling
#define QCAST '<'		// Queenside castling

// Flags for terminal user inputs
#define PAIR 2
#define SOLO 1
#define SEL 0
#define QUIT -9


typedef struct {
	char board[64];									// A single row matrix
	bool turn;										// True -> white, false -> black
	bool b_castling_kside, b_castling_qside;		// Black castling rights
	bool w_castling_kside, w_castling_qside;		// White castling rights
	char w_king_pos[3], b_king_pos[3], winner;
}GameState;

GameState init_game();
GameState str_to_board(const char *fen);
void print_board(const GameState *game);
char idx_board(const GameState *game, const char *pos);
void set_board(GameState *game, const char *pos, char val);
bool is_inbound(const char *pos);
bool is_enemy(const GameState *game, const char *pos);
bool is_ally(const GameState *game, const char *pos);
bool is_empty(const GameState *game, const char *pos);
bool is_safe(const GameState *game, const char *pos);
void update_board(GameState *game, const char *from, const char* to);			// move = "from:to"
void tui_print(const GameState *game, const char moves[][4], size_t size);
bool valid_format(char *input);
int32_t get_input(char *frm, char *to);
int32_t get_move_idx(char *move, char list[][4], int32_t s);
int32_t get_all_pieces(const GameState *g, int32_t *piece_buf, bool color);
#endif // CHESS_CORE_H
