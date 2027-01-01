// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor UnkActor;

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj;

typedef struct GXTlutObj {
    u32 dummy[3];
} GXTlutObj;

typedef struct UnkEntry_801EA75C {
    /* 0x0 */ UnkActor* actor;
    /* 0x4 */ u8 type;
    /* 0x8 */ s32 unk_0x8;
} UnkEntry_801EA75C; /* size 0xC */

typedef struct UnkList_801EA75C {
    /* 0x00 */ UnkEntry_801EA75C entries[8];
    /* 0x60 */ s32 count;
    /* 0x64 */ s32 unk_0x64[4];
    /* 0x74 */ s32 unk_0x74;
} UnkList_801EA75C; /* size 0x78 */

typedef struct UnkStruct_804CA358 {
    /* 0x000 */ UnkList_801EA75C mLists[2];
    /* 0x0F0 */ u8 mCurrent;
    /* 0x0F4 */ GXTexObj mTexObjs[3];
    /* 0x154 */ GXTlutObj mTlutObjs[3];
    /* 0x178 */ f32 mAspects[3]; /* height / width of each texture */
} UnkStruct_804CA358;

extern const char* lbl_804A5610[3]; /* texture names */

f32 fn_801CB270(const char* name, GXTexObj* texObj, GXTlutObj* tlutObj);

static inline void UnkStruct_804CA358_loadTextures(UnkStruct_804CA358* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        self->mAspects[i] = fn_801CB270(lbl_804A5610[i], &self->mTexObjs[i], &self->mTlutObjs[i]);
    }
}

static inline void UnkList_801EA75C_reset(UnkList_801EA75C* self) {
    s32 i;

    for (i = 0; i < 8; i++) {
        self->entries[i].actor = NULL;
        self->entries[i].type = 0;
        self->entries[i].unk_0x8 = -1;
    }
    self->count = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x64[i] = -1;
    }
    self->unk_0x74 = 0;
}

void fn_801EA384(UnkStruct_804CA358* self, u8 init) {
    s32 i;

    if (init) {
        for (i = 0; i < 3; i++) {
            self->mAspects[i] = fn_801CB270(lbl_804A5610[i], &self->mTexObjs[i], &self->mTlutObjs[i]);
        }
        self->mCurrent = 0;
        UnkList_801EA75C_reset(&self->mLists[0]);
        UnkList_801EA75C_reset(&self->mLists[1]);
    } else {
        self->mCurrent ^= 1;
        UnkList_801EA75C_reset(&self->mLists[self->mCurrent]);
    }
}
