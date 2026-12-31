// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801756E4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 unk_0x00C[3]; /* position */
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 unk_0x248; /* timer */
    /* 0x24C */ u8 unk_0x24C[0x258 - 0x24C];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x264 - 0x25C];
    /* 0x264 */ s32 unk_0x264;
} UnkObject_801756E4;

extern const f32 lbl_8053DB50; /* 2.0f */
extern const f32 lbl_8053DB54; /* 1.0f */
extern const char lbl_80466820[]; /* "enemy_both2_sob.bin" */

void fn_801F02BC(UnkObject_801756E4* self, const char* arg1, s32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6,
                 s32 arg7, s32 arg8);
