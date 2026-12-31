// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    u8 pad_0x00[0x44];
    f32 unk_0x44;
    u8 pad_0x48[0x230 - 0x48];
    u32 unk_0x230;
} UnkActor;

extern const f32 lbl_8053EB34; // 0.5f

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_801B88A4(UnkActor* self) {
    if (__fabsf(self->unk_0x44) >= lbl_8053EB34) {
        if (self->unk_0x230 & 0x2000) {
            fn_801F0E34(self, 0x50014, 0);
        } else {
            fn_801F0E34(self, 0x50015, 0);
        }
    }
}
