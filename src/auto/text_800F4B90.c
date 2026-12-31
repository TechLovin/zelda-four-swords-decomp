// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_800F4B90 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x19C];
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231[0x3];
    /* 0x234 */ s32 unk_0x234;
} UnkStruct_800F4B90;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053BE8C; /* 1.0f */
extern const f32 lbl_8053BEB0;
extern const f32 lbl_8053BEB4;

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

void fn_800F4B90(UnkStruct_800F4B90* self) {
    self->unk_0x230 = self->unk_0x90;
    if (self->unk_0x230 == 2) {
        self->unk_0x234 = 0;
    } else if (self->unk_0x230 == 4) {
        self->unk_0x234 = lbl_8053BEB0 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    } else {
        self->unk_0x234 = lbl_8053BEB4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    }
}
