#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "../include/chess_core.h"

GameState init_game()
{
	const char *initial_fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq";
	return str_to_board(initial_fen);
}

GameState str_to_board(const char *fen)
{
	GameState game = {.winner = NONE};
	size_t i;

	for (i = 0; *fen && *fen != ' '; fen++){
		int32_t skip_count = *fen - '0';
		if (skip_count > 0 && skip_count<= 8) {
			for (size_t k = 0; k < skip_count; k++, i++){
				game.board[i] = EMPTY;
			}
			continue;
		}
		else if (*fen == '/'){
			continue;
		}
		if (*fen == 'K'){
			size_t rank = i / RANK, col = i % COL;
			game.w_king_pos[0] = 'a' + col, game.w_king_pos[1] = '8' - rank, game.w_king_pos[2] = '\0';
		}
		else if (*fen == 'k'){
			size_t rank = i / RANK, col = i % COL;
			game.b_king_pos[0] = 'a' + col, game.b_king_pos[1] = '8' - rank, game.b_king_pos[2] = '\0';
		}
		game.board[i] = *fen;
		i++;
	}
	assert(i == RANK*COL);

	fen++;
	assert(*fen == 'w' || *fen == 'b');
	game.turn = *fen == 'w';
	fen++;

	while(*fen && *fen != '-'){
		switch (*fen){
			case 'K':
				game.w_castling_kside = true;
				assert('K' == idx_board(&game, "e1") && 'R' == idx_board(&game, "h1"));
				break;
			case 'Q':
				game.w_castling_qside = true;
				assert('K' == idx_board(&game, "e1") && 'R' == idx_board(&game, "a1"));
				break;
			case 'k':
				game.b_castling_kside = true;
				assert('k' == idx_board(&game, "e8") && 'r' == idx_board(&game, "h8"));
				break;
			case 'q':
				game.b_castling_qside = true;
				assert('k' == idx_board(&game, "e8") && 'r' == idx_board(&game, "a8"));
				break;
		}
		fen++;
	}


	return game;
}

void print_board(const GameState *game)
{
	for (size_t i = 0; i < RANK*COL + 8; i++) {
		char rank = '8' - i / RANK;
		char col = 'a' + i % COL;

		if (i % COL == 0 ) printf("\n%c\t", rank > '0'? rank : '\n');
		if (i < RANK*COL) printf("%c ", game->board[i]);
		if (i >= RANK*COL) printf("%c ", col);
	}
	printf("\n\n");
}

char idx_board(const GameState *game, const char *pos)
{
	int rank = '8' - pos[1];
	int col = pos[0] - 'a';
	int idx = RANK*rank + col;

	assert(rank>= 0 && rank < RANK);
	assert(col >=0 && col < COL);

	return game->board[idx];
}

void set_board(GameState *game, const char *pos, char val)
{
	int rank = '8' - pos[1];
	int col = pos[0] - 'a';
	int idx = RANK*rank + col;

	assert(rank >= 0 && rank < RANK);
	assert(col >=0 && col < COL);
	game->board[idx] = val;
}
bool is_inbound(const char *pos)
{
	return (pos[0] - 'a' >= 0 && pos[0] - 'a' < 8) && (pos[1] - '0' > 0 && pos[1] - '0' <= 8);
}

bool is_enemy(const GameState *game, const char *pos)
{
	int ch = idx_board(game, pos);
	if (game->turn) return islower(ch);
	else return isupper(ch);
}

bool is_ally(const GameState *game, const char *pos)
{
	int ch = idx_board(game, pos);
	if (game->turn) return isupper(ch);
	else return islower(ch);
}

bool is_empty(const GameState *game, const char *pos)
{
	return idx_board(game, pos) == EMPTY;
}

bool is_safe(const GameState *game, const char *pos)
{
	// Pawn check
	int32_t dir = game->turn? 1 : -1;
	int32_t step = 1;

	for (size_t i = 0; i < 2; i++){
		char buf[2] = {pos[0] + step, pos[1] + dir};

		if (is_inbound(buf) && is_enemy(game, buf)){
			char p = idx_board(game, buf);

			if (p == 'p' || p ==  'P')
				return false;
		}
		step = -step;
	}

	// Knight check
	int32_t knight_offset[8][2] = { {2, 1}, {2, -1}, {-2, 1}, {-2, -1}, {1, 2}, {-1, 2}, {1, -2}, {-1, -2} };
	for (size_t i = 0; i < 8; i++) {
		char buf[2] = {pos[0] + knight_offset[i][0], pos[1] + knight_offset[i][1]};

		if (is_inbound(buf) && is_enemy(game, buf)){
			char p = idx_board(game, buf);

			if (p == 'n' || p == 'N')
				return false;
		}
	}

	// King, queen, bishop, rook checks
	int32_t offset[8][2] = { {0, 1}, {0, -1}, {1, 0}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}  };
	for (size_t i = 0; i < 8; i++) {
		char buf[2] = {pos[0] + offset[i][0], pos[1] + offset[i][1]};

		if (is_inbound(buf) && is_enemy(game, buf)) {		// Checks if first move is enemy king
			char p = idx_board(game, buf);

			if (p == 'k' || p == 'K')
				return false;
		}

		while( is_inbound(buf) && !is_ally(game, buf)) {
			char p = idx_board(game, buf);
			if ( i < 4 && is_enemy(game, buf) && (p == 'q' || p == 'Q' || p == 'r' || p == 'R'))			// For i < 4 if enemy is queen or rook returns not safe.
				return false;
			else if ( i >= 4 && is_enemy(game, buf) && (p == 'q' || p == 'Q' || p == 'b' || p == 'B'))		// For i >= 4 if enemy is queen or bishop returns not safe.
				return false;
			else if (is_enemy(game, buf)) break;															// If is an enemy but not enemy of search stops exploring path.

			buf[0] += offset[i][0], buf[1] += offset[i][1];
		}
	}

	return true;
}

void update_board(GameState *game, const char *from, const char *to)
{
	char move_flag = to[2];
	char p = idx_board(game, from);
	if ((p == 'p' || p == 'P') && (to[1] == '1' || to[1] == '8')) p += 1;
	char captee = NONE;


	if (move_flag == CAPT) {
		captee = idx_board(game, to);
		set_board(game, to, p);
		set_board(game, from, EMPTY);
	}
	else if (move_flag == PASS) {
		int32_t dir = game->turn? -1 : 1;
		char captee_pos[2]; memcpy(captee_pos, to, 2); captee_pos[1] += dir;
		set_board(game, to, p); set_board(game, from, EMPTY); set_board(game, captee_pos, EMPTY);

	}
	else if(move_flag == KCAST){
		if (game->turn) {
			set_board(game, "g1", 'K'); set_board(game, "f1", 'R');
			set_board(game, "e1", EMPTY), set_board(game, "h1", EMPTY);
			game->w_castling_kside = false; game->w_castling_qside = false;
		}
		else {
			set_board(game, "g8", 'k'); set_board(game, "f8", 'r');
			set_board(game, "e8", EMPTY), set_board(game, "h8", EMPTY);
			game->b_castling_kside = false; game->b_castling_qside = false;
		}
	}
	else if (move_flag == QCAST) {
		if (game->turn) {
			set_board(game, "b1", 'K'); set_board(game, "c1", 'R');
			set_board(game, "e1", EMPTY), set_board(game, "a1", EMPTY);
			game->w_castling_qside = false; game->w_castling_kside = false;

		} else {
			set_board(game, "b8", 'k'); set_board(game, "c8", 'r');
			set_board(game, "e8", EMPTY), set_board(game, "a8", EMPTY);
			game->b_castling_qside = false; game->b_castling_kside = false;
		}
	}
	else {
		set_board(game, to, p); set_board(game, from, EMPTY);
	}
	if (p == 'K') game->w_castling_qside = false, game->w_castling_kside = false, memcpy(game->w_king_pos, to, 2);
	else if (p == 'k') game->b_castling_qside = false, game->b_castling_kside = false, memcpy(game->b_king_pos, to, 2);
	else if (p == 'R' && from[0] == 'h')  game->w_castling_kside = false;
	else if (p == 'R' && from[0] == 'a') game->w_castling_qside = false;
	else if (p == 'r' && from[0] == 'h') game->b_castling_kside = false;
	else if (p == 'r' && from[0] == 'a') game->b_castling_qside = false;
	game->turn = !game->turn;
}

bool valid_format(char *input)
{
	return isalpha(input[0]) && isdigit(input[1]) && is_inbound(input);
}

void tui_print(const GameState *game, const char moves[][4], size_t size)
{
	for (size_t i = 0; i < RANK*COL + 8; i++) {
		char rank = '8' - i / RANK;
		char col = 'a' + i % COL;

		if (i % COL == 0 ) printf("\n%c   ", rank > '0'? rank : '\n');
		if (i < RANK*COL) {
			bool flag = false;
			for (size_t j = 0; j < size; j++) {
				if (moves[j][0] == col && moves[j][1] == rank && (moves[j][2] == NONE || moves[j][2] == PASS)) {
					printf("\033[96mx \033[m"); flag = true; break;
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
		if (i >= RANK*COL) printf("%c%c ", i == RANK*COL? ' ': '\0', col - 32);

	}
	printf("\n\n");
}

int32_t get_input(char *frm, char *to)
{
	int32_t size = 16;
	char input[size];
	printf("Enter move or Cell '(from,to)'\n\033[34m-> \033[m");
	fgets(input, size, stdin);
	printf("\033[A\033[2K\n\033[14A");

	if (input[0] == 'q') return QUIT;

	if (valid_format(input) && valid_format(input + 3)) {
		memcpy(frm, input, 2), memcpy(to, input+3, 2);
		return PAIR;
	}
	else if (valid_format(input) && frm[0] != '\0') {
		memcpy(to, input, 2);
		return SOLO;
	}
	else if (valid_format(input)) {
		memcpy(frm, input, 2);
		return SEL;
	}
	return -1;
}


int32_t get_move_idx(char *move, char list[][4], int32_t s)
{
	for (size_t i = 0; i < s; i++) {
		if (move[0] == list[i][0] && move[1] == list[i][1]) return i;
	}
	return -1;
}

int32_t get_all_pieces(const GameState *g, int32_t *piece_buf, bool color)
{
	int (*is_target)(int);
	is_target = color == WHITE? isupper : islower;
	int32_t count = 0;

	for (size_t i = 0; i < RANK*COL; i++) {
		if (is_target(g->board[i]))
			piece_buf[count++] = i;
	}

	return count;
}
