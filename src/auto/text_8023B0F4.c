// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkPlayer {
    u8 unk_0x0[0xCAC];
    u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
u8 fn_802730D8(UnkPlayer* player, const Box2f* box, s32 arg2, f32 arg3, u8 arg4);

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

u8 fn_8023B0F4(s32 index, const Box2f* box, s32 arg2, f32 arg3, u8 arg4) {
    if (lbl_8053AC90 == NULL) {
        return FALSE;
    }
    if (isPlayerActive(index)) {
        return fn_802730D8(lbl_8053AC90->unk_0x4[index], box, arg2, arg3, arg4);
    }
    return FALSE;
}
