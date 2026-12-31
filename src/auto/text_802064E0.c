// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x354];
    /* 0x354 */ s32 unk_0x354; // 0 if none
} UnkActor;

void* fn_802D6A9C(void);
u8 fn_802D7F40(void* self, s32 arg1);

#pragma exceptions on
BOOL fn_802064E0(UnkActor* self) {
    BOOL result = FALSE;
    s32 value = self->unk_0x354;

    if (value != 0 && fn_802D7F40(fn_802D6A9C(), value)) {
        result = TRUE;
    }
    return result;
}
