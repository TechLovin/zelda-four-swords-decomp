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

s32 fn_8024D99C(UnkPlayer* player, const Vec3f* arg1, u8 arg2);

s32 fn_802303FC(s32 index, const Vec3f* arg1, u8 arg2) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (isPlayerActive(index)) {
        return fn_8024D99C(lbl_8053AC90->unk_0x4[index], arg1, arg2);
    }
    return 0;
}
