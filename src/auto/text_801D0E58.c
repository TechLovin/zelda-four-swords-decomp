// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkActor_801D0E58 {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ Vec2f unk_0xC;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ f32 unk_0x1C;
    /* 0x20 */ f32 unk_0x20;
    /* 0x24 */ f32 unk_0x24;
    /* 0x28 */ f32 unk_0x28;
    /* 0x2C */ f32 unk_0x2C;
} UnkActor_801D0E58;

void fn_801CCD34(const Vec2f* pos, Vec2f* center);

void fn_801D0E58(UnkActor_801D0E58* self) {
    Vec2f center;

    fn_801CCD34(&self->unk_0xC, &center);
    self->unk_0xC.x = center.x;
    self->unk_0xC.y = center.y;
    self->unk_0x18 = self->unk_0xC.x;
    self->unk_0x1C = self->unk_0xC.y;
    self->unk_0x20 = self->unk_0x14;
    self->unk_0x24 = self->unk_0xC.x;
    self->unk_0x28 = self->unk_0xC.y;
    self->unk_0x2C = self->unk_0x14;
}
