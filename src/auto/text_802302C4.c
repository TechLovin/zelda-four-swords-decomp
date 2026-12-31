// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    u8 unk_0x0[0xCAC];
    u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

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

BOOL fn_8024DA64(UnkPlayer* player, s32 arg1, u8 arg2);

BOOL fn_802302C4(s32 index, s32 arg1, u8 arg2) {
    if (lbl_8053AC90 == NULL) {
        return FALSE;
    }
    if (isPlayerActive(index)) {
        return fn_8024DA64(lbl_8053AC90->unk_0x4[index], arg1, arg2);
    }
    return FALSE;
}
