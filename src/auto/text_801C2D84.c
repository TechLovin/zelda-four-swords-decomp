// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim {
    /* 0x00 */ s32 mAnim;
    /* 0x04 */ s32 mPrevAnim;
    /* 0x08 */ s32 mFrame;
    /* 0x0C */ s8 mDirection;
    /* 0x0D */ u8 mIndex;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ u32 mFlags;
} UnkAnim; // size: 0x18

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x248];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x340 - 0x24C];
    /* 0x340 */ UnkAnim mAnim;
    /* 0x358 */ u8 unk_0x358[0x4EC - 0x358];
    /* 0x4EC */ u8 unk_0x4EC[0x564 - 0x4EC]; // object used by fn_80214578
    /* 0x564 */ s32 unk_0x564;
    /* 0x568 */ u8 unk_0x568[0x59C - 0x568];
    /* 0x59C */ u8 unk_0x59C; // countdown
    /* 0x59E */ u16 unk_0x59E; // countdown, only runs in states 0x10 and 0x2E
} UnkActor;

void fn_801CE2BC(UnkActor* self, s32 arg1);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_80214578(void* self);

void fn_801C2D84(UnkActor* self, s32 arg1) {
    fn_801CE2BC(self, arg1);
    if (self->unk_0x59C != 0) {
        self->unk_0x59C--;
    }
    if (self->unk_0x564 == 3 && self->unk_0x59E != 0) {
        switch (self->mState) {
            case 0x10:
            case 0x2E:
                self->unk_0x59E--;
                break;
        }
    }
    switch (self->mState) {
        case 0x24:
        case 0x25:
        case 0x26:
            if (self->mAnim.mAnim == 9 && self->mAnim.mIndex == 0 && self->mAnim.mTimer == 5) {
                fn_801F0E34(self, 0x400C4, 0);
                fn_801F0E34(self, 0x400C5, 0);
                fn_80214578(self->unk_0x4EC);
            }
            break;
    }
}
