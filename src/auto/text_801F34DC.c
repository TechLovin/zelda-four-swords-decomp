// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x16C];
    /* 0x16C */ s32 unk_0x16C;
} UnkActor;

void* fn_802D6A9C(void);
void fn_802D7618(void* self, s32 index);

void fn_801F34DC(UnkActor* self) {
    s32 index = self->unk_0x16C;

    if (index != -1) {
        fn_802D7618(fn_802D6A9C(), index);
    }
}
