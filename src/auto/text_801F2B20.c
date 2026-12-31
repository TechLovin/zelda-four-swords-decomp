// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801F2B20 {
    /* 0x000 */ u8 unk_0x0[0x164];
    /* 0x164 */ u8 unk_0x164;
    /* 0x168 */ s32 unk_0x168;
} UnkActor_801F2B20;

void* fn_801F856C(void);
void fn_801F84C4(void* manager, UnkActor_801F2B20* actor);

u8 fn_801F2B20(UnkActor_801F2B20* self, s32 arg1) {
    u8 result = self->unk_0x164;

    self->unk_0x168 = arg1;
    fn_801F84C4(fn_801F856C(), self);
    if (self->unk_0x164 != 0) {
        self->unk_0x164 = 0;
    }
    return result;
}
