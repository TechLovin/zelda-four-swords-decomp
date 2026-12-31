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
