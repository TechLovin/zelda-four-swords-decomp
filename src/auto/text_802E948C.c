// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_802E948C {
    /* 0x000 */ u8 unk_0x000[0x270];
    /* 0x270 */ f32 unk_0x270; /* current value */
    /* 0x274 */ f32 unk_0x274; /* target value */
    /* 0x278 */ f32 unk_0x278; /* step per frame */
} UnkStruct_802E948C;

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

#pragma exceptions on
BOOL fn_802E948C(UnkStruct_802E948C* self, f32 target, s32 frames) {
    f32 step;

    if (self->unk_0x270 == target) {
        return FALSE;
    }

    step = fabsf(self->unk_0x270 - target) / frames;
    if (self->unk_0x270 < target) {
        self->unk_0x278 = step;
    } else {
        self->unk_0x278 = -step;
    }
    self->unk_0x274 = target;
    return TRUE;
}
