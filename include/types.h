#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <ctype.h>
#include <assert.h>

typedef int8_t i8;
typedef uint8_t u8;
typedef int32_t i32;
typedef uint32_t u32;
typedef int64_t i64;
typedef uint64_t u64;

enum PieceType: u8 { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

enum Pieces: u8 {
	WPAWN = 'P',	 BPAWN = 'p',
	WKNIGHT = 'N',	 BKNIGHT = 'n',
	WBISHOP = 'B',	 BBISHOP = 'b',
	WROOK = 'R',	 BROOK = 'r',
	WQUEEN = 'Q',	 BQUEEN = 'q',
	WKING = 'K',	 BKING = 'k',
	EMPTY = '.'
}; // Pieces

enum Color: u8 {
	BLACK, WHITE
}; // color

enum : u8 {
	BOARD_SIZE = 64, RANK = 8, COL = 8
};

static i8 piece_type(u8 piece)
{
	i8 mod = 32, type = 0;
	i8 alphabet_idx = piece % mod;
	if (piece < 64) return -1;

	switch (alphabet_idx) {
		case 16: type = PAWN; break;
		case 14: type = KNIGHT; break;
		case 2:  type = BISHOP; break;
		case 18: type = ROOK; break;
		case 17: type = QUEEN; break;
		case 11: type = KING; break;
	}

	return type;
}

static i8 piece_color(u8 piece)
{
	i8 mod = 64;
	i8 color = piece % mod < 32? WHITE : BLACK;
	if (piece < 64) return -1;

	return color;
}


#endif // TYPES_H
