// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x196 - 0x70];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x230 - 0x197];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ Vec3f unk_0x234; /* copy of mPos */
    /* 0x240 */ u8 unk_0x240[0x4];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x260 - 0x254];
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ u8 unk_0x278[0x4];
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x298 - 0x284];
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ u8 unk_0x29C[0x4];
    /* 0x2A0 */ s32 unk_0x2A0[4];
} UnkActor;

extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_80540ACC; /* 1.0f */
extern const f32 lbl_80540ADC;
extern const f32 lbl_80540AE0;
extern const f32 lbl_80540AE4;
extern const f32 lbl_80540AE8;
extern const f32 lbl_80540AEC;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F6058(void* manager, s32 index);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 arg1, s32 arg2, s32 arg3);

#pragma pack(push, 4)
typedef struct PSVec3f {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} PSVec3f;
#pragma pack(pop)

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = ((const PSVec3f*)src)->xy;
    f32 z = ((const PSVec3f*)src)->z;

    ((PSVec3f*)dst)->z = z;
    ((PSVec3f*)dst)->xy = xy;
}

void fn_802B8C44(UnkActor* self) {
    s32 i;

    self->unk_0x060 = lbl_80540ADC;
    self->unk_0x064 = lbl_80540ADC;
    self->unk_0x068 = lbl_80540AE0;
    self->unk_0x06C = lbl_80540AE0;
    self->unk_0x244 = 180;
    self->unk_0x248 = 20;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x260 = lbl_80540ACC;
    self->unk_0x268 = lbl_80540AE4;
    self->unk_0x264 = lbl_80540AE8;
    self->unk_0x26C = lbl_80540AEC;
    Vec3f_copy(&self->unk_0x234, &self->mPos);
    self->unk_0x270 = 0;
    self->unk_0x274 = 0;
    self->unk_0x298 = 4;
    self->unk_0x280 = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x2A0[i] = fn_801F6058(fn_801F856C(), i);
    }
    self->unk_0x27C = 0;
    self->unk_0x196 = 1;
    self->unk_0x230 = 0;
    fn_801F0E34(self, 0x4003F, 0);
    fn_8043D67C(lbl_8053AED0, 0x197, 0, 0);
}
