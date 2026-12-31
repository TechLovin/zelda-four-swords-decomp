// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80172530 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x048[0x18];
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
    /* 0x094 */ u8 unk_0x094[0x1C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x17C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
} UnkStruct_80172530;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053DA90; /* 1.0f */
extern const f32 lbl_8053DA94;
extern const f32 lbl_8053DAA0;
extern const f32 lbl_8053DAAC;
extern const f32 lbl_8053DAB0;
extern const f32 lbl_8053DAB4;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053DA90;
}

void fn_80172530(UnkStruct_80172530* self) {
    self->unk_0x90 &= 0xFF;
    self->unk_0x60 = lbl_8053DAAC;
    self->unk_0x64 = lbl_8053DAAC;
    self->unk_0x68 = lbl_8053DAB0;
    self->unk_0x6C = lbl_8053DAB0;
    self->unk_0x80 = lbl_8053DAAC;
    self->unk_0x84 = lbl_8053DAAC;
    self->unk_0x88 = lbl_8053DAB0;
    self->unk_0x8C = lbl_8053DAB0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = lbl_8053DA94;
    self->unk_0x254 = lbl_8053DA94;
    self->unk_0x258 = lbl_8053DA94;
    self->unk_0x3C = lbl_8053DA94;
    self->unk_0x40 = lbl_8053DA94;
    self->unk_0x44 = lbl_8053DA94;
    self->unk_0xB0 = 0x11101;
    self->unk_0x240 = lbl_8053DAB4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x238 = (s32)(lbl_8053DAA0 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 10;
    if (self->unk_0x90 == 1) {
        self->unk_0xB0 = 0;
    }
    self->unk_0x230 = 0;
}
