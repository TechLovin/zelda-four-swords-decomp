// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801A961C {
    /* 0x000 */ u8 unk_0x0[0x234];
    /* 0x234 */ s32 unk_0x234[3];
    /* 0x240 */ u8 unk_0x240[0x18];
    /* 0x258 */ s32 unk_0x258;
} UnkActor_801A961C;

void fn_801A96B4(UnkActor_801A961C* self);
void fn_801A9CF4(UnkActor_801A961C* self);

void fn_801A961C(UnkActor_801A961C* self) {
    s32 i;

    switch (self->unk_0x258) {
        case 0:
        case 5:
            fn_801A96B4(self);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            fn_801A9CF4(self);
            break;
    }
    for (i = 0; i < 3; i++) {
        if (self->unk_0x234[i] > 0) {
            self->unk_0x234[i]--;
        }
    }
}
