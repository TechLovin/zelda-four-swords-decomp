// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect;

typedef struct RectEntry {
    /* 0x00 */ Rect rect;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 mActorId;
} RectEntry;

typedef struct RectList {
    /* 0x0 */ s32 count;
    /* 0x4 */ RectEntry entries[80];
} RectList;

typedef struct UnkActor_8020D7D0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x80 - 0x14];
    /* 0x080 */ Rect unk_0x080;
    /* 0x090 */ u8 unk_0x090[0x11C - 0x90];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_8020D7D0;

extern const f32 lbl_8053FA18; /* 0.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

static inline void setRect(Rect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void addRect(RectList* list, f32 left, f32 top, f32 right, f32 bottom, s32 arg5, s32 id) {
    if (list->count >= 80) {
        return;
    }
    if (right - left > lbl_8053FA18 && bottom - top > lbl_8053FA18) {
        setRect(&list->entries[list->count].rect, left, top, right, bottom);
        list->entries[list->count].unk_0x10 = arg5;
        list->entries[list->count].mActorId = id;
        list->count++;
    }
}

#pragma exceptions on
void fn_8020D7D0(RectList* list, s32 id) {
    UnkActor_8020D7D0* actor = fn_801F666C(fn_801F856C(), id);

    if (actor != NULL && actor->unk_0x11C != 0) {
        f32 left = actor->unk_0x080.left;
        f32 top = actor->unk_0x080.top;
        f32 right = actor->unk_0x080.right;
        f32 bottom = actor->unk_0x080.bottom;

        left += actor->mPosX;
        top += actor->mPosY;
        right += actor->mPosX;
        bottom += actor->mPosY;
        addRect(list, left, top, right, bottom, actor->unk_0x004, id);
    }
}
#pragma exceptions reset
