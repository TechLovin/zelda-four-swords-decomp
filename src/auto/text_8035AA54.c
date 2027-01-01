// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Same actor as in text_8035A860.c
typedef struct UnkActor_8035A860 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s16 mAngle;
    /* 0x232 */ u8 unk_0x232[0x238 - 0x232];
    /* 0x238 */ s16 mAngleSpeed;
    /* 0x23A */ s16 mAngleAccel;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ f32 unk_0x240; /* push of the players this frame */
    /* 0x244 */ u8 unk_0x244[0x246 - 0x244];
    /* 0x246 */ s8 unk_0x246[4]; /* one per player */
    /* 0x24A */ u8 unk_0x24A[0x250 - 0x24A];
    /* 0x250 */ s32 unk_0x250;
} UnkActor_8035A860;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8054286C; /* 0.0f */
extern const f32 lbl_8054287C; /* 0.1f */
extern const f32 lbl_80542898; /* 10.0f */
extern const f32 lbl_8054289C; /* 1500.0f */
extern const f32 lbl_805428A0; /* -1500.0f */
extern const f32 lbl_805428A4; /* -10.0f */
extern const f32 lbl_805428A8; /* 0.01f */
extern const f32 lbl_805428AC; /* 15.0f */
extern const f32 lbl_805428C8; /* 33.0f */

s32 fn_8022CAF8(s32 player); /* mode of a player */

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline u8 isTouchedByAll(const UnkActor_8035A860* self) {
    u8 result = FALSE;

    if (self->unk_0x246[0] && self->unk_0x246[1] && self->unk_0x246[2] && self->unk_0x246[3]) {
        result = TRUE;
    }
    return result;
}

/* returns whether the push is to be cleared */
static inline BOOL updateAngleAccel(UnkActor_8035A860* self) {
    u8 balanced = FALSE;
    BOOL resetPush = FALSE;
    u8 stop;

    if (isTouchedByAll(self) && fabsf(self->unk_0x240) < 33.0f) {
        balanced = TRUE;
    }
    stop = balanced;
    if (lbl_8053AAF8->unk_0x7E == 0) {
        stop = balanced & (fn_8022CAF8(0) == 1);
    }
    if (0.0f != self->unk_0x240) {
        if (stop || self->unk_0x250 > 0) {
            if (lbl_8053AAF8->unk_0x7E == 0) {
                if (self->unk_0x240 > 0.0f) {
                    self->unk_0x240 = -1500.0f;
                } else {
                    self->unk_0x240 = 1500.0f;
                }
            } else {
                if (self->unk_0x240 > 0.0f) {
                    self->unk_0x240 = -10.0f;
                } else {
                    self->unk_0x240 = 10.0f;
                }
            }
            resetPush = TRUE;
        } else {
            if (lbl_8053AAF8->unk_0x7E == 0) {
                if (self->unk_0x240 > 0.0f) {
                    self->unk_0x240 = 1500.0f;
                } else {
                    self->unk_0x240 = -1500.0f;
                }
            } else {
                if (self->unk_0x240 > 0.0f) {
                    self->unk_0x240 = 10.0f;
                } else {
                    self->unk_0x240 = -10.0f;
                }
            }
        }
        self->mAngleAccel = self->unk_0x240;
    } else {
        self->mAngleAccel = (-(0.1f * self->mAngleSpeed) - 0.01f * self->mAngle) / 15.0f;
    }
    return resetPush;
}

void fn_8035AA54(UnkActor_8035A860* self) {
    u8 balanced = FALSE;
    BOOL resetPush = FALSE;
    u8 stop;

    if (isBalanced(self)) {
        balanced = TRUE;
    }
    stop = balanced;
    if (lbl_8053AAF8->unk_0x7E == 0) {
        stop = balanced & (fn_8022CAF8(0) == 1);
    }
    if (0.0f != self->unk_0x240) {
        if (stop || self->unk_0x250 > 0) {
            if (lbl_8053AAF8->unk_0x7E == 0) {
                if (self->unk_0x240 > 0.0f) {
                    self->unk_0x240 = -1500.0f;
                } else {
                    self->unk_0x240 = 1500.0f;
                }
            } else {
                if (self->unk_0x240 > 0.0f) {
                    self->unk_0x240 = -10.0f;
                } else {
                    self->unk_0x240 = 10.0f;
                }
            }
            resetPush = TRUE;
        } else {
            if (lbl_8053AAF8->unk_0x7E == 0) {
                if (self->unk_0x240 > 0.0f) {
                    self->unk_0x240 = 1500.0f;
                } else {
                    self->unk_0x240 = -1500.0f;
                }
            } else {
                if (self->unk_0x240 > 0.0f) {
                    self->unk_0x240 = 10.0f;
                } else {
                    self->unk_0x240 = -10.0f;
                }
            }
        }
        self->mAngleAccel = self->unk_0x240;
    } else {
        self->mAngleAccel = (-(0.1f * self->mAngleSpeed) - 0.01f * self->mAngle) / 15.0f;
    }
    self->mAngleSpeed += self->mAngleAccel;
    if (resetPush) {
        self->unk_0x240 = 0.0f;
    }
}
