#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <assert.h>

typedef int32_t i32;
typedef int64_t i64;
typedef uint32_t u32;
typedef uint64_t u64;
typedef uint8_t u8;

enum { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

enum {
	WPAWN = 'P',	 BPAWN = 'p',
	WKNIGHT = 'N',	 BKNIGHT = 'n',
	WBISHOP = 'B',	 BBISHOP = 'b',
	WROOK = 'R',	 BROOK = 'r',
	WQUEEN = 'Q',	 BQUEEN = 'q',
	WKING = 'K',	 BKING = 'k',
	EMPTY = '.'
}; // Pieces

enum {
	WHITE, BLACK
}; // color

enum {
	BOARD_SIZE = 64, RANK = 8
};

static inline u8 piece_type(u8 piece)
{
	u8 foo = piece - 'A';
	u8 type = 0;

	switch (foo) {
		case 15:
		case 47: type = PAWN; break;
		case 13:
		case 46: type = KNIGHT; break;
		case 1:
		case 33: type = BISHOP; break;
		case 17:
		case 49: type = ROOK; break;
		case 16:
		case 48: type = QUEEN; break;
		case 10:
		case 42: type = KING; break;
	}

	return type;
}
#endif // TYPES_H
