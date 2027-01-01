// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* Same object as in text_803AF1B0.c */
typedef struct UnkStruct_803AFCF0 {
    /* 0x000 */ u8 pad_0x000[0x330];
    /* 0x330 */ s32 mBonus[4];      // bonus of each player
    /* 0x340 */ s32 mShownBonus[4]; // counts up to mBonus
    /* 0x350 */ u8 pad_0x350[0x3C0 - 0x350];
    /* 0x3C0 */ s32 unk_0x3C0[17]; // sprite ids
    /* 0x404 */ u8 pad_0x404[0x438 - 0x404];
    /* 0x438 */ s32 mFinishedCount;
    /* 0x43C */ u8 pad_0x43C[0x450 - 0x43C];
    /* 0x450 */ s32 unk_0x450; // picks the bonus table
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 pad_0x458[0x4AC - 0x458];
    /* 0x4AC */ u8 unk_0x4AC[17]; // selected slots
    /* 0x4BD */ u8 pad_0x4BD[0x4C1 - 0x4BD];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 pad_0x4C2[0x4C8 - 0x4C2];
    /* 0x4C8 */ u8 mLastSelected; // 0xFF: none
} UnkStruct_803AFCF0;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 pad_0x000[0x190];
    /* 0x190 */ s32 unk_0x190[4]; // points of each player
} UnkStruct_80529DEC;

#pragma cplusplus on
extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053AF80; /* sound manager */
/* bonus of each rank */
extern const s32 lbl_80476388[4];
extern const s32 lbl_80476398[3];
extern const s32 lbl_80543378[2];

void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803AFCF0(UnkStruct_803AFCF0* self);
}
