// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8024FEBC {
    /* 0x0000 */ u8 pad_0x0[0x1240];
    /* 0x1240 */ s32 unk_0x1240; // state
} UnkActor_8024FEBC;

extern u8 fn_80243C64(UnkActor_8024FEBC* self);

BOOL fn_8024FEBC(UnkActor_8024FEBC* self) {
    if (self->unk_0x1240 == 0x1A && fn_80243C64(self)) {
        return TRUE;
    }
    return FALSE;
}
