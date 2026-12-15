#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/chess_core.h"
#include "../include/move.h"

int main(void)
{
	GameState g = init_game();
	size_t input_size = 128, len = 0;
	char buf[27][4],input_buf[input_size], frm[2];
	bool selected = false;
	tui_print(&g, buf, len);

	while(1) {
		printf("Enter move or Cell '(from,to)'\n\r\033[34m-> \033[m");
		fgets(input_buf, input_size, stdin);
		printf("\033[A\033[2K\n");

		if (input_buf[0] == 'q') break;

		if (valid_format(input_buf) && valid_format(input_buf + 3)) {
			len = gen_moves(&g, input_buf, buf);

			for (size_t i = 0; i < len; i++) {
				if (input_buf[3] == buf[i][0] && input_buf[4] == buf[i][1]) {
					update_board(&g, input_buf, buf[i]);
					len = 0; break;
				}
			}
		}
		else if (valid_format(input_buf) && !selected) {
			memcpy(frm, input_buf, 2);
			len = gen_moves(&g, frm, buf);
			selected = true;
		}
		else if (valid_format(input_buf)) {
			if (is_ally(&g, input_buf)) {
				memcpy(frm, input_buf, 2);
				len = gen_moves(&g, frm, buf);
			}
			else {
				for (size_t i = 0; i < len; i++) {
					if (input_buf[0] == buf[i][0] && input_buf[1] == buf[i][1]) {
						update_board(&g, frm, buf[i]);
						selected = false;
						len = 0; break;
					}
				}
			}
		}
		printf("\033[14A");
		tui_print(&g, buf, len);
	}
	return 0;
}



