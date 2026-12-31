/* Functions from 0x8020D8C0 to 0x8020D950, found by decomp-toolkit. */
#include "common.h"

extern const f32 lbl_8053FA18; /* 0.0f */

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect;

typedef struct RectEntry {
    /* 0x00 */ Rect rect;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} RectEntry;

typedef struct RectList {
    /* 0x0 */ s32 count;
    /* 0x4 */ RectEntry entries[80];
} RectList;

static inline void setRect(Rect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}
