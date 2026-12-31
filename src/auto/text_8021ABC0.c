// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8021ABC0 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ u8 unk_0x4[0x2];
    /* 0x6 */ s16 unk_0x6;
    /* 0x8 */ s16 unk_0x8; /* random, 120 to 300 */
    /* 0xA */ s16 unk_0xA;
    /* 0xC */ u8 unk_0xC;
} UnkStruct_8021ABC0;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053FCB4; /* 0.5f */
extern const f32 lbl_8053FCB8; /* 1.0f */
extern const f32 lbl_8053FCBC; /* 0.9f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053FCB8;
}

void fn_8021ABC0(UnkStruct_8021ABC0* self) {
    if (self->unk_0xC == 0) {
        if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053FCBC) {
            self->unk_0x0 = 1;
            self->unk_0x8 = fn_801CD664(181) + 120;
            if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053FCB4) {
                self->unk_0xA = -0x180;
            } else {
                self->unk_0xA = 0x180;
            }
        } else {
            self->unk_0x0 = 0;
            self->unk_0x8 = fn_801CD664(181) + 120;
            self->unk_0xA = 0;
        }
    } else {
        self->unk_0x6 = 0;
    }
}
