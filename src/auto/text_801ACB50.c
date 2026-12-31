// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801ACB50 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238[5];
} UnkActor_801ACB50;

void fn_801ACCF0(UnkActor_801ACB50* self);
void fn_801ACFF4(UnkActor_801ACB50* self);

void fn_801ACB50(UnkActor_801ACB50* self) {
    s32 i;

    switch (self->unk_0x234) {
        case 0:
        case 2:
            fn_801ACFF4(self);
            break;
        case 1:
            fn_801ACCF0(self);
            break;
    }
    for (i = 0; i < 5; i++) {
        if (self->unk_0x238[i] > 0) {
            self->unk_0x238[i]--;
        }
    }
}
