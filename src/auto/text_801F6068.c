// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

/* Same object as in text_801F6058.c */
typedef struct UnkStruct_801F6068 {
    /* 0x0000 */ u8 unk_0x0[0x3020];
    /* 0x3020 */ s32 mScores[4];  /* highest first */
    /* 0x3030 */ s32 mPlayers[4]; /* the player each score belongs to */
} UnkStruct_801F6068;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_80236228(s32 player);
