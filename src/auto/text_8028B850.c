// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkActor_8028B850 {
public:
    /* vtable pointer at 0x000 */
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ u8 pad_0x004[0x8C];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 pad_0x094[0x19C];
    /* 0x230 */ s32 unk_0x230; // frame counter, up to 600
    /* 0x234 */ bool unk_0x234;
    /* 0x235 */ u8 pad_0x235[0x7];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 pad_0x240[0xC];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ bool unk_0x250; // true when fn_80303750 is false for all four players
    /* 0x251 */ u8 pad_0x251[0x7];
    /* 0x258 */ s32 unk_0x258;
};

extern "C" {
bool fn_80303750(s32 player);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_8028B850(UnkActor_8028B850* self) {
    s32 i;

    if (!self->unk_0x250) {
        for (i = 0; i < 4; i++) {
            if (fn_80303750(i)) {
                self->unk_0x230++;
                if (self->unk_0x230 >= 600) {
                    self->unk_0x230 = 600;
                }
                self->unk_0x258 = 0;
                return false;
            }
        }
    }

    if (self->unk_0x258 >= 3) {
        self->unk_0x250 = true;
    } else {
        self->unk_0x258++;
        return false;
    }

    if (self->mParams >> 27 != 0 && !self->unkVirtual_0x34() && self->unk_0x24C != 0 && self->unk_0x24C != 2 &&
        self->unk_0x24C != 3) {
        return false;
    }

    switch (self->unk_0x24C) {
        case 0:
            return true;
        case 1:
            self->unk_0x230++;
            if (self->unk_0x230 >= 600) {
                self->unk_0x230 = 0;
                return !self->unk_0x234;
            }
            return self->unk_0x234;
        case 2:
            return self->unkVirtual_0x34();
        case 3:
            return !self->unkVirtual_0x34();
        case 4:
            if (self->unk_0x230 >= 600) {
                return true;
            }
            self->unk_0x230++;
            return false;
        case 5:
            if (self->unk_0x230 >= 600) {
                return false;
            }
            self->unk_0x230++;
            return true;
        case 6:
        case 7:
        case 8:
        case 9:
            return self->unk_0x23C < self->unk_0x24C - 5;
    }
    return true;
}
#pragma cplusplus reset
