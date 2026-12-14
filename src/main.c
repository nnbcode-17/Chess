#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "../include/chess_core.h"
#include "../include/move.h"


void tui_print(const GameState *game, const char moves[][4], size_t size);
int16_t input(char *frm, char *to);

int main(void)
{
	GameState g = init_game();
	char buf[27][4], frm[2], to[2];
	size_t s = 0;

	while (get_status(&g)) {
		tui_print(&g, buf, s);
		int16_t f = input(frm, to);

		if (f == 1) {
			s = gen_moves(&g, frm, buf);
			tui_print(&g, buf, s);
		}
		else if (f == 2) {
			s = gen_moves(&g, frm, buf);
			for (size_t i = 0; i < s; i++) {
				if (to[0] == buf[i][0] && to[1] == buf[i][1]) {
					update_board(&g, frm, buf[i]), s = 0;
					tui_print(&g, buf, 0);
					break;
				}
			}
		}
	}
	return 0;
}

void tui_print(const GameState *game, const char moves[][4], size_t size)
{
	system("clear");
	for (size_t i = 0; i < RANK*COL + 8; i++) {
		char rank = '8' - i / RANK;
		char col = 'a' + i % COL;

		if (i % COL == 0 ) printf("\n%c\t", rank > '0'? rank : '\n');
		if (i < RANK*COL) {
			bool flag = false;
			for (size_t j = 0; j < size; j++) {
				if (moves[j][0] == col && moves[j][1] == rank && (moves[j][2] == NONE || moves[j][2] == PASS)) {
					printf("\033[32mx \033[m"); flag = true; break;
				}
				else if (moves[j][0] == col && moves[j][1] == rank && moves[j][2] == CAPT) {
					printf("\033[31m%c \033[m", islower(game->board[i])?game->board[i] - 32 : game->board[i]); flag = true; break;
				}
				else if (moves[j][0] == col && moves[j][1] == rank && (moves[j][2] == KCAST || moves[j][2] == QCAST)) {
					printf("\033[32mC \033[m"); flag = true; break;
				}
			}
			if (!flag && islower(game->board[i]))
				printf("\033[35m%c \033[m", game->board[i] - 32);
			else if (!flag)
				printf("%c ", game->board[i]);

		}
		if (i >= RANK*COL) printf("%c ", col - 32);

	}
	printf("\n\n");
}


int16_t input(char *frm, char *to)
{
	int16_t s = 6;
	char buf[s];
	int16_t flag = 0;
	printf("-> ");
	fgets(buf, s, stdin);
	fflush(stdin);
	if (isalpha(buf[0]) && isdigit(buf[1])) {
		buf[0] =isupper(buf[0])?  buf[0] - 32: buf[0];
		memcpy(frm, buf, 2);
		flag++;
	} else return flag;

	if (buf[2] == ',' && isalpha(buf[3]) && isdigit(buf[4])) {
		buf[3] = isupper(buf[3])? buf[3] - 32: buf[3];
		memcpy(to, buf+3, 2);
		flag++;
	}
	
	return flag;
}

