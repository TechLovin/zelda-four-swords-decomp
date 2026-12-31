// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801022D8 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235;
    /* 0x236 */ u8 unk_0x236[0x238 - 0x236];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ s32 mTimer; /* in frames */
} UnkObject_801022D8;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern const f32 lbl_8053C1A8;
extern const f32 lbl_8053C1AC;
extern const f32 lbl_8053C1B0;
extern const f32 lbl_8053C1B4;
extern const char lbl_80463BB8[]; /* "enemy_gc_sob.bin" */
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

void fn_801F02BC(UnkObject_801022D8* self, const char* arg1, s32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6,
                 s32 arg7, s32 arg8);
BOOL fn_8043CB24(UnkClass_8053AED0* self, s32 value, f32 x, f32 y, f32 scale, u8 arg5, u8 arg6, u8 digits, u8 arg8);

void fn_801022D8(UnkObject_801022D8* self) {
    s32 index = self->unk_0x238;
    s32 offset = self->unk_0x235 * 2;

    index = offset + index;
    fn_801F02BC(self, lbl_80463BB8, index + 0x311, lbl_8053C1A8, lbl_8053C1A8, 0, 0, 0, 0);
    if (self->mState == 4 || self->mState == 5 || self->mState == 6) {
        fn_8043CB24(lbl_8053AED0, self->mTimer / 60, lbl_8053C1AC, lbl_8053C1B0, lbl_8053C1B4, 255, 0, 2, 1);
    }
}
