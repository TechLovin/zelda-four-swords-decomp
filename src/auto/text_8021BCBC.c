/* Functions from 0x8021BCBC to 0x8021BD84, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkSub_8021BD18 {
    /* 0x0 */ s32 unk_0x0; // lbl_8046A678[unk_0x4] + 0x3B5
    /* 0x4 */ s32 unk_0x4; // index in lbl_8046A678
    /* 0x8 */ s32 unk_0x8; // frame counter
} UnkSub_8021BD18;

extern const s32 lbl_8046A678[4];

static inline s32 getIndexForType(s32 type) {
    s32 index = 0;

    switch (type) {
        case 0:
            index = 2;
            break;
        case 1:
            index = 0;
            break;
        case 2:
            index = 1;
            break;
        case 3:
            index = 3;
            break;
    }
    return index;
}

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

void fn_8021BD18(UnkSub_8021BD18* self, s32 type) {
    s32 index = self->unk_0x8 = 0;

    switch (type) {
        case 0:
            index = 2;
            break;
        case 1:
            index = 0;
            break;
        case 2:
            index = 1;
            break;
        case 3:
            index = 3;
            break;
    }
    self->unk_0x4 = index;
    self->unk_0x0 = lbl_8046A678[self->unk_0x4] + 0x3B5;
}

