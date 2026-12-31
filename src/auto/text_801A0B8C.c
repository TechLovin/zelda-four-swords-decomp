// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801A0B8C {
    /* 0x000 */ u8 pad_0x0[0x274];
    /* 0x274 */ s32 unk_0x274; // kind, 0 to 2 are handled
} UnkActor_801A0B8C;

void fn_801A17B8(UnkActor_801A0B8C* self);
void fn_801A0F90(UnkActor_801A0B8C* self);
void fn_801A0BE4(UnkActor_801A0B8C* self);

void fn_801A0B8C(UnkActor_801A0B8C* self) {
    switch (self->unk_0x274) {
        case 0:
            fn_801A17B8(self);
            break;
        case 1:
            fn_801A0F90(self);
            break;
        case 2:
            fn_801A0BE4(self);
            break;
    }
}
