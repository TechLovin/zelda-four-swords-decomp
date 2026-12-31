// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; /* size 0x10 */

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; /* size 0x784 */

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; /* size 0xF0C */

typedef struct UnkActor_802F4510 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x80 - 0x14];
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u8 unk_0x090[0x198 - 0x90];
    /* 0x198 */ s32 unk_0x198;
} UnkActor_802F4510;

extern const f32 lbl_805414DC; /* -8.0f */
extern const f32 lbl_805414E0; /* 8.0f */

UnkStruct_804CB8B0* fn_8020D58C(void);
void fn_8020D7D0(UnkList_8020D60C* self, s32 id);
void fn_80239914(UnkRect* rect, s32 arg1, s32 arg2);

static inline void moveRect(UnkRect* rect, f32 x, f32 y) {
    rect->left += x;
    rect->top += y;
    rect->right += x;
    rect->bottom += y;
}

void fn_802F4510(UnkActor_802F4510* self) {
    UnkRect rect;
    UnkStruct_804CB8B0* manager;
    s32 id;

    self->unk_0x080.left = lbl_805414DC;
    self->unk_0x080.top = lbl_805414DC;
    self->unk_0x080.right = lbl_805414E0;
    self->unk_0x080.bottom = lbl_805414E0;
    rect = self->unk_0x080;
    rect.left += self->mPosX;
    rect.top += self->mPosY;
    rect.right += self->mPosX;
    rect.bottom += self->mPosY;
    fn_80239914(&rect, self->unk_0x004, self->unk_0x198);
    id = self->unk_0x198;
    manager = fn_8020D58C();
    fn_8020D7D0(&manager->mLists[manager->unk_0x0], id);
}
