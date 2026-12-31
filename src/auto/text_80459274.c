// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JSUPtrList {
    /* 0x00 */ void* mHead;
    /* 0x04 */ void* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
} JASSoundParams; // size 0x14

typedef struct JAITransition {
    /* 0x00 */ f32 mIncrement;
    /* 0x04 */ f32 mTarget;
    /* 0x08 */ u32 mRemainingSteps;
} JAITransition; // size 0xC

typedef struct JAISoundParamsMove {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JAITransition mVolume;
    /* 0x20 */ JAITransition mFxMix;
    /* 0x2C */ JAITransition mPitch;
    /* 0x38 */ JAITransition mPan;
    /* 0x44 */ JAITransition mDolby;
} JAISoundParamsMove; // size 0x50

typedef struct JAISeCategoryMgr {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u32 unk_0x4;
    /* 0x08 */ JAISoundParamsMove mParams;
    /* 0x58 */ JSUPtrList mSeList;
    /* 0x64 */ u32 unk_0x64;
    /* 0x68 */ u32 unk_0x68;
} JAISeCategoryMgr; // size 0x6C

typedef struct JAISeMgr {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ u8 unk_0x4;
    /* 0x008 */ void* unk_0x8;
    /* 0x00C */ void* unk_0xC;
    /* 0x010 */ void* unk_0x10;
    /* 0x014 */ JAISeCategoryMgr mCategories[16];
    /* 0x6D4 */ JAISoundParamsMove mParams;
} JAISeMgr; // size 0x724

/* The object lbl_8053AF80 points at (see text_80459AE4.c) */
typedef struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ JAISeMgr* mSeMgr;
    /* 0x38 */ u8 unk_0x38[0x52];
    /* 0x8A */ u8 unk_0x8A;
    /* 0x8B */ u8 unk_0x8B;
    /* 0x8C */ u8 unk_0x8C;
    /* 0x8D */ u8 unk_0x8D;
    /* 0x8E */ u8 unk_0x8E;
} UnkStruct_8053AF80;

extern const f32 lbl_80543EB4; /* 1.0f */

void fn_80022C24(JAISeCategoryMgr* self, u8 paused);
void fn_800262AC(JAISoundParamsMove* self, f32 value, u32 count); /* JAISoundParamsMove::moveVolume */
void fn_80458744(UnkStruct_8053AF80* self, s32 state);

void fn_80459274(UnkStruct_8053AF80* self) {
    self->unk_0x8E = 0;
    if (self->unk_0x8C != 0) {
        fn_80458744(self, 2);
    } else {
        fn_80458744(self, 0);
    }

    fn_80022C24(&self->mSeMgr->mCategories[1], FALSE);
    fn_80022C24(&self->mSeMgr->mCategories[2], FALSE);

    if (self->unk_0x8A == 1) {
        fn_800262AC(&self->mSeMgr->mCategories[1].mParams, lbl_80543EB4, 3);
        fn_800262AC(&self->mSeMgr->mCategories[2].mParams, lbl_80543EB4, 3);
    } else {
        fn_80022C24(&self->mSeMgr->mCategories[3], FALSE);
        fn_80022C24(&self->mSeMgr->mCategories[4], FALSE);
        fn_80022C24(&self->mSeMgr->mCategories[5], FALSE);
        fn_80022C24(&self->mSeMgr->mCategories[6], FALSE);

        fn_800262AC(&self->mSeMgr->mCategories[1].mParams, lbl_80543EB4, 3);
        fn_800262AC(&self->mSeMgr->mCategories[2].mParams, lbl_80543EB4, 3);
        fn_800262AC(&self->mSeMgr->mCategories[3].mParams, lbl_80543EB4, 3);
        fn_800262AC(&self->mSeMgr->mCategories[4].mParams, lbl_80543EB4, 3);
        fn_800262AC(&self->mSeMgr->mCategories[5].mParams, lbl_80543EB4, 3);
        fn_800262AC(&self->mSeMgr->mCategories[6].mParams, lbl_80543EB4, 3);
    }
}
