// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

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

s32 fn_8024DC00(UnkPlayer* player, const Vec3f* pos, s32 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6);

s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s8 arg3, s8 arg4, s8 arg5, u8 arg6) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (isPlayerActive(index)) {
        return fn_8024DC00(lbl_8053AC90->unk_0x4[index], pos, arg2, arg3, arg4, arg5, arg6);
    }
    return 0;
}
