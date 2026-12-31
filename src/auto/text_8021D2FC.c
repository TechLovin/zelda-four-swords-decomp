// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkActor {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x248 - 0x4];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x2A8 - 0x24C];
    /* 0x2A8 */ u16 mTimer;
};

extern "C" {
extern const f32 lbl_8053FD38;
extern const f32 lbl_8053FD3C;

u8 fn_801CECF4(UnkActor* self, s32 actorId, f32 speed, f32 range);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_801F3668(UnkActor* self);
void fn_8021D2FC(UnkActor* self);
}

void fn_8021D2FC(UnkActor* self) {
    if (self->unkVirtual_0x34()) {
        fn_801F3668(self);
        return;
    }

    switch (self->unk_0x248) {
    case 0:
        if (self->mTimer > 1) {
            self->mTimer--;
        } else if (fn_801CECF4(self, 'FBAL', lbl_8053FD38, lbl_8053FD3C)) {
            fn_801F0E34(self, 0x50030, 0);
            self->mTimer = 120;
        }
        break;
    }
}
