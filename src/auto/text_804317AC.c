// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x22];
    /* 0x22 */ s16 mFrame;
} UnkPane;

/* See fn_80431900, which opens it. */
typedef struct UnkSelectWindow {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ UnkPane* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0xD8];
    /* 0xE8 */ s16 unk_0xE8;
    /* 0xEA */ u8 unk_0xEA;
    /* 0xEB */ u8 unk_0xEB;
    /* 0xEC */ u8 unk_0xEC;
} UnkSelectWindow;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_80402E08(UnkPane* self, f32 x, f32 y);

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

BOOL fn_804317AC(UnkSelectWindow* self) {
    if (self->unk_0xEC != 0) {
        self->unk_0xE8++;
        if (self->unk_0xE8 < 10) {
            s32 remaining = 10 - self->unk_0xE8;

            fn_80402E08(self->unk_0x0C, 0.0f, -500.0f * (f32)(remaining * remaining) / 100.0f + 20.0f);
        } else {
            s32 remaining = 13 - self->unk_0xE8;

            fn_80402E08(self->unk_0x0C, 0.0f, 20.0f * (f32)(remaining * remaining) / 9.0f);
            if (self->unk_0xE8 >= 13) {
                self->unk_0xE8 = (s32)(11.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 10;
                self->unk_0x0C->mFrame = 0;
                return TRUE;
            }
        }
    }
    return FALSE;
}
