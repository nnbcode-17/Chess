#include <ctype.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "../include/move.h"

size_t gen_pawn(const GameState *game, const char *pos, char list[][4])
{
	char p = idx_board(game, pos);
	size_t size = 0;
	
	if(!(p == 'p' && !game->turn || p == 'P' && game->turn)) return size;

	bool is_home_rank = (pos[1] == '2' && isupper(p)) || (pos[1] == '7' && islower(p));
	bool is_passent = (pos[1] == '5' && isupper(p)) || (pos[1] == '4' && islower(p));
	int32_t dir = game->turn? 1 : -1;
	
	int32_t pawn_offset[6][2]  = { {0,dir}, {0, 2*dir}, {1, dir}, {-1, dir}, {-1,0}, {1,0} };

	for (size_t i = 0; i < 6; i++){
		char buf[3] = {pos[0] + pawn_offset[i][0], pos[1] + pawn_offset[i][1]};

		if (i == 0 && is_inbound(buf) && is_empty(game, buf)){
			list[size][2] = NONE; strcpy(list[size++], buf);
		}
		else if (i == 1 && is_home_rank && is_inbound(buf) && is_empty(game, buf)){
			list[size][2] = NONE; strcpy(list[size++], buf);
		}
		else if (i > 1 && i < 4 && is_inbound(buf) && is_enemy(game, buf)){
			list[size][2] = CAPT; strcpy(list[size++], buf);
		}
		else if (i >= 4 && is_passent && is_inbound(buf)) {
			char ch = idx_board(game, buf);

			if (ch == 'p' || ch == 'P' && is_enemy(game, buf)) {
				buf[1] += dir;

				if (is_inbound(buf) && is_empty(game, buf)){
					list[size][2] = PASS; strcpy(list[size++], buf);
				}
			}
		}
		is_home_rank = is_home_rank && is_inbound(buf) && is_empty(game, buf);
	}

	return size;
}

size_t gen_knight(const GameState *game, const char *pos, char list[][4])
{
	char p = idx_board(game, pos);
	size_t size = 0;
	if (!(p == 'n' && !game->turn || p == 'N' && game->turn)) return size;

	int32_t knight_offset[8][2] = { {2, 1}, {2, -1}, {-2, 1}, {-2, -1}, {1, 2}, {-1, 2}, {1, -2}, {-1, -2} };

	for (size_t i = 0; i < 8; i++) {
		char buf[3] = {pos[0] + knight_offset[i][0], pos[1] + knight_offset[i][1]};
		
		if(is_inbound(buf) && is_empty(game, buf)){
			list[size][2] = NONE; strcpy(list[size++], buf);
		}
		else if (is_inbound(buf) && is_enemy(game, buf)){
			list[size][2] = CAPT; strcpy(list[size++], buf);
		}
	}

	return size;
}

size_t gen_rook(const GameState *game, const char *pos, char list[][4])
{
	char p = idx_board(game, pos);
	size_t size = 0;
	if (!(p == 'r' && !game->turn || p == 'R' && game->turn)) return size;

	int32_t rook_offset[4][2] = { {0, 1}, {0, -1}, {1, 0}, {-1, 0} };

	for (size_t i = 0; i < 4; i++) {
		char buf[3] = {pos[0] + rook_offset[i][0], pos[1] + rook_offset[i][1]};

		while( is_inbound(buf) && !is_ally(game, buf)){
			if (is_empty(game, buf)){
				list[size][2] = NONE; strcpy(list[size++], buf);
			}
			else if (is_enemy(game, buf)){
				list[size][2] = CAPT; strcpy(list[size++], buf);
			break;
			}

			buf[0] += rook_offset[i][0], buf[1] += rook_offset[i][1];
		}
	}

	return size;
}

size_t gen_bishop(const GameState *game, const char *pos, char list[][4])
{
	char p = idx_board(game, pos);
	size_t size = 0;
	if (!(p == 'b' && !game->turn || p == 'B' && game->turn)) return size;

	int32_t rook_offset[4][2] = { {1, 1}, {1, -1}, {-1, 1}, {-1, -1} };

	for (size_t i = 0; i < 4; i++) {
		char buf[3] = {pos[0] + rook_offset[i][0], pos[1] + rook_offset[i][1]};

		while( is_inbound(buf) && !is_ally(game, buf)){
			if (is_empty(game, buf)){
				list[size][2] = NONE; strcpy(list[size++], buf);
			}
			else if (is_enemy(game, buf)){
				list[size][2] = CAPT; strcpy(list[size++], buf);
			break;
			}

			buf[0] += rook_offset[i][0], buf[1] += rook_offset[i][1];
		}
	}

	return size;
}

size_t gen_queen(const GameState *game, const char *pos, char list[][4])
{
	char p = idx_board(game, pos);
	size_t size = 0;
	if (!(p == 'q' && !game->turn || p == 'Q' && game->turn)) return size;

	int32_t queen_offset[8][2] = { {0, 1}, {0, -1}, {1, 0}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}  };

	for (size_t i = 0; i < 8; i++) {
		char buf[3] = {pos[0] + queen_offset[i][0], pos[1] + queen_offset[i][1]};

		while( is_inbound(buf) && !is_ally(game, buf)){
			if (is_empty(game, buf)){
				list[size][2] = NONE; strcpy(list[size++], buf);
			}
			else if (is_enemy(game, buf)){
				list[size][2] = CAPT; strcpy(list[size++], buf);
				break;
			}

			buf[0] += queen_offset[i][0], buf[1] += queen_offset[i][1];
		}
	}

	return size;
}

size_t gen_king(const GameState *game, const char *pos, char list[][4])
{
	char p = idx_board(game, pos);
	size_t size = 0;
	if (!(p == 'k' && !game->turn || p == 'K' && game->turn)) return size;

	int32_t king_offset[8][2] = { {0, 1}, {0, -1}, {1, 0}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}  };

	for (size_t i = 0; i < 8; i++) {
		char buf[3] = {pos[0] + king_offset[i][0], pos[1] + king_offset[i][1]};

		if (is_inbound(buf) && is_empty(game, buf)){
		 list[size][2] = NONE; strcpy(list[size++], buf);
		}
		else if (is_inbound(buf) && is_enemy(game, buf)){
		 list[size][2] = CAPT; strcpy(list[size++], buf);
		}
	}

	if (game->turn) {
		if (game->w_castling_kside && is_empty(game, "f1") && is_empty(game, "g1") && is_safe(game, "f1") && is_safe(game, "g1")) {
			 list[size][2] = KCAST; strcpy(list[size++], "g1");
		}
		if (game->w_castling_qside && is_empty(game, "d1") && is_empty(game, "c1") && is_empty(game, "b1") && is_safe(game, "d1") && is_safe(game, "c1") && is_safe(game, "b1")) {
			 list[size][2] = QCAST; strcpy(list[size++], "b1");
		}
	}
	else{
		if (game->b_castling_kside && is_empty(game, "f8") && is_empty(game, "g8") && is_safe(game, "f8") && is_safe(game, "g8")) {
			 list[size][2] = KCAST; strcpy(list[size++], "g8");
		}
		if (game->b_castling_qside && is_empty(game, "d8") && is_empty(game, "c8") && is_empty(game, "b8") && is_safe(game, "d8") && is_safe(game, "c8") && is_safe(game, "b8")) {
			 list[size][2] = QCAST; strcpy(list[size++], "b8");
		}
	}
	return size;
}

size_t filter_moves(const GameState *game, const char *pos, char list[][4], int32_t size)
{
	if (size == 0) return 0;

	int count = size;
	for (int i = size - 1; i >= 0; i--) {
		GameState copy = *game;
		update_board(&copy, pos, list[i]);
		char *king = game->turn? copy.w_king_pos : copy.b_king_pos;
		copy.turn = game->turn;

		if (!is_safe(&copy, king)) {
			strcpy(list[i], list[count-1]);
			count--;
		}
	}

	return count;
}

size_t gen_moves(const GameState *game, const char *pos, char list[][4])
{
	char p = idx_board(game, pos);
	size_t size = 0;
	if (p == 'p' || p == 'P') size = gen_pawn(game, pos, list);
	else if (p == 'r' || p == 'R') size = gen_rook(game, pos, list);
	else if (p == 'n' || p == 'N') size = gen_knight(game, pos, list);
	else if (p == 'b' || p == 'B') size = gen_bishop(game, pos, list);
	else if (p == 'q' || p == 'Q') size = gen_queen(game, pos, list);
	else if (p == 'k' || p == 'K') size = gen_king(game, pos, list);

	if (size) size = filter_moves(game, pos, list, size);

	return size;
}

bool is_ongoing(GameState *game)
{
	char *king = game->turn? game->w_king_pos : game->b_king_pos;

	char buf[27][4];
	int32_t pieces[16];
	int32_t p_size = get_all_pieces(game, pieces, game->turn);
	int32_t count = 0;

	for (size_t i = 0; i < p_size; i++) {
		int32_t idx = pieces[i];
		char pos[3] = {'a' + idx / RANK, '8' - idx % COL};
		if (is_ally(game, pos)) count += gen_moves(game, pos, buf);
		if (count) return true;
	}
	if (!is_safe(game, king) && count == 0) {
		game->winner = game->turn? 'b' : 'w';
		return false;
	}
	else if (is_safe(game, king) && count == 0){
		game->winner = 'd';
		return false;
	}

	return true;
}

void rand_move(const GameState *g, char *move)
{
	int32_t piece_positions[16];
	int32_t s = 0;
	char buf[27][4];
	int32_t c = get_all_pieces(g, piece_positions, BLACK);

	while (c > 0) {
		int32_t piece_idx = rand() % c;
		int32_t board_idx = piece_positions[piece_idx];
		char pos[3]  = {'a' + (board_idx % COL), '8' - (board_idx / RANK)};
		s = gen_moves(g, pos, buf);

		if (s) {
			int32_t move_idx = rand() % s;
			strcpy(move, pos); strcat(move, buf[move_idx]);
			break;
		}
		else {
			piece_positions[piece_idx] = piece_positions[c-1];
			c--;
		}
	}
}
