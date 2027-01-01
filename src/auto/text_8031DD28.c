// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPosition;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094; /* type, from the parameters */
    /* 0x096 */ u8 unk_0x096[0x98 - 0x96];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xB8 - 0xB4];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x108 - 0xBC];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x194 - 0x10C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u16 unk_0x274;
    /* 0x276 */ u16 unk_0x276;
    /* 0x278 */ u8 unk_0x278;
    /* 0x279 */ u8 unk_0x279[0x27C - 0x279];
    /* 0x27C */ Vec3f unk_0x27C;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ f32 unk_0x294;
    /* 0x298 */ f32 unk_0x298;
    /* 0x29C */ f32 unk_0x29C;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_805419B8; /* 0.0f */
extern const f32 lbl_805419BC; /* 1.0f */
extern const f32 lbl_80541A10;
extern const f32 lbl_80541A14;
extern const f32 lbl_80541A18;
extern const f32 lbl_80541A1C;

void fn_801F3668(UnkActor* self);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_805419BC;
}

void fn_8031DD28(UnkActor* self) {
    self->unk_0x268 = self->mParams & 3;
    self->unk_0x094 = (self->mParams >> 16) & 0xFF;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x274 = 0;
    self->unk_0x276 = self->unk_0x274;
    self->unk_0x108 = 10000;
    self->unk_0x264 = -1;
    self->unk_0x098 = 0;
    self->unk_0x288 = self->mPosition.x;
    self->unk_0x28C = self->mPosition.y;
    self->unk_0x290 = self->mPosition.z;
    self->unk_0x260 = 100;
    self->unk_0x238 = lbl_805419BC;
    self->unk_0x23C = lbl_805419B8;
    self->unk_0x278 = 0;
    self->unk_0x270 = self->unk_0x004;
    self->unk_0x234 = lbl_80541A10;
    self->unk_0x25C = lbl_80541A14 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x0B0 = 0x2000A;
    self->unk_0x294 = self->unk_0x298 = self->unk_0x29C = lbl_805419B8;
    self->unk_0x26C = 0;

    switch (self->unk_0x094) {
        case 0:
            self->unk_0x268 = self->mParams & 3;
            self->mState = 0;
            self->unk_0x278 = 1;
            break;
        case 1:
            self->unk_0x268 = self->mParams & 3;
            self->mState = 4;
            break;
        case 2:
            self->mState = 8;
            break;
    }

    self->unk_0x27C.x = lbl_805419B8;
    self->unk_0x27C.y = lbl_805419B8;
    self->unk_0x27C.z = lbl_805419B8;
    self->mVelocity.x = lbl_805419B8;
    self->mVelocity.y = lbl_805419B8;
    self->mVelocity.z = lbl_805419B8;
    self->unk_0x0B8 = 1;
    self->unk_0x080 = lbl_80541A18;
    self->unk_0x084 = lbl_80541A18;
    self->unk_0x088 = lbl_80541A1C;
    self->unk_0x08C = lbl_80541A1C;
    self->unk_0x060 = lbl_80541A18;
    self->unk_0x064 = lbl_80541A18;
    self->unk_0x068 = lbl_80541A1C;
    self->unk_0x06C = lbl_80541A1C;
    if (lbl_8053AAF8->unk_0x7F == 0) {
        fn_801F3668(self);
    } else {
        self->unk_0x194 = 1;
    }
}
