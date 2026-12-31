// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} UnkRect;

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

s32 fn_80272E98(UnkPlayer* player, const UnkRect* rect, s32 arg2);

s32 fn_80239C00(s32 index, const UnkRect* rect, s32 arg2) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (isPlayerActive(index)) {
        return fn_80272E98(lbl_8053AC90->unk_0x4[index], rect, arg2);
    }
    return 0;
}
