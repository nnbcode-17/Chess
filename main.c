#include <stdio.h>

typedef struct {
	char board[64];			// A single row matrix
	const int rank, col;	// Boards dimensions
}GameState;

GameState init_game();
void print_board(const GameState *game);

int main(void)
{
	puts("Hello From Chess!!\n");

	GameState game = init_game();
	print_board(&game);

	return 0;
}

GameState init_game()
{
	char initial_state[64] = {
		'r','n','b','q','k','b','n','r',
		'p','p','p','p','p','p','p','p',
		'.','.','.','.','.','.','.','.',
		'.','.','.','.','.','.','.','.',
		'.','.','.','.','.','.','.','.',
		'.','.','.','.','.','.','.','.',
		'P','P','P','P','P','P','P','P',
		'R','N','B','Q','K','B','N','R',
	};

	GameState game = {.rank = 8, .col = 8};
	for (int i = 0; i < 64; i++) {
		game.board[i] = initial_state[i];
	}

	return game;
}

void print_board(const GameState *game)
{
	for (int i = 0; i < game->rank; i++){
		for (int k = 0; k < game->col; k++) {
			int idx = i*game->rank + k;
			printf("%c ", game->board[idx]);
		}
		puts("");
	}
}

