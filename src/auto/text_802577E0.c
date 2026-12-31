// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0000[0x1240];
    /* 0x1240 */ s32 unk_0x1240; // state
} UnkActor;

u8 fn_80270C88(UnkActor* self);
u8 fn_802413E8(UnkActor* self);
u8 fn_80251AEC(UnkActor* self, s32 state); /* requests a state change */

u8 fn_802577E0(UnkActor* self) {
    if (fn_80270C88(self)) {
        return FALSE;
    }
    if (fn_802413E8(self)) {
        return FALSE;
    }
    if (self->unk_0x1240 == 0x3F || self->unk_0x1240 == 0xC) {
        return FALSE;
    }
    return fn_80251AEC(self, 0x3F);
}
