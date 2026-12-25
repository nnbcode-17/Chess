#include <stdio.h>
#include <memory.h>
#include "../include/gamestate.h"

void fen_to_board(GameState *game, char *fen)
{
	memset(game, 0, sizeof(GameState));
	memset(game->board, EMPTY, BOARD_SIZE);

	u8 ch, i = 0;
	while ((ch = *fen) != ' ') {
		if (ch > '0' && ch < '9') {
			i += ch - '0';
		}
		else if (ch != '/') {
			if (piece_type(ch) == KING) {
				if (piece_color(ch) == WHITE)
					game->w_king_pos = i;
				else
					game->b_king_pos = i;
			}
			game->board[i++] = ch;
		}
		fen++;
	}

	assert(i == BOARD_SIZE);
	fen++;
	assert(*fen == 'w' || *fen == 'b');
	game->turn = *fen == 'w'? WHITE : BLACK;
	fen++;

	while(*fen) {
		switch (*fen++) {
			case WKING:
				assert(game->w_king_pos == 60 && game->board[63] == WROOK);
				game->w_castle_kside = true; break;
			case WQUEEN:
				assert(game->w_king_pos == 60 && game->board[56] == WROOK);
				game->w_castle_qside = true; break;
			case BKING:
				assert(game->b_king_pos == 4 && game->board[7] == BROOK);
				game->b_castle_kside = true; break;
			case BQUEEN:
				assert(game->b_king_pos == 4 && game->board[0] == BROOK);
				game->b_castle_qside = true; break;
		}
	}
}

void board_to_fen(const GameState *game, char *fen)
{
	u8 skip_count = 0, add_count = 0;

	for (size_t i = 0; i < BOARD_SIZE; i++) {
		if (i % RANK == 0 && i) {
			*fen++ = '/';
		}

		if (game->board[i] == EMPTY) {
			skip_count++;
			if (skip_count % RANK == 0 && skip_count) {
				*fen++ = '8';
				skip_count = 0;
			}
		}
		else {
			if (skip_count) {
				*fen++ = '0' + skip_count;
				skip_count = 0;
			}
			*fen++ = game->board[i];
		}


	}

	*fen++ = ' ';
	*fen++ = game->turn? 'w' : 'b';
	*fen++ = ' ';
	*fen = '-';
	if (game->w_castle_kside) *fen++ = WKING;
	if (game->w_castle_qside) *fen++ = WQUEEN;
	if (game->b_castle_kside) *fen++ = BKING;
	if (game->b_castle_qside) *fen++ = BQUEEN;
}

void print_board(const GameState *game)
{
	char fen[256] = {};

	for (size_t i = 0; i < BOARD_SIZE + 8; i++) {
		char rank = '8' - i / RANK;
		char col = 'a' + i % COL;

		if (i % COL == 0 ) printf("\n%c\t", rank > '0'? rank : '\n');
		if (i < BOARD_SIZE) printf("%c ", game->board[i]);
		if (i >= BOARD_SIZE) printf("%c ", col);
	}
	board_to_fen(game, fen);

	printf("\n\nfen: %s\n", fen);
}
