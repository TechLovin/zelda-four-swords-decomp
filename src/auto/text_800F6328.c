// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor_800F6328 {
    /* 0x000 */ u8 unk_0x000[0x14];
    /* 0x014 */ f32 unk_0x014;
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
    /* 0x090 */ s32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ u8 mType;
    /* 0x231 */ u8 unk_0x231;
    /* 0x232 */ s8 unk_0x232;
    /* 0x233 */ u8 unk_0x233[0x238 - 0x233];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ Vec3f unk_0x254;
} UnkActor_800F6328;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053BE8C; /* 1.0f */
extern const f32 lbl_8053BE94;
extern const f32 lbl_8053BEA0;
extern const f32 lbl_8053BED0;
extern const f32 lbl_8053BED4;
extern const f32 lbl_8053BF18; /* -16.0f */
extern const f32 lbl_8053BF1C;
extern const f32 lbl_8053BF20;
extern const f32 lbl_8053BF24;
extern const f32 lbl_8053BF28;
extern const f32 lbl_8053BF2C;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053BE8C;
}

void fn_800F6328(UnkActor_800F6328* self) {
    self->unk_0x23C = 0;
    self->unk_0x231 = 0;
    self->unk_0x238 = 0;
    self->unk_0x240 = 0;
    self->unk_0x232 = -1;
    self->unk_0x254.x = lbl_8053BE94;
    self->unk_0x254.y = lbl_8053BE94;
    self->unk_0x254.z = lbl_8053BE94;
    self->mType = self->mParams;
    self->unk_0x250 = 0;
    self->unk_0x24C = 0;
    self->unk_0x248 = 0;
    self->unk_0x244 = 0;

    switch (self->mType) {
    case 0:
    case 4:
        self->unk_0x060 = lbl_8053BF18;
        self->unk_0x064 = lbl_8053BF18;
        self->unk_0x068 = lbl_8053BED4;
        self->unk_0x06C = lbl_8053BED4;
        self->unk_0x080 = lbl_8053BF18;
        self->unk_0x084 = lbl_8053BF18;
        self->unk_0x088 = lbl_8053BED4;
        self->unk_0x08C = lbl_8053BED4;
        self->mVelocity.x = lbl_8053BE94;
        self->mVelocity.y = lbl_8053BED0 + UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        self->mVelocity.z = lbl_8053BE8C;
        break;
    case 1:
        self->unk_0x060 = lbl_8053BF1C;
        self->unk_0x064 = lbl_8053BF1C;
        self->unk_0x068 = lbl_8053BEA0;
        self->unk_0x06C = lbl_8053BEA0;
        self->unk_0x080 = lbl_8053BF1C;
        self->unk_0x084 = lbl_8053BF1C;
        self->unk_0x088 = lbl_8053BEA0;
        self->unk_0x08C = lbl_8053BEA0;
        break;
    case 2:
        self->unk_0x060 = lbl_8053BF20;
        self->unk_0x064 = lbl_8053BF20;
        self->unk_0x068 = lbl_8053BF24;
        self->unk_0x06C = lbl_8053BF24;
        self->unk_0x080 = lbl_8053BF20;
        self->unk_0x084 = lbl_8053BF20;
        self->unk_0x088 = lbl_8053BF24;
        self->unk_0x08C = lbl_8053BF24;
        self->unk_0x014 = lbl_8053BE8C;
        break;
    case 3:
        self->unk_0x060 = lbl_8053BF18;
        self->unk_0x064 = lbl_8053BF18;
        self->unk_0x068 = lbl_8053BED4;
        self->unk_0x06C = lbl_8053BED4;
        self->unk_0x080 = lbl_8053BF18;
        self->unk_0x084 = lbl_8053BF18;
        self->unk_0x088 = lbl_8053BED4;
        self->unk_0x08C = lbl_8053BED4;
        self->mVelocity.x = lbl_8053BE94;
        self->mVelocity.y = lbl_8053BE94;
        self->mVelocity.z = lbl_8053BE94;
        break;
    case 5:
        self->unk_0x060 = lbl_8053BF18;
        self->unk_0x064 = lbl_8053BF18;
        self->unk_0x068 = lbl_8053BED4;
        self->unk_0x06C = lbl_8053BED4;
        self->unk_0x080 = lbl_8053BF18;
        self->unk_0x084 = lbl_8053BF18;
        self->unk_0x088 = lbl_8053BED4;
        self->unk_0x08C = lbl_8053BED4;
        self->unk_0x240 = lbl_8053BF28 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        self->unk_0x244 = 0;
        self->unk_0x248 = 0x300 - (s32)(lbl_8053BF2C * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
        self->mVelocity.x = lbl_8053BE94;
        self->mVelocity.y = lbl_8053BE94;
        self->mVelocity.z = lbl_8053BE94;
        break;
    }
}
