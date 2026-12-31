// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct UnkPlayer {
    u8 unk_0x0[0xCAC];
    u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
extern const f32 lbl_80540008; /* 0.0f */

Vec2f* fn_802422C4(UnkPlayer* player);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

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

// The original returns the address of a stack temporary when there is no such player.
Vec2f* fn_8022DFD4(s32 index) {
    if (lbl_8053AC90 == NULL) {
        Vec2f zero;
        Vec2f_set(&zero, lbl_80540008, lbl_80540008);
        return &zero;
    }
    if (!isPlayerActive(index)) {
        Vec2f zero;
        Vec2f_set(&zero, lbl_80540008, lbl_80540008);
        return &zero;
    }
    return fn_802422C4(lbl_8053AC90->unk_0x4[index]);
}
