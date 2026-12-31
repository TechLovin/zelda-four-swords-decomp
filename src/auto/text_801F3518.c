// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C; // flag index, -1 if none
} UnkActor;

void* fn_802D6A9C(void);
void fn_802D7618(void* self, s32 index);
#pragma exceptions on
void fn_801F3518(UnkActor* self) {
    s32 index;

    self->unk_0x11C = 0;
    index = self->unk_0x16C;
    if (index != -1) {
        fn_802D7618(fn_802D6A9C(), index);
    }
}
