// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

typedef struct UnkActor_801003F4 {
    /* 0x000 */ u8 unk_0x000[0x250];
    /* 0x250 */ s32 mScores[4]; /* per player */
    /* 0x260 */ u8 unk_0x260[0x4];
    /* 0x264 */ s32 mOrder[4]; /* player indices, lowest score first */
    /* 0x274 */ s32 mRanks[4]; /* rank of each entry of mOrder, equal scores share one */
} UnkActor_801003F4;

typedef struct PlayerFlags {
    /* 0x0 */ u8 mFlags[4];
} PlayerFlags;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const PlayerFlags lbl_80543F18; /* all zero */

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
void* fn_802D6A9C(void);
void fn_802D7844(void* self, u8 value, s32 index);
