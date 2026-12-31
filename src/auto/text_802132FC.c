// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim {
    /* 0x00 */ s16** unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20;
} UnkAnim;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x54];
    /* 0x054 */ f32 mScaleX;
    /* 0x058 */ f32 mScaleY;
    /* 0x05C */ u8 unk_0x5C[0x60 - 0x5C];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x70[0xB0 - 0x70];
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x230 - 0xB4];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x270 - 0x24C];
    /* 0x270 */ UnkAnim mAnim;
} UnkActor;

extern const f32 lbl_8053FB48; /* 1.0f */
extern const f32 lbl_8053FB54; /* 0.0f */
extern const f32 lbl_8053FB58; /* -1.0f */
extern const f32 lbl_8053FB5C; /* 8.0f */
extern const f32 lbl_8053FB60; /* -8.0f */

void fn_801CE4BC(UnkActor* self);
u8 fn_801D217C(UnkAnim* anim);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_802132FC(UnkActor* self) {
    if (self->mState == 4 && self->mAnim.unk_0x8 == 1 && fn_801D217C(&self->mAnim)) {
        fn_801F0E34(self, 0x50035, 0);
    }
    fn_801CE4BC(self);

    switch (self->mState) {
        case 3:
        case 6:
            switch (self->mAnim.unk_0x10) {
                case 0:
                    UnkRect_set(&self->mRect, lbl_8053FB48, lbl_8053FB48, lbl_8053FB58, lbl_8053FB58);
                    break;
                default:
                    UnkRect_set(&self->mRect, lbl_8053FB60 * self->mScaleX, lbl_8053FB60 * self->mScaleY,
                                lbl_8053FB5C * self->mScaleX, lbl_8053FB5C * self->mScaleY);
                    break;
            }
            if (self->mState == 0) {
                self->unk_0xB0 = 0;
            } else if (self->mRect.right - self->mRect.left > lbl_8053FB54 &&
                       self->mRect.bottom - self->mRect.top > lbl_8053FB54) {
                if (self->unk_0x230 & 0x2000) {
                    self->unk_0xB0 = 0x40004;
                } else {
                    self->unk_0xB0 = 0x11101;
                }
            } else if (self->unk_0x230 & 0x2000) {
                self->unk_0xB0 = 0;
            } else {
                self->unk_0xB0 = 0x1000;
            }
            break;
    }
}
