#include <stdio.h>
#include "../include/chess_core.h"
#include "../include/move.h"

int main(void)
{
	puts("Hello From Chess!!\n");

	GameState game = str_to_board("8/8/8/pP6/8/8/7R/R3K3 w -");
	//GameState game = init_game();

	char *from = "b5";
	char to_buf[4]  = {'f', '2', NONE};
	char buf[27][4];
	update_board(&game, "e1",  to_buf);
	game.turn = !game.turn;
	printf("king pos: %s\n", game.w_king_pos);


	size_t s = gen_moves(&game, from, buf);
	printf("count: %ld\n", s);
	for (size_t i = 0; i < s; i++)
		printf("%s ", buf[i]);
	puts("\n");

	s = filter_moves(&game, from, buf, s);

	printf("count: %ld\n", s);
	for (size_t i = 0; i < s; i++)
		printf("%s ", buf[i]);
	puts("\n");

	print_board(&game);


	return 0;
}
