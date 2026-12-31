// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x33C];
    /* 0x33C */ s32 unk_0x33C;
} UnkActor;

void fn_80124278(UnkActor* self);

void fn_80121074(UnkActor* self) {
    if (self->unk_0x33C != 0xF) {
        fn_80124278(self);
    }
}
