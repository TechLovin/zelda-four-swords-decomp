// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
class UnkActor {
public:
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

    /* 0x004 */ u8 unk_0x04[0x90 - 0x4];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ u8 unk_0x238;
    /* 0x239 */ u8 unk_0x239;
};

typedef struct UnkStruct_801186B0 {
    /* 0x0 */ u8 unk_0x0;
} UnkStruct_801186B0;

extern "C" {
void fn_801F5930(UnkActor* self);
UnkStruct_801186B0* fn_8011921C(void); /* returns a lazily constructed singleton */
u8 fn_801186B0(UnkStruct_801186B0* self, s32 arg1);
}
#pragma cplusplus reset

#pragma exceptions on

#pragma cplusplus on
extern "C" void fn_8011A0F8(UnkActor* self) {
    fn_801F5930(self);

    if (self->unk_0x239) {
        return;
    }

    if (self->unk_0x238) {
        self->mTimer++;
        if (self->mTimer >= 30) {
            if (fn_8011921C()->unk_0x0) {
                return;
            }
            if (!fn_801186B0(fn_8011921C(), self->unk_0x230)) {
                return;
            }
            self->unk_0x239 = 1;
        }
    }

    if ((self->unk_0x90 & 0xF8000000) && self->unkVirtual_0x34()) {
        self->unk_0x238 = 1;
    }
}
#pragma cplusplus reset
