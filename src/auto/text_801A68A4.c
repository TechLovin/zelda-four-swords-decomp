// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_801A68A4 {
    /* 0x000 */ u8 pad_0x0[0x260];
    /* 0x260 */ s32 unk_0x260; // kind, 0 and 1 are handled
} UnkActor_801A68A4;

void fn_801A68DC(UnkActor_801A68A4* self);
#pragma exceptions on
void fn_801A68A4(UnkActor_801A68A4* self) {
    switch (self->unk_0x260) {
        case 0:
        case 1:
            fn_801A68DC(self);
            break;
    }
}
