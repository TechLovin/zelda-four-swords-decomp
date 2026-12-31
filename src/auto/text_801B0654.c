// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_801B0654 {
    /* 0x000 */ u8 unk_0x000[0x98];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x09C[0x14];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x54];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x124];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x4];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x4];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x8];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
} UnkStruct_801B0654;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053E888; /* 1.0f */
extern const f32 lbl_8053E8BC;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053E888;
}

void fn_801B0654(UnkStruct_801B0654* self) {
    if (self->unk_0x254 != self->unk_0x108) {
        self->unk_0x254 = self->unk_0x108;
        if (self->unk_0x258 > 0) {
            self->unk_0x258--;
        }
        if (self->unk_0x258 <= 0) {
            self->unk_0xB0 = 0;
        }
        self->unk_0x234 = 0;
        self->unk_0x244 = 0;
        self->unk_0x250 = self->unk_0x98 + 0x10;
        self->unk_0x23C = (s32)(lbl_8053E8BC * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 60;
        self->unk_0x230 = 0;
    }
}
