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

static inline void setBox(TBox2f* box, f32 x0, f32 y0, f32 x1, f32 y1) {
    box->x0 = x0;
    box->y0 = y0;
    box->x1 = x1;
    box->y1 = y1;
}

static inline void moveBox(TBox2f* box, f32 x, f32 y) {
    box->x0 += x;
    box->y0 += y;
    box->x1 += x;
    box->y1 += y;
}

u8 fn_802233A4(UnkActor* self) {
    u8 result = 0;
    f32 x0 = lbl_8053FF08;
    f32 y0 = x0;
    f32 x1 = lbl_8053FF0C;
    f32 y1 = x1;

    if (self->mState == 5) {
        x0 = lbl_8053FF10;
        y0 = x0;
        x1 = lbl_8053FF14;
        y1 = x1;
        switch (self->mDirection) {
            case 0: {
                f32 y, x;
                x = lbl_8053FF18;
                y = lbl_8053FF1C;
                x0 += x;
                y0 += y;
                x1 += x;
                y1 += y;
                break;
            }
            case 1: {
                f32 y, x;
                x = lbl_8053FF20;
                y = lbl_8053FF1C;
                x0 += x;
                y0 += y;
                x1 += x;
                y1 += y;
                break;
            }
            case 2: {
                f32 y, x;
                x = lbl_8053FF1C;
                y = lbl_8053FF18;
                x0 += x;
                y0 += y;
                x1 += x;
                y1 += y;
                break;
            }
            case 3: {
                f32 y, x;
                x = lbl_8053FF1C;
                y = lbl_8053FF20;
                x0 += x;
                y0 += y;
                x1 += x;
                y1 += y;
                break;
            }
        }
    }

    if (x1 - x0 > lbl_8053FF1C && y1 - y0 > lbl_8053FF1C) {
        f32 savedX0 = self->mHitBox.x0;
        f32 savedY0 = self->mHitBox.y0;
        f32 savedX1 = self->mHitBox.x1;
        f32 savedY1 = self->mHitBox.y1;

        self->mHitBox.x0 = x0;
        self->mHitBox.y0 = y0;
        self->mHitBox.x1 = x1;
        self->mHitBox.y1 = y1;
        result = fn_801F2B7C(self, self->unk_0x114, -1, 1);
        self->mHitBox.x0 = savedX0;
        self->mHitBox.y0 = savedY0;
        self->mHitBox.x1 = savedX1;
        self->mHitBox.y1 = savedY1;
    }
    return result;
}
