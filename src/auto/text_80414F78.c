// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80414F78 {
    /* 0x000 */ u8 pad_0x000[0x109];
    /* 0x109 */ u8 unk_0x109; /* set once the last state is done */
    /* 0x10A */ u8 mState;
} UnkStruct_80414F78;

extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AEC4; /* global instance */

u32 fn_80309C4C(void* self, u32 mask, s32 count);
BOOL fn_8042EBEC(void* self);
BOOL fn_8042EC7C(void* self);

void fn_80414F78(UnkStruct_80414F78* self) {
    switch (self->mState) {
    case 0:
        if (fn_8042EC7C(lbl_8053AEC4)) {
            self->mState = 1;
        }
        break;
    case 1:
        if (fn_80309C4C(lbl_8053AD30, 0x1300, -1) != 0) {
            self->mState = 2;
        }
        break;
    case 2:
        if (fn_8042EBEC(lbl_8053AEC4)) {
            self->mState = 0;
            self->unk_0x109 = 1;
        }
        break;
    }
}
