// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8_04_0C_2948 {
    /* 0x00 */ u16 mTileIndices[64];
} UnkStruct_8053AAF8_04_0C_2948; /* size = 0x80 */

typedef struct UnkStruct_8053AAF8_04_0C {
    /* 0x0000 */ u8 pad_0x0000[0x1048];
    /* 0x1048 */ u64 unk_0x1048[10][10][8]; /* 4 bits per entry; the first dimension is a guess */
    /* 0x2948 */ UnkStruct_8053AAF8_04_0C_2948 unk_0x2948[8]; /* one per layer, the count is a guess */
} UnkStruct_8053AAF8_04_0C; /* the rest isn't known yet */

typedef struct UnkStruct_8053AAF8_04 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ UnkStruct_8053AAF8_04_0C* unk_0x0C;
} UnkStruct_8053AAF8_04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_802D7544 {
    /* 0x00 */ u8 pad_0x00[0x14];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
} UnkStruct_802D7544; /* the rest isn't known yet */

extern UnkStruct_8053AAF8* lbl_8053AAF8;

/* fn_802D7AC4, inlined */
static inline u64 getNibbles(UnkStruct_802D7544* self, s32 layer) {
    if (layer < 8) {
        return lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][0];
    }
    return lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x1048[self->unk_0x18][self->unk_0x14][layer - 7];
}
