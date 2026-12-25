#include <stdio.h>
#include <string.h>
#include "../include/gamestate.h"


int main()
{
	GameState game;
	fen_to_board(&game, "rnbqkbnr/pppppppp/7k/8/K7/8/PPPPPPPP/RNBQ1BNR w -");
	print_board(&game);
	printf("White king idx: %d\nBlack king idx: %d\n", game.w_king_pos, game.b_king_pos);
	return 0;
}
