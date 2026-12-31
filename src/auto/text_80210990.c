/* Functions from 0x80210990 to 0x80210A6C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkRect {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 right;
    /* 0x0C */ f32 bottom;
} UnkRect;

typedef struct UnkActor {
    /* 0x00 */ u8 pad_0x00[0x54];
    /* 0x54 */ f32 mScaleX;
    /* 0x58 */ f32 mScaleY;
} UnkActor;

extern const f32 lbl_8053FAD8; /* 8.0f */
extern const f32 lbl_8053FADC; /* 16.0f */
extern const f32 lbl_8053FAE0; /* -16.0f */
extern const f32 lbl_8053FAE4; /* -24.0f */

void fn_80210990(UnkActor* self, s32 direction, UnkRect* rect) {
    f32 right = lbl_8053FADC;
    f32 bottom = lbl_8053FAD8;
    f32 scaleY = self->mScaleY;
    f32 scaleX = self->mScaleX;

    rect->left = lbl_8053FAE0 * scaleX;
    rect->top = lbl_8053FAE4 * scaleY;
    rect->right = right * scaleX;
    rect->bottom = bottom * scaleY;

    switch (direction) {
    case 0:
        rect->right -= lbl_8053FAD8 * scaleX;
        break;
    case 1:
        rect->left += lbl_8053FAD8 * scaleX;
        break;
    case 2:
        rect->bottom -= lbl_8053FAD8 * scaleY;
        break;
    case 3:
        rect->top += lbl_8053FAD8 * scaleY;
        break;
    }
}

void fn_80210A30(UnkActor* self, UnkRect* rect) {
    f32 scaleY = self->mScaleY;
    f32 scaleX = self->mScaleX;
    f32 bottom = lbl_8053FAD8;
    f32 right = lbl_8053FADC;

    rect->left = lbl_8053FAE0 * scaleX;
    rect->top = lbl_8053FAE4 * scaleY;
    rect->right = right * scaleX;
    rect->bottom = bottom * scaleY;
}

