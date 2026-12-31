// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801DC2D4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ f32 unk_0x00C[3]; /* position */
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ void* unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x280 - 0x19C];
    /* 0x280 */ s32 unk_0x280;
} UnkObject_801DC2D4;

extern const f32 lbl_8053F340; /* 1.0f */
extern u8 lbl_80469AE4[];

u8 fn_801CD2F8(s32 index);
void fn_80307AC8(void* arg0, s32 arg1, f32* arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_801F02BC(UnkObject_801DC2D4* self, void* arg1, s32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7,
                 s32 arg8);

void fn_801DC2D4(UnkObject_801DC2D4* self) {
    if (fn_801CD2F8(self->unk_0x004)) {
        fn_80307AC8(self->unk_0x198, self->unk_0x004, self->unk_0x00C, self->unk_0x280 + 0xE3, 0, 0, -1);
    } else {
        fn_801F02BC(self, lbl_80469AE4, self->unk_0x280 + 0xE3, lbl_8053F340, lbl_8053F340, 0, -1, 0, 0);
    }
}
