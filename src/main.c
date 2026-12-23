#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/move.h"

int main(void)
{
	srand(time(NULL));
	GameState g = init_game();
	size_t len = 0;
	char buf[27][4], frm[2], to[2];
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
				memcpy(frm, to, 2);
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
