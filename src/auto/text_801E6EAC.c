// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801E6EAC {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; /* state */
    /* 0x24C */ u8 unk_0x24C[0x2B4 - 0x24C];
    /* 0x2B4 */ s32 unk_0x2B4; /* game flag set when done, 0 = none */
} UnkStruct_801E6EAC;

void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 arg1, u8 arg2, u8 arg3);
void fn_801F3668(UnkStruct_801E6EAC* self);
void fn_801E728C(UnkStruct_801E6EAC* self, s32 state); /* sets the state */

void fn_801E6EAC(UnkStruct_801E6EAC* self) {
    if (self->unk_0x230 & 0x8000) {
        s32 flag = self->unk_0x2B4;

        if (flag != 0) {
            fn_802D8050(fn_802D6A9C(), flag, 1, 0xFF);
        }
        fn_801F3668(self);
    } else if (self->unk_0x248 != 1) {
        fn_801E728C(self, 1);
    }
}
