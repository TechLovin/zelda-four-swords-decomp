// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct TBox2f {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} TBox2f; /* size = 0x10 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ TBox2f mHitBox;
    /* 0x070 */ u8 unk_0x070[0x098 - 0x070];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x114 - 0x09C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x248 - 0x118];
    /* 0x248 */ s32 mState;
} UnkActor;

extern const f32 lbl_8053FF08; /* 1.0f */
extern const f32 lbl_8053FF0C; /* -1.0f */
extern const f32 lbl_8053FF10; /* -8.0f */
extern const f32 lbl_8053FF14; /* 8.0f */
extern const f32 lbl_8053FF18; /* 16.0f */
extern const f32 lbl_8053FF1C; /* 0.0f */
extern const f32 lbl_8053FF20; /* -16.0f */

u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3); /* returns a mask of players */
