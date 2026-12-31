// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 pad_0x0[0x1240];
    /* 0x1240 */ s32 unk_0x1240; // state
} UnkActor;

u8 fn_8025F448(UnkActor* self);

BOOL fn_8024F5E4(UnkActor* self) {
    if (!fn_8025F448(self) && self->unk_0x1240 == 0x19) {
        return TRUE;
    }
    return FALSE;
}
