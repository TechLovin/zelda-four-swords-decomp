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
    /* 0x000 */ u8 unk_0x000[0x98];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x254 - 0x9C];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x33C - 0x25C];
    /* 0x33C */ s16 unk_0x33C; // angle
    /* 0x340 */ UnkAnim mAnim;
    /* 0x358 */ u8 unk_0x358[0x594 - 0x358];
    /* 0x594 */ u8 unk_0x594; // times animation 2 has finished
} UnkActor;

extern const f32 lbl_8053EEB4; /* 2.0f */

void fn_800FEB78(UnkAnim* self, s32 anim);
void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u16 fn_801F6874(s32 direction); /* direction to angle */

void fn_801C6BA8(UnkActor* self) {
    if (self->mAnim.mFlags & 0x20) {
        switch (self->mAnim.mAnim) {
            case 9:
                fn_800FEB78(&self->mAnim, 3);
                fn_801F0E34(self, 0x400C6, 0);
                self->unk_0x254 = self->unk_0x258 = lbl_8053EEB4;
                self->unk_0x33C = fn_801F6874(self->mDirection);
                break;
            case 3:
                fn_801C3B7C(self, 0x27);
                break;
            case 2:
                self->mAnim.mFlags &= ~0x20;
                self->mAnim.mIndex = 0;
                self->unk_0x594++;
                if (self->unk_0x594 >= 2) {
                    fn_801C3B7C(self, 0x27);
                }
                break;
        }
    }
}
