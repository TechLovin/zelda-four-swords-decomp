// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801E722C {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 unk_0x248; /* state */
} UnkStruct_801E722C;

u8 fn_80210A6C(UnkStruct_801E722C* self);
void fn_801E728C(UnkStruct_801E722C* self, s32 state); /* sets the state */

void fn_801E722C(UnkStruct_801E722C* self) {
    switch (self->unk_0x248) {
        case 1:
            break;
        case 2:
            if (fn_80210A6C(self)) {
                self->unk_0x230 |= 0x10000;
                fn_801E728C(self, 1);
            }
            break;
    }
}
