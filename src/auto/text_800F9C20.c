// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkOffset {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} UnkOffset;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams; /* bits 16-23: index, bits 24-31: type */
    /* 0x094 */ s16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 mPlayer; /* random player, -1: none */
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s16 unk_0x244;
    /* 0x246 */ u8 unk_0x246;
    /* 0x247 */ u8 mIndex;
    /* 0x248 */ u8 mType;
    /* 0x249 */ u8 unk_0x249;
    /* 0x24A */ u8 unk_0x24A[0x24C - 0x24A];
    /* 0x24C */ u16 mDelay;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

extern const UnkOffset lbl_80463800[48];
extern const UnkOffset lbl_804638C0[];

extern const f32 lbl_8053BFA0; /* 3.0f */
extern const f32 lbl_8053BFA8;
extern const f32 lbl_8053BFAC;
extern const f32 lbl_8053BFCC; /* 1.0f */
extern const f32 lbl_8053C02C;
extern const f32 lbl_8053C030;
extern const f32 lbl_8053C034;

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053BFCC;
}

void fn_800F9C20(UnkActor* self) {
    s32 delay;
    s32 i;
    f32 players;

    self->unk_0x070 = lbl_8053C02C;
    self->unk_0x074 = lbl_8053C030;
    self->unk_0x078 = lbl_8053C034;
    self->unk_0x07C = lbl_8053BFA8;
    self->unk_0x108 = 4;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x246 = 0;
    self->unk_0x244 = 0;
    self->unk_0x249 = 0;
    self->mIndex = self->mParams >> 16;
    self->mType = self->mParams >> 24;

    if (self->mType == 2) {
        self->unk_0x080 = lbl_8053C02C;
        self->unk_0x084 = lbl_8053C030;
        self->unk_0x088 = lbl_8053C034;
        self->unk_0x08C = lbl_8053BFA8;
        self->unk_0x060 = lbl_8053C02C;
        self->unk_0x064 = lbl_8053C030;
        self->unk_0x068 = lbl_8053C034;
        self->unk_0x06C = lbl_8053BFA8;
        self->mPosX += lbl_804638C0[self->mIndex].x;
        self->mPosY += lbl_804638C0[self->mIndex].y;
        self->unk_0x0B0 = 0x40004;
        return;
    }

    if (self->mIndex < 48) {
        self->mPosX += lbl_80463800[self->mIndex].x;
        self->mPosY += lbl_80463800[self->mIndex].y;
    } else {
        self->mPosX += lbl_80463800[0].x;
        self->mPosY += lbl_80463800[0].y;
    }
    self->mPosZ = lbl_8053BFAC;

    self->mDelay = 0;
    for (i = 0; i < self->mIndex; i++) {
        delay = 10;
        if (self->mIndex < 30) {
            delay = 40 - self->mIndex;
        }
        self->mDelay += delay;
    }

    players = fn_80138A30(lbl_8053AAF8);
    if (lbl_8053BFCC == players) {
        self->mPlayer = -1;
        self->unk_0x094 = 0;
        return;
    }

    self->mPlayer = players * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x094 = self->mPlayer + 1;
    if ((s32)(lbl_8053BFA0 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) < 1) {
        self->mPlayer = -1;
        self->unk_0x094 = 0;
    }
}
