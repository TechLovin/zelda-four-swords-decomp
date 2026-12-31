// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct Rect2f {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect2f;

typedef struct UnkStruct_80143DD8 {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ f32 unk_0x03C;
    /* 0x040 */ u8 unk_0x040[0x20];
    /* 0x060 */ Rect2f unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ Rect2f unk_0x080;
    /* 0x090 */ u8 unk_0x090[0x8];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0x14];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x17C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_80143DD8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053CFA8; /* 1.0f */
extern const f32 lbl_8053CFB0;
extern const f32 lbl_8053CFB8;
extern const f32 lbl_8053CFC4;
extern const f32 lbl_8053CFCC;
extern const f32 lbl_8053CFD0;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - 1.0f;
}

void fn_80143DD8(UnkStruct_80143DD8* self) {
    s32 type;

    self->unk_0x060.left = lbl_8053CFCC;
    self->unk_0x060.top = lbl_8053CFCC;
    self->unk_0x060.right = lbl_8053CFD0;
    self->unk_0x060.bottom = lbl_8053CFD0;
    self->unk_0x080.left = lbl_8053CFCC;
    self->unk_0x080.top = lbl_8053CFCC;
    self->unk_0x080.right = lbl_8053CFD0;
    self->unk_0x080.bottom = lbl_8053CFD0;
    self->unk_0x098 = 0;
    type = lbl_8053CFC4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    switch (type) {
    case 0:
        self->unk_0x03C = lbl_8053CFA8;
        break;
    case 1:
        self->unk_0x03C = lbl_8053CFB0;
        self->unk_0x098 = 1;
        break;
    }
    self->unk_0x234 = 0;
    self->unk_0x238 = lbl_8053CFB8 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x0B0 = 0x11101;
    self->unk_0x230 = 0;
}
