/* Functions from 0x8021BCBC to 0x8021BD84, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkSub_8021BD18 {
    /* 0x0 */ s32 unk_0x0; // lbl_8046A678[unk_0x4] + 0x3B5
    /* 0x4 */ s32 unk_0x4; // index in lbl_8046A678
    /* 0x8 */ s32 unk_0x8; // frame counter
} UnkSub_8021BD18;

extern const s32 lbl_8046A678[4];

void fn_8021BCBC(UnkSub_8021BD18* self) {
    self->unk_0x8++;
    if (self->unk_0x8 >= 4) {
        self->unk_0x8 = 0;
        self->unk_0x4++;
        if (self->unk_0x4 >= sizeof(lbl_8046A678) / sizeof(lbl_8046A678[0])) {
            self->unk_0x4 = 0;
        }
    }
    self->unk_0x0 = lbl_8046A678[self->unk_0x4] + 0x3B5;
}
