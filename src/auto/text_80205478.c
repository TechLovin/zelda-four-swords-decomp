// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 index;
    /* 0x0C */ u8 unk_0x0C[0x2C];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x98];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x09C[0x248 - 0x9C];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x270 - 0x24C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x350 - 0x2A8];
    /* 0x350 */ s32 unk_0x350;
} UnkActor;

s32 fn_801D2264(AnimPlayer* anim, s32 index, s32 mode);
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801CE4BC(UnkActor* self);

void fn_80205478(UnkActor* self) {
    s32 state = self->mState;

    switch (state) {
    case 5:
    case 7:
        break;
    case 6:
    default:
        if (self->unk_0x350 == 2) {
            fn_801D22A0(&self->mAnim, self->unk_0x98, 2);
        } else if (state == 0) {
            switch (self->mAnim.index) {
            case 0:
            case 1:
            case 2:
            case 3:
                fn_801D2264(&self->mAnim, self->unk_0x98, 2);
                break;
            default:
                fn_801D22DC(&self->mAnim, self->unk_0x98, 2, 0);
                break;
            }
        } else {
            switch (self->mAnim.index) {
            case 0:
            case 1:
            case 2:
            case 3:
                fn_801D22DC(&self->mAnim, self->unk_0x98 + 4, 2, 0);
                break;
            default:
                if (self->unk_0x350 == 0) {
                    fn_801D22A0(&self->mAnim, self->unk_0x98 + 4, 2);
                } else {
                    fn_801D2264(&self->mAnim, self->unk_0x98 + 4, 2);
                }
                break;
            }
        }
        fn_801CE4BC(self);
        break;
    }
}
