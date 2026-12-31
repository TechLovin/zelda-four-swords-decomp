// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x114];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x4F];
    /* 0x16C */ s32 unk_0x16C;
} UnkActor;

void* fn_802D6A9C(void);
void fn_802D7704(void* self, s32 index, u8 arg2, s32 arg3);

#pragma exceptions on
void fn_801F35AC(UnkActor* self) {
    s32 index;

    self->unk_0x11C = 0;
    index = self->unk_0x16C;
    if (index != -1) {
        fn_802D7704(fn_802D6A9C(), index, 0, self->unk_0x004);
    }
}
#pragma exceptions reset
