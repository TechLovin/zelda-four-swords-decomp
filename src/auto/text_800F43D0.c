// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_800F43D0 {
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
    /* 0x094 */ u8 unk_0x094[0x1C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x17C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235;
    /* 0x236 */ u8 unk_0x236[0x2];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
} UnkStruct_800F43D0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053BE60; /* 1.0f */
extern const f32 lbl_8053BE68;
extern const f32 lbl_8053BE74;
extern const f32 lbl_8053BE78;
extern const f32 lbl_8053BE7C;
extern const f32 lbl_8053BE80;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053BE60;
}

void fn_800F43D0(UnkStruct_800F43D0* self) {
    self->unk_0x60 = lbl_8053BE74;
    self->unk_0x64 = lbl_8053BE74;
    self->unk_0x68 = lbl_8053BE78;
    self->unk_0x6C = lbl_8053BE78;
    self->unk_0x80 = lbl_8053BE7C;
    self->unk_0x84 = lbl_8053BE7C;
    self->unk_0x88 = lbl_8053BE80;
    self->unk_0x8C = lbl_8053BE80;
    self->unk_0xB0 = 0x11101;
    self->unk_0x240 = 0;
    self->unk_0x235 = 0;
    self->unk_0x230 = 1;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x234 = 0;
    self->unk_0x244 = (s32)(lbl_8053BE68 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 50;
    self->unk_0x90 &= 1;
}
