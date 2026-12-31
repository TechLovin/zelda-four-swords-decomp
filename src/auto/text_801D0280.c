// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec3 {
    f32 x;
    f32 y;
    f32 z;
} UnkVec3;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ UnkVec3 pos;
    /* 0x018 */ u8 unk_0x18[0x1AC - 0x18];
    /* 0x1AC */ UnkVec3 unk_0x1AC[1]; // target positions, count unknown
} UnkActor;

extern f32 lbl_80534C00[]; // atan table

extern const f32 lbl_8053EFEC; /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053EFEC;
}

static inline s32 angleTo(const UnkActor* __restrict self, const UnkVec3* __restrict target) {
    return atan2Angle(target->x - self->pos.x, target->y - self->pos.y);
}
