// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

class UnkActor {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual u8 unk_vt34();

    /* 0x004 */ u8 pad_0x4[0x230 - 0x4];
    /* 0x230 */ s32 mTimer;
    /* 0x234 */ u8 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C;
    /* 0x23D */ u8 unk_0x23D;
    /* 0x23E */ u8 unk_0x23E;
    /* 0x240 */ u16 unk_0x240;
};

extern "C" {
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 arg1, u8 arg2, u8 arg3);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802EECB4(UnkActor* self) {
    if (self->mTimer != 0) {
        self->mTimer--;
        if (self->mTimer == 0) {
            if (self->unk_0x23E == 1) {
                self->unk_vt30(0xFF, 1);
            } else if (self->unk_0x23E == 2) {
                self->unk_vt30(0xFF, 0);
            }
            if (self->unk_0x23D == 0) {
                fn_802D8050(fn_802D6A9C(), self->unk_0x240, 1, 0xFF);
            } else if (self->unk_0x23D == 1) {
                fn_802D8050(fn_802D6A9C(), self->unk_0x240, 0, 0xFF);
            }
            if (self->unk_0x23C == 1) {
                self->unk_vt24();
            }
        }
    } else {
        if (self->unk_0x234 == 0 && self->unk_vt34() == 1) {
            self->mTimer = self->unk_0x238;
        }
        self->unk_0x234 = self->unk_vt34();
    }
}
#pragma cplusplus reset
