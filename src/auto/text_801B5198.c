// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801B5198 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234[3]; /* countdown timers */
    /* 0x240 */ u8 unk_0x240[0x10];
    /* 0x250 */ s32 unk_0x250; /* state */
} UnkActor_801B5198;

void fn_801B5228(UnkActor_801B5198* self);
void fn_801B56A0(UnkActor_801B5198* self);

void fn_801B5198(UnkActor_801B5198* self) {
    s32 i;

    switch (self->unk_0x250) {
        case 0:
            fn_801B56A0(self);
            break;
        case 1:
        case 2:
        case 3:
            fn_801B5228(self);
            break;
    }
    for (i = 0; i < 3; i++) {
        if (self->unk_0x234[i] > 0) {
            self->unk_0x234[i]--;
        }
    }
}
