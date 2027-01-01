// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

class UnkActor_802BE400 {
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

    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x16C - 0x8];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x230 - 0x170];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s32 unk_0x234; /* duration */
    /* 0x238 */ s32 unk_0x238; /* frames left */
    /* 0x23C */ s32 unk_0x23C; /* type */
    /* 0x240 */ s32 unk_0x240; /* flag that starts it */
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
};

extern "C" {
extern void* lbl_8053AAF8;
extern const f32 lbl_80540C00; /* 0.0f */
extern const f32 lbl_80540C04; /* 1.0f */
extern const f32 lbl_80540C08; /* 5.0f */

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_801F3518(UnkActor_802BE400* self);
void* fn_802D6A9C(void);
u8 fn_802D75BC(void* self, s32 index);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
u8 fn_802D800C(void* self, s32 bit);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802BE400(UnkActor_802BE400* self) {
    switch (self->unk_0x230) {
    case 0:
        if (fn_802D800C(fn_802D6A9C(), self->unk_0x240)) {
            self->unk_0x230 = 1;
            if (self->unk_0x23C >= 1 && self->unk_0x23C <= 5) {
                if (!fn_802D75BC(fn_802D6A9C(), self->unk_0x16C)) {
                    fn_80134DE4(lbl_8053AAF8, 10, self->unk_0x234);
                }
            }
        }
        break;
    case 1:
        if (!fn_802D75BC(fn_802D6A9C(), self->unk_0x16C)) {
            if (self->unk_0x23C >= 1 && self->unk_0x23C <= 5) {
                fn_802D79E8(fn_802D6A9C(), self->unk_0x4, 0, self->unk_0x248, 0.0f);
                self->unk_0x24C--;
                if (self->unk_0x24C == 0) {
                    self->unk_0x24C = self->unk_0x250;
                    if (self->unk_0x23C == 4) {
                        self->unk_0x248 += 1.0f;
                        if (self->unk_0x248 >= 5.0f) {
                            self->unk_0x248 = 5.0f;
                        }
                    } else if (self->unk_0x23C == 5) {
                        self->unk_0x248 -= 1.0f;
                        if (self->unk_0x248 <= 1.0f) {
                            self->unk_0x248 = 1.0f;
                        }
                    }
                }
            }
            self->unk_0x238--;
        } else {
            self->unk_0x238 = 0;
        }
        if (self->unk_0x238 == 0) {
            if (self->unk_0x23C == 6) {
                self->unk_0x238 = self->unk_0x234;
                self->unk_0x244 ^= 1;
                if (self->unk_0x244 != 0) {
                    self->unk_vt30(0xFF, 1);
                } else {
                    self->unk_vt30(0xFF, 0);
                }
            } else {
                self->unk_vt30(0xFF, 1);
                self->unk_0x230 = 2;
            }
        }
        break;
    case 2:
        fn_801F3518(self);
        break;
    }
}
#pragma cplusplus reset
