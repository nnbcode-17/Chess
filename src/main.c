#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/move.h"

enum {
	PAWN = 100,
	KNIGHT = 300,
	BISHOP = 350,
	ROOK = 500,
	QUEEN = 1000,
	KING = 10000
};

int32_t static_eval(const GameState *game)
{
	int32_t w_pieces[16], b_pieces[16], result = 0;
	int32_t w_size = get_all_pieces(game, w_pieces, WHITE);
	int32_t b_size = get_all_pieces(game, b_pieces, BLACK);

	return result;
}

int main(void)
{
	srand(time(NULL));
	GameState g = init_game();
	size_t len = 0;
	char buf[27][4], frm[3], to[3];
	tui_print(&g, buf, len);

	while(is_ongoing(&g)) {

		if (g.turn) {
			int32_t input_flag = get_input(frm, to);
			if (input_flag == QUIT) break;

			if (input_flag == PAIR) {
				len = gen_moves(&g, frm, buf);
				int32_t idx = get_move_idx(to, buf, len);

				if (idx != -1) {
					update_board(&g, frm, buf[idx]);
					frm[0] = 0, len = 0;
				}
			}
			else if (input_flag == SOLO && is_ally(&g, to)) {
				strcpy(frm, to);
				len = gen_moves(&g, frm, buf);
			}
			else if (input_flag == SOLO) {
				int32_t idx = get_move_idx(to, buf, len);

				if (idx != -1) {
					update_board(&g, frm, buf[idx]);
					frm[0] = 0, len = 0;
				}
			}
			else if (input_flag == SEL) {
				len = gen_moves(&g, frm, buf);
			}
			tui_print(&g, buf, len);
		}
		else {
			char mov[6];
			rand_move(&g, mov);
			update_board(&g, mov, mov+2);
			printf("\033[12A");
			tui_print(&g, buf, len);
		} // Random Move
	}

	printf("\nWinner %c\n", g.winner);

	return 0;
}
