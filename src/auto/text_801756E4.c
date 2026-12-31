// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkObject_801756E4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 unk_0x00C[3]; /* position */
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 unk_0x248; /* timer */
    /* 0x24C */ u8 unk_0x24C[0x258 - 0x24C];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x264 - 0x25C];
    /* 0x264 */ s32 unk_0x264;
} UnkObject_801756E4;

extern const f32 lbl_8053DB50; /* 2.0f */
extern const f32 lbl_8053DB54; /* 1.0f */
extern const char lbl_80466820[]; /* "enemy_both2_sob.bin" */

void fn_801F02BC(UnkObject_801756E4* self, const char* arg1, s32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6,
                 s32 arg7, s32 arg8);

static inline void addF32(f32* value, f32 amount) {
    *value += amount;
}

static inline void subF32(f32* value, f32 amount) {
    *value -= amount;
}

void fn_801756E4(UnkObject_801756E4* self) {
    s32 flag = 0;
    Vec3f pos;

    pos.x = self->unk_0x00C[0];
    pos.y = self->unk_0x00C[1];
    pos.z = self->unk_0x00C[2];

    /* shake sideways */
    if (self->unk_0x248 > 30 && self->unk_0x248 < 130) {
        if (!(self->unk_0x248 & 2)) {
            self->unk_0x00C[0] += lbl_8053DB50;
        } else {
            self->unk_0x00C[0] -= lbl_8053DB50;
        }
    }
    if (self->unk_0x264 != 0) {
        flag = 1;
    }
    fn_801F02BC(self, lbl_80466820, self->unk_0x258 + 0x158, lbl_8053DB54, lbl_8053DB54, 0, 7, flag, 0);
    self->unk_0x00C[0] = pos.x;
    self->unk_0x00C[1] = pos.y;
    self->unk_0x00C[2] = pos.z;
}
