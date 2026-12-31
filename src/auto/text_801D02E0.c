// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2 {
    f32 x;
    f32 y;
} UnkVec2;

typedef struct UnkActor {
    u8 unk_0x0[0xC];
    UnkVec2 pos; // 0xC
} UnkActor;

extern f32 lbl_80534C00[]; // atan table

extern const f32 lbl_8053EFEC; /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053EFEC;
}

// Angle from the actor to a target position (0x8000 is half a turn).
s32 fn_801D02E0(UnkActor* self, const UnkVec2* target) {
    f32 radians = fn_80093340(lbl_80534C00, target->x - self->pos.x, target->y - self->pos.y);
    return radians * lbl_8053EFEC;
}
