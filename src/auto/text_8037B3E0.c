// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8037B3E0 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0xC];
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_8037B3E0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80543050; /* 50.0f */
extern const f32 lbl_80543054; /* 1.0f */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80543054;
}

void fn_8037B3E0(UnkStruct_8037B3E0* self) {
    if (self->unk_0x248 < 3) {
        if (self->unk_0x234 == 10) {
            self->unk_0x238 = 1;
        } else if (self->unk_0x234 <= 0) {
            self->unk_0x234 = (s32)(lbl_80543050 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 40;
            self->unk_0x238 = 0;
        }
    } else {
        self->unk_0x234 = 0;
        self->unk_0x238 = 0;
    }
}
