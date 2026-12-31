// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x3C];
    /* 0x3C */ f32 unk_0x3C; // x, y
    /* 0x40 */ f32 unk_0x40;
} UnkActor;

extern f32 lbl_80534C00[]; // atan table

extern const f32 lbl_8053EFEC; /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
s32 fn_801F681C(u16 angle);                      // direction (0-3) of an angle

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053EFEC;
}

s32 fn_801CF0F4(UnkActor* self) {
    return fn_801F681C((s32)(fn_80093340(lbl_80534C00, self->unk_0x3C, self->unk_0x40) * lbl_8053EFEC));
}
