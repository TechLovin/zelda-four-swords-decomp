// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class and member names follow JSystem (inferred) */
struct UnkBox2f {
    f32 getWidth() const { return x2 - x1; }
    f32 getHeight() const { return y2 - y1; }

    /* 0x00 */ f32 x1;
    /* 0x04 */ f32 y1;
    /* 0x08 */ f32 x2;
    /* 0x0C */ f32 y2;
};

enum J2DRotateAxis {
    ROTATE_X = 'x',
    ROTATE_Y = 'y',
    ROTATE_Z = 'z'
};

class J2DPane {
public:
    f32 getWidth() const { return mBounds.getWidth(); }
    f32 getHeight() const { return mBounds.getHeight(); }

    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkBox2f mBounds;
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
};

struct UnkStruct_80435E20 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ UnkPaneAnm* unk_0x0C[2];
    /* 0x14 */ u8 unk_0x14[0x40 - 0x14];
    /* 0x40 */ f32 mOffsetX; /* the second pane uses -mOffsetX */
    /* 0x44 */ f32 mOffsetY;
    /* 0x48 */ u8 unk_0x48[0x5E - 0x48];
    /* 0x5E */ s16 mShakeTimer;
    /* 0x60 */ s16 mMoveFrame; /* frame of the bounce: negative moves the first pane, positive the second */
    /* 0x62 */ s16 mAngle[2];
    /* 0x66 */ s16 mShakeAngle;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80543BC8; /* 0.5f */
extern const f32 lbl_80543BDC; /* 11.0f */
extern const f32 lbl_80543BE0; /* 1.0f */
extern const f32 lbl_80543BE4; /* -5.0f */
extern const f32 lbl_80543BE8; /* 25.0f */
extern const f32 lbl_80543BEC; /* 5.0f */

void fn_80096094(J2DPane* self, f32 offsetX, f32 offsetY, J2DRotateAxis axis, f32 angle); /* J2DPane::rotate */
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80543BE0;
}

/* rotates a pane around its center */
static inline void rotatePane(J2DPane* pane, f32 angle) {
    fn_80096094(pane, lbl_80543BC8 * pane->getWidth(), lbl_80543BC8 * pane->getHeight(), ROTATE_Z, angle);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80435E20(UnkStruct_80435E20* self) {
    if (self->mMoveFrame == 0) {
        if (--self->mShakeTimer <= 0) {
            self->mShakeTimer = (s32)(lbl_80543BDC * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 10;
            if (self->mShakeAngle == -6) {
                self->mShakeAngle = 6;
            } else {
                self->mShakeAngle = -6;
            }
            rotatePane(self->unk_0x0C[0]->mPane, self->mAngle[0] + self->mShakeAngle);
            rotatePane(self->unk_0x0C[1]->mPane, self->mAngle[1] + self->mShakeAngle);
        }
    } else {
        if (self->mMoveFrame == 1 || self->mMoveFrame == -1) {
            self->mShakeAngle = 0;
            rotatePane(self->unk_0x0C[0]->mPane, self->mAngle[0] + self->mShakeAngle);
            rotatePane(self->unk_0x0C[1]->mPane, self->mAngle[1] + self->mShakeAngle);
        }

        s32 frame = self->mMoveFrame;
        if (self->mMoveFrame < 0) {
            if (self->mMoveFrame > -5) {
                frame = -self->mMoveFrame;
            } else {
                frame = self->mMoveFrame + 10;
                if (self->mMoveFrame == -10) {
                    self->mMoveFrame = 0;
                }
            }
            fn_80402E08(self->unk_0x0C[0], self->mOffsetX + lbl_80543BE4 * (f32)(frame * frame) / lbl_80543BE8,
                        self->mOffsetY);
            fn_80402E08(self->unk_0x0C[1], -self->mOffsetX, self->mOffsetY);
            if (self->mMoveFrame != 0) {
                self->mMoveFrame--;
            }
        } else if (self->mMoveFrame > 0) {
            if (self->mMoveFrame < 5) {
                frame = self->mMoveFrame;
            } else {
                frame = 10 - self->mMoveFrame;
                if (self->mMoveFrame == 10) {
                    self->mMoveFrame = 0;
                }
            }
            fn_80402E08(self->unk_0x0C[0], self->mOffsetX, self->mOffsetY);
            fn_80402E08(self->unk_0x0C[1], -self->mOffsetX + lbl_80543BEC * (f32)(frame * frame) / lbl_80543BE8,
                        self->mOffsetY);
            if (self->mMoveFrame != 0) {
                self->mMoveFrame++;
            }
        }
    }
}
#pragma cplusplus reset
