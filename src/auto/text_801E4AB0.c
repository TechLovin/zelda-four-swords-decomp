// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTimer {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ u16 unk_0x04;
    /* 0x06 */ u16 unk_0x06;
    /* 0x08 */ s16 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkTimer;

extern const f32 lbl_8053F568; /* 0.0f */
extern const f32 lbl_8053F56C; /* 1.0f */

void fn_801E4AB0(UnkTimer* timer, u16 arg1, s16 arg2, f32 arg3) {
    if (arg1 != 0) {
        timer->unk_0x00 = lbl_8053F568;
        timer->unk_0x04 = timer->unk_0x06 = arg1;
        timer->unk_0x08 = arg2;
        timer->unk_0x0C = arg3;
        timer->unk_0x10 = timer->unk_0x0C * (lbl_8053F56C / timer->unk_0x06);
    }
}
