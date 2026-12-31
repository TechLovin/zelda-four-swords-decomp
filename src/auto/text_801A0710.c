// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_801A0710 {
    /* 0x000 */ u8 pad_0x0[0x274];
    /* 0x274 */ s32 unk_0x274; // kind, 0 to 2 are handled
} UnkActor_801A0710;

void fn_801A0754(UnkActor_801A0710* self);
void fn_801A0910(UnkActor_801A0710* self);

#pragma exceptions on

void fn_801A0710(UnkActor_801A0710* self) {
    switch (self->unk_0x274) {
        case 0:
            fn_801A0910(self);
            break;
        case 1:
        case 2:
            fn_801A0754(self);
            break;
    }
}
