// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkSingleton {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
} UnkSingleton;

typedef struct UnkActor_8012FD34 {
    /* 0x000 */ u8 pad_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x94[0x198 - 0x94];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
} UnkActor_8012FD34;

void fn_801F5938(void);
UnkSingleton* fn_8012FF9C(void);
void fn_801300B4(UnkSingleton* self, s32 value);
#pragma exceptions on
void fn_8012FD34(UnkActor_8012FD34* self) {
    fn_801F5938();
    self->unk_0x230 = self->unk_0x90 & 0xF;
    fn_801300B4(fn_8012FF9C(), self->unk_0x198);
}
