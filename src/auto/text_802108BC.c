// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ UnkRect rect;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkEntry_8020D60C; // size: 0x18

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; // size: 0x784

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; // size: 0xF0C

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x54 - 0x14];
    /* 0x054 */ f32 mScaleX;
    /* 0x058 */ f32 mScaleY;
    /* 0x05C */ u8 unk_0x05C[0x198 - 0x5C];
    /* 0x198 */ s32 unk_0x198;
} UnkActor;

extern const f32 lbl_8053FAD8; /* 8.0f */
extern const f32 lbl_8053FADC; /* 16.0f */
extern const f32 lbl_8053FAE0; /* -16.0f */
extern const f32 lbl_8053FAE4; /* -24.0f */

void fn_801CE0A4(UnkActor* self, s32 arg1);
UnkStruct_804CB8B0* fn_8020D58C(void);
void fn_8020D8C0(UnkList_8020D60C* list, const UnkRect* rect, s32 arg2, s32 arg3);
void fn_80239914(UnkRect* rect, s32 arg1, s32 arg2);

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_802108BC(UnkActor* self, s32 arg1) {
    UnkRect rect;
    UnkStruct_804CB8B0* manager;
    s32 id;
    s32 layer;

    fn_801CE0A4(self, arg1);
    UnkRect_set(&rect, lbl_8053FAE0 * self->mScaleX, lbl_8053FAE4 * self->mScaleY, lbl_8053FADC * self->mScaleX,
                lbl_8053FAD8 * self->mScaleY);
    rect.left += self->mPosX;
    rect.top += self->mPosY;
    rect.right += self->mPosX;
    rect.bottom += self->mPosY;
    fn_80239914(&rect, self->unk_0x004, self->unk_0x198);
    id = self->unk_0x198;
    layer = self->unk_0x004;
    manager = fn_8020D58C();
    fn_8020D8C0(&manager->mLists[manager->unk_0x0], &rect, layer, id);
}
