#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/chess_core.h"
#include "../include/move.h"

#define FLAG_PAIR 2
#define FLAG_SOLO 1
#define FLAG_SEL 0
#define QUIT 9

int16_t get_input(char *frm, char *to)
{
	int16_t size = 16;
	char input[size];
	fgets(input, size, stdin);
	if (input[0] == 'q') return QUIT;

	if (valid_format(input) && valid_format(input + 3)) {
		memcpy(frm, input, 2), memcpy(to, input+3, 2);
		return FLAG_PAIR;
	}
	else if (valid_format(input) && frm[0] != '\0') {
		memcpy(to, input, 2);
		return FLAG_SOLO;
	}
	else if (valid_format(input)) {
		memcpy(frm, input, 2);
		return FLAG_SEL;
	}
	return -1;
}

int16_t get_move_idx(char *move, char list[][4], int16_t s)
{
	for (size_t i = 0; i < s; i++) {
		if (move[0] == list[i][0] && move[1] == list[i][1]) return i;
	}
	return -1;
}

int main(void)
{
	GameState g = init_game();
	size_t len = 0;
	char buf[27][4], frm[2], to[2];
	tui_print(&g, buf, len);

	while(get_status(&g)) {
		printf("Enter move or Cell '(from,to)'\n\033[34m-> \033[m");
		int16_t input_flag = get_input(frm, to);
		if (input_flag == QUIT) break;

		if (input_flag == FLAG_PAIR) {
			len = gen_moves(&g, frm, buf);
			int16_t idx = get_move_idx(to, buf, len);

			if (idx != -1) {
				update_board(&g, frm, buf[idx]);
				frm[0] = 0, len = 0;
			}
		}
		else if (input_flag == FLAG_SOLO && is_ally(&g, to)) {
			memcpy(frm, to, 2);
			len = gen_moves(&g, frm, buf);
		}
		else if (input_flag == FLAG_SOLO) {
			int16_t idx = get_move_idx(to, buf, len);

			if (idx != -1) {
				update_board(&g, frm, buf[idx]);
				frm[0] = 0, len = 0;
			}
		}
		else if (input_flag == FLAG_SEL) {
			len = gen_moves(&g, frm, buf);
		}
		printf("\033[A\033[2K\n\033[14A");
		tui_print(&g, buf, len);
	}

	return 0;
}



