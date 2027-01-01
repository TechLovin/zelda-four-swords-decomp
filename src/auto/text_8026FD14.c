// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* same object as in text_80270088.c */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0x117C];
    /* 0x117C */ s32 unk_0x117C[4];   /* frames left per direction: x > 0, x < 0, y < 0, y > 0 */
    /* 0x118C */ s32 unk_0x118C[4];   /* input timers, newest first */
    /* 0x119C */ u8 unk_0x119C[4][4]; /* stick direction history, newest first */
    /* 0x11AC */ u8 pad_0x11AC[0x11C4 - 0x11AC];
    /* 0x11C4 */ s32 unk_0x11C4;
    /* 0x11C8 */ s32 unk_0x11C8; /* frames without stick input, up to 3 */
    /* 0x11CC */ s32 unk_0x11CC;
    /* 0x11D0 */ u8 pad_0x11D0[0x4];
    /* 0x11D4 */ s32 unk_0x11D4;
} UnkPlayer;

extern const f32 lbl_8054028C; /* 0.0f */

f32 fn_80246F28(UnkPlayer* player); /* stick magnitude */
f32 fn_8024712C(UnkPlayer* player); /* stick y */
f32 fn_80247330(UnkPlayer* player); /* stick x */
