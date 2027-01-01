// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SaveSlot {
    /* 0x00 */ s64 mSaveTime;
    /* 0x08 */ u8 unk_0x08[0x5C - 0x08];
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5D */ u8 unk_0x5D;
    /* 0x5E */ u8 unk_0x5E;
    /* 0x5F */ u8 unk_0x5F;
    /* 0x60 */ u8 unk_0x60[0x68 - 0x60];
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ u8 unk_0x69;
    /* 0x6A */ u8 unk_0x6A[0xC8 - 0x6A];
} SaveSlot; // size 0xC8

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ SaveSlot mSlots[3];
} UnkStruct_8050EC80;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

/* A screen with two or three on / off options */
typedef struct UnkClass_804361A8 {
    /* 0x00 */ u8 unk_0x00[0x54];
    /* 0x54 */ s32 unk_0x54; /* controller (inferred) */
    /* 0x58 */ u8 unk_0x58[0x5A - 0x58];
    /* 0x5A */ s16 mCursor;
    /* 0x5C */ u8 unk_0x5C[0x60 - 0x5C];
    /* 0x60 */ s16 mDirection; /* -1 or 1 */
    /* 0x62 */ u8 unk_0x62[0x68 - 0x62];
    /* 0x68 */ u8 mOptions[3];
    /* 0x6B */ u8 mState;
    /* 0x6C */ u8 mMode; /* 0: two options, otherwise three */
} UnkClass_804361A8;

extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30; /* controller input */
extern void* lbl_8053AF80; /* sound manager */

u32 fn_80309A9C(void* self, u32 mask, s32 arg2);
u32 fn_80309C4C(void* self, u32 mask, s32 arg2);
void fn_80434370(UnkClass_804361A8* self);
void fn_80434724(UnkClass_804361A8* self);
void fn_80435E20(UnkClass_804361A8* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_804361A8(UnkClass_804361A8* self) {
    if (fn_80309C4C(lbl_8053AD30, 0x1100, self->unk_0x54)) {
        if (self->mMode == 0) {
            if (self->mOptions[0]) {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x5C = 1;
            } else {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x5C = 0;
            }
            if (self->mOptions[1]) {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x68 = 1;
            } else {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x68 = 0;
            }
        } else {
            if (self->mOptions[0]) {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x5D = 1;
            } else {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x5D = 0;
            }
            if (self->mOptions[1]) {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x5F = 1;
            } else {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x5F = 0;
            }
            if (self->mOptions[2]) {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x69 = 1;
            } else {
                lbl_8050EC80.mSlots[lbl_8050EC80.mIndex].unk_0x69 = 0;
            }
        }
        self->mState = 2;
    } else if (fn_80309C4C(lbl_8053AD30, 0x200, self->unk_0x54)) {
        self->mState = 2;
    } else if (fn_80309A9C(lbl_8053AD30, 4, self->unk_0x54)) {
        if (lbl_8053AAF8->unk_0x7E) {
            fn_80458880(lbl_8053AF80, 0x26, -1);
            self->mCursor++;
            if (self->mMode == 0) {
                if (self->mCursor > 1) {
                    self->mCursor = 0;
                }
            } else {
                if (self->mCursor > 2) {
                    self->mCursor = 0;
                }
            }
            fn_80434724(self);
        }
    } else if (fn_80309A9C(lbl_8053AD30, 8, self->unk_0x54)) {
        if (lbl_8053AAF8->unk_0x7E) {
            fn_80458880(lbl_8053AF80, 0x26, -1);
            self->mCursor--;
            if (self->mMode == 0) {
                if (self->mCursor < 0) {
                    self->mCursor = 1;
                }
            } else {
                if (self->mCursor < 0) {
                    self->mCursor = 2;
                }
            }
            fn_80434724(self);
        }
    } else if (fn_80309A9C(lbl_8053AD30, 1, self->unk_0x54)) {
        fn_80458880(lbl_8053AF80, 0x26, -1);
        self->mDirection = -1;
        fn_80434370(self);
    } else if (fn_80309A9C(lbl_8053AD30, 2, self->unk_0x54)) {
        fn_80458880(lbl_8053AF80, 0x26, -1);
        self->mDirection = 1;
        fn_80434370(self);
    }
    fn_80435E20(self);
}
