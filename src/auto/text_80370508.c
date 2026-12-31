// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkActor_80370508 {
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);

    /* 0x004 */ u8 unk_0x4[0x230 - 0x4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x328 - 0x244];
    /* 0x328 */ f32 unk_0x328;
    /* 0x32C */ u8 unk_0x32C[0x368 - 0x32C];
    /* 0x368 */ s32 unk_0x368;
};

extern "C" {
extern const f32 lbl_80542E00; /* 1760.0f */
extern const f32 lbl_80542E04;

void fn_803703C8(UnkActor_80370508* self);
u8 fn_80230534(s32 index);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80370508(UnkActor_80370508* self) {
    fn_803703C8(self);

    if (self->unk_0x240 != 0) {
        if (self->unk_0x240 == 1) {
            self->unk_0x368 = 0x104;
        }
    } else if (self->unk_0x328 < lbl_80542E00) {
        self->unk_0x328 += lbl_80542E04;
    } else {
        fn_80230534(0);
        self->mState = 11;
        self->unkVirtual_0x30(0xFF, 1);
    }
}
#pragma cplusplus reset
