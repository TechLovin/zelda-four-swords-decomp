// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xCAC];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkPlayerManager* lbl_8053AC90;

static inline u8 isPlayerActive(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 4) {
        return 0;
    }
    if (lbl_8053AC90->unk_0x4[index] == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0xCAC;
}

u8 fn_8022E438(s32 index, s32 otherIndex);
u8 fn_802408C0(void* player);

BOOL fn_802341D0(s32 index) {
    s32 i;

    if (lbl_8053AC90 == NULL) {
        return FALSE;
    }
    if (!isPlayerActive(index)) {
        return FALSE;
    }
    if (!(lbl_8053AAF8->unk_0x82 & (u8)(1 << index))) {
        return FALSE;
    }
    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && index != i && fn_8022E438(index, i) && !fn_802408C0(lbl_8053AC90->unk_0x4[i])) {
            return FALSE;
        }
    }
    return TRUE;
}
