// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    f32 unk_0x0;
    f32 unk_0x4;
    f32 unk_0x8;
    f32 unk_0xC;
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
u8 fn_80272224(UnkPlayer* player, const UnkRect* rect, s32 arg2, s32 arg3, u8 arg4, u8 arg5);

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

u8 fn_80239B64(s32 index, const UnkRect* rect, s32 arg2, s32 arg3, u8 arg4, u8 arg5) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (isPlayerActive(index)) {
        return fn_80272224(lbl_8053AC90->unk_0x4[index], rect, arg2, arg3, arg4, arg5);
    }
    return 0;
}
