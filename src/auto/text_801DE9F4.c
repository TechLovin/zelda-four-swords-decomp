// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 unk_0x8; /* current animation */
    /* 0x0C */ u8 unk_0xC[0x38 - 0xC];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x98];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0x248 - 0x9C];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x270 - 0x24C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2CE - 0x2A8];
    /* 0x2CE */ u16 unk_0x2CE; /* countdown */
} UnkActor;

void fn_801CE4BC(UnkActor* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);

void fn_801DE9F4(UnkActor* self) {
    if (self->unk_0x2CE != 0) {
        self->unk_0x2CE--;
    }

    if (self->unk_0x2CE == 0) {
        if (self->unk_0x248 == 7) {
            switch (self->mAnim.unk_0x8) {
                case 15:
                case 16:
                    fn_801D22DC(&self->mAnim, self->unk_0x98, 2, 0);
                    return;
            }
        }
        fn_801CE4BC(self);
    }
}
