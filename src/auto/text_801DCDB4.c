// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor_801DCDB4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x48];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u8 unk_0x090[0x8];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x09C[0x14];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x60];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x7C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x9B];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x74];
    /* 0x2A8 */ UnkEffect* unk_0x2A8;
    /* 0x2AC */ UnkEffect* unk_0x2AC;
} UnkActor_801DCDB4;

extern const f32 lbl_8053F378;
extern const f32 lbl_8053F37C;
extern const f32 lbl_8053F380;
extern const f32 lbl_8053F384;

void fn_801D0ED0(UnkActor_801DCDB4* self);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_801DCDB4(UnkActor_801DCDB4* self) {
    fn_801D0ED0(self);
    self->unk_0x60 = lbl_8053F378;
    self->unk_0x64 = lbl_8053F378;
    self->unk_0x68 = lbl_8053F37C;
    self->unk_0x6C = lbl_8053F37C;
    self->unk_0x70 = lbl_8053F380;
    self->unk_0x74 = lbl_8053F380;
    self->unk_0x78 = lbl_8053F384;
    self->unk_0x7C = lbl_8053F384;
    self->unk_0x80 = lbl_8053F380;
    self->unk_0x84 = lbl_8053F380;
    self->unk_0x88 = lbl_8053F384;
    self->unk_0x8C = lbl_8053F384;
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x300;
    self->unk_0x114 = 2;
    self->unk_0x194 = 1;
    self->unk_0x2A8 = fn_8013CC50(self->mLayer, &self->mPos, 0x256, 0, 0, NULL, NULL, 1, lbl_8053F380);
    self->unk_0x2AC = fn_8013CC50(self->mLayer, &self->mPos, 0x257, 0, 0, NULL, NULL, 1, lbl_8053F380);
}
