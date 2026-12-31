// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x3C];
    /* 0x3C */ f32 unk_0x3C; // x, y, z: fn_801CF0F4 takes the angle of x, y
    /* 0x40 */ f32 unk_0x40;
    /* 0x44 */ f32 unk_0x44;
    /* 0x48 */ u8 unk_0x48[0x50];
    /* 0x98 */ s32 unk_0x98; // direction (0-3) from fn_801F681C
} UnkActor;

extern const f32 lbl_8053F068; /* 0.0f */

s32 fn_801CF0F4(UnkActor* self);

static inline void setVec(UnkActor* self, f32 x, f32 y, f32 z) {
    self->unk_0x3C = x;
    self->unk_0x40 = y;
    self->unk_0x44 = z;
}

void fn_801D2CF0(UnkActor* self, UnkVec2* vec) {
    f32 x = vec->x;
    f32 y = vec->y;

    self->unk_0x3C = x;
    self->unk_0x40 = y;
    self->unk_0x44 = lbl_8053F068;
    self->unk_0x98 = fn_801CF0F4(self);
}
