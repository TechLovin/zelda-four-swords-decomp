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

typedef struct JAISound {
    /* 0x00 */ u8 unk_0x00[0x48];
    /* 0x48 */ JAISoundParamsMove mMove;
} JAISound;

/* The object lbl_8053AF80 points at (see text_80459AE4.c) */
typedef struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ JAISeMgr* mSeMgr;
    /* 0x38 */ u8 unk_0x38[0x14];
    /* 0x4C */ f32 unk_0x4C; /* volume of the sound at 0x80 */
    /* 0x50 */ f32 unk_0x50; /* volume of the sound at 0x84 */
    /* 0x54 */ f32 unk_0x54; /* extra factor on unk_0x4C */
    /* 0x58 */ u32 unk_0x58; /* sound ID */
    /* 0x5C */ u8 unk_0x5C[0x24];
    /* 0x80 */ JAISound* unk_0x80;
    /* 0x84 */ JAISound* unk_0x84;
} UnkStruct_8053AF80;

/* Volumes of one state (names inferred) */
typedef struct UnkVolumes_804B1E60 {
    /* 0x00 */ f32 mBgm;
    /* 0x04 */ f32 mSubBgm;
    /* 0x08 */ f32 mCategories[7];
} UnkVolumes_804B1E60; // size 0x24

extern UnkVolumes_804B1E60 lbl_804B1E60;
extern UnkVolumes_804B1E60 lbl_804B1E84;
extern UnkVolumes_804B1E60 lbl_804B1EA8;
extern UnkVolumes_804B1E60 lbl_804B1ECC;

extern u32 lbl_8053A258; /* 5: steps to reach the volume */

void fn_800262AC(JAISoundParamsMove* self, f32 value, u32 count); /* JAISoundParamsMove::moveVolume */

void fn_80458744(UnkStruct_8053AF80* self, s32 state) {
    f32 bgmVolume;
    f32 subBgmVolume;
    f32 seVolume;

    switch (state) {
    case 0:
        bgmVolume = lbl_804B1E60.mBgm;
        subBgmVolume = lbl_804B1E60.mSubBgm;
        seVolume = lbl_804B1E60.mCategories[0];
        break;
    case 1:
        bgmVolume = lbl_804B1E84.mBgm;
        subBgmVolume = lbl_804B1E84.mSubBgm;
        seVolume = lbl_804B1E84.mCategories[0];
        break;
    case 2:
        bgmVolume = lbl_804B1EA8.mBgm;
        subBgmVolume = lbl_804B1EA8.mSubBgm;
        seVolume = lbl_804B1EA8.mCategories[0];
        break;
    case 3:
        switch (self->unk_0x58) {
        case 0x1000000:
        case 0x1000003:
        case 0x1000008:
        case 0x1000009:
        case 0x100000A:
        case 0x100000B:
        case 0x100000E:
        case 0x1000010:
        case 0x1000011:
        case 0x1000012:
        case 0x1000013:
        case 0x1000014:
        case 0x1000015:
        case 0x1000016:
        case 0x1000018:
        case 0x1000029:
        case 0x100002E:
        case 0x1000030:
            bgmVolume = lbl_804B1ECC.mBgm;
            subBgmVolume = lbl_804B1ECC.mSubBgm;
            seVolume = lbl_804B1ECC.mCategories[0];
            break;
        default:
            return;
        }
        break;
    default:
        return;
    }

    self->unk_0x4C = bgmVolume;
    self->unk_0x50 = subBgmVolume;
    if (self->unk_0x80) {
        fn_800262AC(&self->unk_0x80->mMove, self->unk_0x4C * self->unk_0x54, lbl_8053A258);
    }
    if (self->unk_0x84) {
        fn_800262AC(&self->unk_0x84->mMove, self->unk_0x50, lbl_8053A258);
    }
    fn_800262AC(&self->mSeMgr->mCategories[0].mParams, seVolume, 0);
}
