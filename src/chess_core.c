#include "../include/chess_core.h"

GameState init_game()
{
	const char *initial_fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq";
	return str_to_board(initial_fen);
}

GameState str_to_board(const char *fen)
{
	GameState game = {.rank = 8, .col = 8};

	for (size_t i = 0; *fen && *fen != ' '; fen++){
		int16_t skip_count = *fen - '0';
		if (skip_count > 0 && skip_count<= 8) {
			for (size_t k = 0; k < skip_count; k++, i++){
				game.board[i] = '.';
			}
			continue;
		}
		else if (*fen == '/'){
			continue;
		}
		game.board[i] = *fen;
		i++;
	}

	fen++;
	assert(*fen == 'w' || *fen == 'b');
	game.turn = *fen == 'w';
	fen++;

	while(*fen && *fen != '-'){
		switch (*fen){
			case 'K':
				game.w_castling_kside = true;
				assert('K' == idx_board(&game, "e1") && 'R' == idx_board(&game, "h1"));
				break;
			case 'Q':
				game.w_castling_qside = true;
				assert('K' == idx_board(&game, "e1") && 'R' == idx_board(&game, "a1"));
				break;
			case 'k':
				game.b_castling_kside = true;
				assert('k' == idx_board(&game, "e8") && 'r' == idx_board(&game, "h8"));
				break;
			case 'q':
				game.b_castling_qside = true;
				assert('k' == idx_board(&game, "e8") && 'r' == idx_board(&game, "a8"));
				break;
		}
		fen++;
	}


	return game;
}

void print_board(const GameState *game)
{
	for (int i = 0; i < game->rank*game->col; i++){
		if (i != 0 && i % game->col == 0) puts("");
		printf("%c ", game->board[i]);
	}
	puts("");
}

char idx_board(const GameState *game, const char *pos)
{
	int rank = '8' - pos[1];
	int col = pos[0] - 'a';
	int idx = game->rank*rank + col;

	assert(rank>=0 && rank < game->rank);
	assert(col >=0 && col < game->col);

	return game->board[idx];
}

void set_board(GameState *game, const char *pos, char val)
{
	int rank = '8' - pos[1];
	int col = pos[0] - 'a';
	int idx = game->rank*rank + col;

	assert(rank>=0 && rank < game->rank);
	assert(col >=0 && col < game->col);
	game->board[idx] = val;
}
