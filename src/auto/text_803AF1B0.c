// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_803AF1B0 {
    /* 0x000 */ u8 pad_0x000[0x330];
    /* 0x330 */ s32 mBonus[8];      // bonus of each player
    /* 0x350 */ s32 mShownBonus[8]; // counts up to mBonus
    /* 0x370 */ u8 pad_0x370[0x390 - 0x370];
    /* 0x390 */ s32 mPoints[12];
    /* 0x3C0 */ s32 unk_0x3C0[17]; // sprite ids
    /* 0x404 */ u8 pad_0x404[0x438 - 0x404];
    /* 0x438 */ s32 mFinishedCount;
    /* 0x43C */ u8 pad_0x43C[0x440 - 0x43C];
    /* 0x440 */ s32 mTimer;
    /* 0x444 */ u8 pad_0x444[0x450 - 0x444];
    /* 0x450 */ s32 unk_0x450; // picks the bonus table
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 pad_0x458[0x4AC - 0x458];
    /* 0x4AC */ u8 unk_0x4AC[17]; // selected slots
    /* 0x4BD */ u8 pad_0x4BD[0x4C1 - 0x4BD];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 pad_0x4C2[0x4C8 - 0x4C2];
    /* 0x4C8 */ u8 mLastSelected; // 0xFF: none
} UnkStruct_803AF1B0;

extern void* lbl_8053AF80; /* sound manager */
/* bonus of each rank */
extern const s32 lbl_804763A4[4];
extern const s32 lbl_804763B4[3];
extern const s32 lbl_80543380[2];

void fn_80458880(void* self, u32 arg1, s8 arg2);
