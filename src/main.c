#include <stdio.h>
#include "../include/chess_core.h"

int main(void)
{
	puts("Hello From Chess!!\n");

	GameState game = init_game();
	print_board(&game);

	return 0;
}
