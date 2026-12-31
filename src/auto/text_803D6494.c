// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8053AD78 {
    /* 0x00 */ u8 unk_0x00[0xE4];
    /* 0xE4 */ u8 unk_0xE4;
} UnkStruct_8053AD78;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x64];
    /* 0x064 */ s32 unk_0x064;
    /* 0x068 */ u8 unk_0x068[0xD8];
    /* 0x140 */ s32 unk_0x140[4];
    /* 0x150 */ u8 unk_0x150[0xF3];
    /* 0x243 */ u8 unk_0x243; // one bit per player
    /* 0x244 */ u8 unk_0x244[0x110];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_803D6494 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x117];
    /* 0x234 */ s32 unk_0x234; // player index, -1: none
} UnkStruct_803D6494;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AD30;
extern UnkStruct_8053AD78* lbl_8053AD78;
extern void* lbl_8053AF80;
extern const f32 lbl_80543520; /* 3.0f */
extern const f32 lbl_80543524; /* 1.0f */

void fn_801367E0(UnkStruct_8053AAF8* self, s32 arg1);
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
void fn_80458880(void* self, u32 arg1, s8 arg2);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80543524;
}

static inline void requestUnk7F8(s32 value) {
    UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;

    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x7F6 = 0;
    }
}

void fn_803D6494(UnkStruct_803D6494* self) {
    s32 player = self->unk_0x234;

    if (player != -1) {
        requestUnk7F8(player);
    } else {
        requestUnk7F8(-1);
    }

    if (fn_80309C4C(lbl_8053AD30, 0x1100, -1)) {
        fn_801367E0(lbl_8053AAF8, 10);
        if (self->unk_0x234 != -1) {
            lbl_80529DEC.unk_0x140[self->unk_0x234]++;
            lbl_80529DEC.unk_0x243 = 0;
            lbl_80529DEC.unk_0x064 = self->unk_0x234;
            lbl_80529DEC.unk_0x243 = 1 << self->unk_0x234;
        } else {
            s32 index = lbl_80543520 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
            if (index >= 3) {
                index = 2;
            }
            lbl_80529DEC.unk_0x064 = index;
        }
        lbl_8053AD78->unk_0xE4 = 0;
        fn_80458880(lbl_8053AF80, 11, -1);
        self->unk_0x11C = 0;
    }
}
