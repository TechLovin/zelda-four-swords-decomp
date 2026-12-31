// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
extern "C" {
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkEffect;

struct UnkCamera {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ u8 unk_0x14[0xC];
    /* 0x20 */ f32 unk_0x20;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
};

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805413F8; /* 0.0f */
extern const f32 lbl_805413FC;

void* fn_804578F4(void* self, const void* pos, s32 arg2, s32 arg3); /* constructor */
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
}

class UnkClass_804578F4 {
public:
    UnkClass_804578F4(const void* pos, s32 arg1, s32 arg2) { fn_804578F4(this, pos, arg1, arg2); }

    /* 0x00 */ u8 unk_0x00[0x5C];
}; // size 0x5C

struct UnkClass_802ECDA4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x88];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x19C];
    /* 0x230 */ UnkClass_804578F4* unk_0x230;
    /* 0x234 */ UnkEffect* mEffect;
    /* 0x238 */ u8 unk_0x238[0x4];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ Vec3f mEffectPos;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
};

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802ECDA4(UnkClass_802ECDA4* self) {
    self->unk_0x23C = self->mParams & 0xF;
    self->unk_0x254 = (self->mParams >> 4) & 0xF;

    UnkCamera* camera = lbl_8053AB10->unk_0x24;
    self->mEffectPos.x = -camera->unk_0x10;
    self->mEffectPos.y = -camera->unk_0x20;
    self->mEffectPos.z = lbl_805413F8;

    if (self->unk_0x23C & 1) {
        self->mEffect = fn_8013CC50(self->mLayer, &self->mEffectPos, 0x3E6, 1, 1, 0, 0, 1, lbl_805413FC);
    } else if (self->unk_0x23C & 2) {
        self->mEffect = fn_8013CC50(self->mLayer, &self->mEffectPos, 0x3E5, 1, 1, 0, 0, 1, lbl_805413FC);
    } else if (self->unk_0x23C & 4) {
        self->mEffect = fn_8013CC50(self->mLayer, &self->mEffectPos, 0x3E4, 1, 1, 0, 0, 1, lbl_805413FC);
    } else {
        self->mEffect = fn_8013CC50(self->mLayer, &self->mEffectPos, 0x3EB, 1, 1, 0, 0, 1, lbl_805413FC);
    }

    self->unk_0x240 = 0;
    self->unk_0x250 = 0;
    self->unk_0x230 = new UnkClass_804578F4(0, 0, 8);
}
#pragma cplusplus reset
