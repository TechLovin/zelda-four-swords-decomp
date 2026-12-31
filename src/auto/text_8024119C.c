/* Functions from 0x8024119C to 0x80241258, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_8024119C {
    /* 0x0000 */ u8 unk_0x0[0x1240];
    /* 0x1240 */ s32 unk_0x1240; // state
} UnkActor_8024119C;

BOOL fn_802411C4(UnkActor_8024119C* self) {
    return self->unk_0x1240 == 0xC;
}
