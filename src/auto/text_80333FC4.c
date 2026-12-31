// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 mDirection;
    /* 0x244 */ s32 unk_0x244;
} UnkActor;

extern const f32 lbl_80541F40;
extern const f32 lbl_80541F54;
extern const f32 lbl_80541F58;
extern const f32 lbl_80541F5C;
extern const f32 lbl_80541F60;
extern const f32 lbl_80541F64;
extern const f32 lbl_80541F68;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_80333FC4(UnkActor* self) {
    self->mDirection = (self->mParams >> 4) & 0xF;
    self->unk_0x108 = 0x80;
    if (self->mParams & 0xF) {
        self->unk_0x23C = 1;
        self->unk_0x060 = lbl_80541F54;
        self->unk_0x064 = lbl_80541F54;
        self->unk_0x068 = lbl_80541F58;
        self->unk_0x06C = lbl_80541F58;
    } else {
        self->unk_0x23C = 0;
        self->unk_0x060 = lbl_80541F5C;
        self->unk_0x064 = lbl_80541F5C;
        self->unk_0x068 = lbl_80541F60;
        self->unk_0x06C = lbl_80541F60;
    }
    switch (self->mDirection) {
    case 0:
        self->unk_0x03C.x = lbl_80541F40;
        self->unk_0x03C.y = lbl_80541F64;
        self->unk_0x03C.z = lbl_80541F40;
        break;
    case 1:
        self->unk_0x03C.x = lbl_80541F40;
        self->unk_0x03C.y = lbl_80541F68;
        self->unk_0x03C.z = lbl_80541F40;
        break;
    case 2:
        self->unk_0x03C.x = lbl_80541F64;
        self->unk_0x03C.y = lbl_80541F40;
        self->unk_0x03C.z = lbl_80541F40;
        break;
    case 3:
        self->unk_0x03C.x = lbl_80541F68;
        self->unk_0x03C.y = lbl_80541F40;
        self->unk_0x03C.z = lbl_80541F40;
        break;
    }
    self->unk_0x230 = 0;
    self->unk_0x238 = 0;
    self->unk_0x234 = 30;
    self->unk_0x244 = 0;
    fn_801F0E34(self, 0x30019, 0);
}
