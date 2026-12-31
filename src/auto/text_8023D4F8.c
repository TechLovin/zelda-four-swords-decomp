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

s32 fn_80252F68(UnkPlayer* player);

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

static inline s32 getPlayerScrollY(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80252F68(lbl_8053AC90->unk_0x4[index]);
}

u16 fn_8023D4F8(const Vec3f* pos, s32 index) {
    s32 y;

    if (lbl_8053AC90 == NULL) {
        return 0xE0;
    }
    if (!isPlayerActive(index)) {
        return 0xE0;
    }
    y = (s32)(pos->y - pos->z) - getPlayerScrollY(index);
    if (y >= -0x20 && y < 0xE0) {
        return y;
    }
    return 0xE0;
}
