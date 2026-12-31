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

static inline void copyRect(Rect* dst, const Rect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

void fn_8020D8C0(RectList* list, const Rect* rect, s32 arg2, s32 arg3) {
    if (list->count >= 80) {
        return;
    }
    if (rect->right - rect->left > lbl_8053FA18 && rect->bottom - rect->top > lbl_8053FA18) {
        setRect(&list->entries[list->count].rect, rect->left, rect->top, rect->right, rect->bottom);
        list->entries[list->count].unk_0x10 = arg2;
        list->entries[list->count].unk_0x14 = arg3;
        list->count++;
    }
}
