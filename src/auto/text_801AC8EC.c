// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_801AC8EC {
    /* 0x000 */ u8 pad_0x0[0x234];
    /* 0x234 */ s32 unk_0x234; // state, 0 and 2 are handled
} UnkActor_801AC8EC;

void fn_801AC930(UnkActor_801AC8EC* self);
#pragma exceptions on
void fn_801AC8EC(UnkActor_801AC8EC* self) {
    switch (self->unk_0x234) {
        case 1:
            break;
        case 0:
        case 2:
            fn_801AC930(self);
            break;
    }
}
