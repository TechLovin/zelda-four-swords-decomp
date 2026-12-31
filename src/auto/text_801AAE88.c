// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801AAE88 {
    /* 0x000 */ u8 unk_0x0[0x234];
    /* 0x234 */ s32 unk_0x234[4];
    /* 0x244 */ u8 unk_0x244[0x10];
    /* 0x254 */ s32 unk_0x254;
} UnkActor_801AAE88;

void fn_801AAF44(UnkActor_801AAE88* self);
void fn_801AB6A8(UnkActor_801AAE88* self);

void fn_801AAE88(UnkActor_801AAE88* self) {
    s32 i;

    switch (self->unk_0x254) {
        case 0:
        case 2:
            fn_801AB6A8(self);
            break;
        case 1:
        case 3:
            fn_801AAF44(self);
            break;
    }
    for (i = 0; i < 4; i++) {
        if (self->unk_0x234[i] > 0) {
            self->unk_0x234[i]--;
        }
    }
}
