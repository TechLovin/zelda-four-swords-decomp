// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor_801BDA40 {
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
    /* 0x195 */ u8 unk_0x195[0x113];
    /* 0x2A8 */ UnkEffect* mEffects[2];
} UnkActor_801BDA40;

extern const u16 lbl_8053EC88[2]; /* effect ids: 0x19E, 0x19C */
extern const f32 lbl_8053EC90;
extern const f32 lbl_8053EC94;
extern const f32 lbl_8053EC98;
extern const f32 lbl_8053EC9C;

void fn_801D0ED0(UnkActor_801BDA40* self);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_801BDA40(UnkActor_801BDA40* self) {
    s32 i;

    fn_801D0ED0(self);
    self->unk_0x60 = lbl_8053EC94;
    self->unk_0x64 = lbl_8053EC94;
    self->unk_0x68 = lbl_8053EC98;
    self->unk_0x6C = lbl_8053EC98;
    self->unk_0x70 = lbl_8053EC90;
    self->unk_0x74 = lbl_8053EC90;
    self->unk_0x78 = lbl_8053EC9C;
    self->unk_0x7C = lbl_8053EC9C;
    self->unk_0x80 = lbl_8053EC90;
    self->unk_0x84 = lbl_8053EC90;
    self->unk_0x88 = lbl_8053EC9C;
    self->unk_0x8C = lbl_8053EC9C;
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x194 = 1;
    self->unk_0x114 = 2;
    for (i = 0; i < 2; i++) {
        self->mEffects[i] = fn_8013CC50(self->mLayer, &self->mPos, lbl_8053EC88[i], 0, 0, NULL, NULL, 1, lbl_8053EC90);
    }
}
