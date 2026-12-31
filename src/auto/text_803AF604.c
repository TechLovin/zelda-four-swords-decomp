// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803AF604 {
    /* 0x000 */ u8 pad_0x000[0x440];
    /* 0x440 */ s32 mTimer;
    /* 0x444 */ u8 pad_0x444[0x4C1 - 0x444];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 pad_0x4C2[0x4C7 - 0x4C2];
    /* 0x4C7 */ u8 mSelection;
} UnkStruct_803AF604;

extern void* lbl_8053AF80;

void fn_803B35F8(UnkStruct_803AF604* self, u8 selection);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803AF604(UnkStruct_803AF604* self) {
    self->mTimer--;
    if (self->mTimer > 10) {
        if (self->mTimer > 180) {
            if (self->mTimer % 2 == 0) {
                self->mSelection++;
                fn_80458880(lbl_8053AF80, 0x20, -1);
            }
        } else if (self->mTimer > 120) {
            if (self->mTimer % 3 == 0) {
                self->mSelection++;
                fn_80458880(lbl_8053AF80, 0x20, -1);
            }
        } else if (self->mTimer > 60) {
            if (self->mTimer % 4 == 0) {
                self->mSelection++;
                fn_80458880(lbl_8053AF80, 0x20, -1);
            }
        } else if (self->mTimer % 5 == 0) {
            self->mSelection++;
            fn_80458880(lbl_8053AF80, 0x20, -1);
        }
    } else if (self->mTimer == 10) {
        fn_80458880(lbl_8053AF80, 0x21, -1);
    }

    if (self->mSelection >= 9) {
        self->mSelection = 0;
    }

    if (self->mTimer == 0) {
        fn_803B35F8(self, self->mSelection);
        self->mTimer = 150;
        self->mState = 13;
    }
}
