/* Functions from 0x80270D08 to 0x80270D34, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x464];
    /* 0x464 */ s32 unk_0x464; /* countdown timer */
    /* 0x468 */ s32 unk_0x468; /* countdown timer */
} UnkActor;

void fn_80270D08(UnkActor* self) {
    if (self->unk_0x464 > 0) {
        self->unk_0x464--;
    }
    if (self->unk_0x468 > 0) {
        self->unk_0x468--;
    }
}
