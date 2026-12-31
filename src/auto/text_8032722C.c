// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor_8032722C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0xB0 - 0x70];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x258 - 0x254];
    /* 0x258 */ Vec3f unk_0x258;
    /* 0x264 */ UnkEffect* unk_0x264;
    /* 0x268 */ UnkEffect* unk_0x268;
} UnkActor_8032722C;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541C28;
extern const f32 lbl_80541C2C;
extern const f32 lbl_80541C30; /* 1.0f */
extern const f32 lbl_80541C48;
extern const f32 lbl_80541C4C;
extern const f32 lbl_80541C5C;
extern const f32 lbl_80541C60;
extern const f32 lbl_80541C64;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541C30;
}

void fn_8032722C(UnkActor_8032722C* self) {
    self->unk_0x060 = lbl_80541C5C;
    self->unk_0x064 = lbl_80541C5C;
    self->unk_0x068 = lbl_80541C60;
    self->unk_0x06C = lbl_80541C60;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x108 = 8;
    self->unk_0x250 = 0;
    self->unk_0x258.x = lbl_80541C28;
    self->unk_0x258.y = lbl_80541C28;
    self->unk_0x258.z = lbl_80541C28;
    self->unk_0x03C.x = lbl_80541C28;
    self->unk_0x03C.y = lbl_80541C28;
    self->unk_0x03C.z = lbl_80541C28;
    self->unk_0x234 = 0x400;
    self->unk_0x258.z = lbl_80541C64;
    self->unk_0x23C = 10;
    self->unk_0x240 = (s32)(lbl_80541C48 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 30;
    self->unk_0x248 = lbl_80541C4C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x230 = 0;
    self->unk_0x0B0 = 0x20000;
    self->unk_0x264 = fn_8013CC50(self->mLayer, &self->mPos, 0x183, 0, 0, NULL, NULL, 1, lbl_80541C2C);
    self->unk_0x268 = fn_8013CC50(self->mLayer, &self->mPos, 0x184, 0, 0, NULL, NULL, 1, lbl_80541C2C);
}
