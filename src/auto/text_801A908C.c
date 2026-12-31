// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_801A908C {
    /* 0x000 */ u8 pad_0x0[0x258];
    /* 0x258 */ s32 unk_0x258; // kind, 0 to 5 are handled
} UnkActor_801A908C;

void fn_801A90D4(UnkActor_801A908C* self);
void fn_801A9374(UnkActor_801A908C* self);

#pragma exceptions on

void fn_801A908C(UnkActor_801A908C* self) {
    switch (self->unk_0x258) {
        case 0:
        case 5:
            fn_801A90D4(self);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            fn_801A9374(self);
            break;
    }
}
