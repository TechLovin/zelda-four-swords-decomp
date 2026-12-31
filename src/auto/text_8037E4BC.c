// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x114];
    /* 0x114 */ void* unk_0x114[4];
} UnkStruct_8053AD78;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AD78* lbl_8053AD78;

u8 fn_80390818(void* arg0);

/* text_80189DEC.c has the same test as an out-of-line function. */
static inline BOOL isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}

s32 fn_8037E4BC(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (isPlayerBitSet(i) && fn_80390818(lbl_8053AD78->unk_0x114[i]) == 1) {
            return 1;
        }
    }
    return 0;
}
