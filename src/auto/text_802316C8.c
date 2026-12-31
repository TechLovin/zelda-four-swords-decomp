// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f unk_0x8;
    /* 0x014 */ u8 unk_0x14[0xCAC - 0x14];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
extern Vec3f lbl_804CF460; /* returned when there's no active player */

u8 fn_80290070(UnkPlayer* player, s32 arg1, Vec3f* arg2, Vec3f* arg3, s32 arg4);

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

static inline Vec3f* getPlayerPos(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (!isPlayerActive(index)) {
        return &lbl_804CF460;
    }
    return &lbl_8053AC90->unk_0x4[index]->unk_0x8;
}

u8 fn_802316C8(s32 index, s32 arg1, Vec3f* arg2) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80290070(lbl_8053AC90->unk_0x4[index], arg1, getPlayerPos(index), arg2, 0x11);
}
