// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 unk_0x230;
} UnkActor;

u8 fn_801F37AC(UnkActor* self, s32 damage, f32* pos, s32 arg3, s32 type, s32 attacker);
void fn_80209CA4(UnkActor* self, s32 attacker, s32 damage, f32* pos, s32 type) {
    if (fn_801F37AC(self, damage, pos, 0, type, attacker)) {
        self->unk_0x230 &= ~0x80;
    }
}
