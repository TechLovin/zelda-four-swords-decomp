// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8014F9FC {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x4];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x09C[0x14];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x4];
    /* 0x0B8 */ s32 unk_0xB8;
    /* 0x0BC */ s32 unk_0xBC;
    /* 0x0C0 */ u8 unk_0x0C0[0x170];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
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
    /* 0x26C */ s16 unk_0x26C;
    /* 0x26E */ s16 unk_0x26E;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ f32 unk_0x274;
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
} UnkStruct_8014F9FC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053D1D0; /* 1.0f */
extern const f32 lbl_8053D1D4; /* 0.0f */
extern const f32 lbl_8053D1DC;
extern const f32 lbl_8053D210;
extern const f32 lbl_8053D21C;
extern const f32 lbl_8053D250;
extern const f32 lbl_8053D254;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053D1D0;
}

void fn_8014F9FC(UnkStruct_8014F9FC* self) {
    self->unk_0x60 = lbl_8053D250;
    self->unk_0x64 = lbl_8053D250;
    self->unk_0x68 = lbl_8053D254;
    self->unk_0x6C = lbl_8053D21C;
    self->unk_0x80 = lbl_8053D210;
    self->unk_0x84 = lbl_8053D210;
    self->unk_0x88 = lbl_8053D21C;
    self->unk_0x8C = lbl_8053D21C;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x90 &= 1;
    self->unk_0x264 = 0;
    self->unk_0x268 = -1;
    if (self->unk_0x90 != 1) {
        self->unk_0xB0 = 0x9042012;
    }
    self->unk_0xBC = 3;
    self->unk_0xB8 = 1;
    self->unk_0x98 = 2;
    if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053D1DC) {
        self->unk_0x98 = 3;
    }
    self->unk_0x26C = 0;
    self->unk_0x270 = self->unk_0x274 = self->unk_0x278 = lbl_8053D1D4;
    self->unk_0x27C = self->unk_0x280 = self->unk_0x284 = lbl_8053D1D4;
    self->unk_0x26E = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = -1;
    self->unk_0x230 = 0;
}
