// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

class UnkActorBase {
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
};

class UnkActor : public UnkActorBase {
public:
    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mFlagCount;
};

extern "C" {
extern const u32 lbl_8046CB40[4]; /* masks of the flag numbers in unk_0x90 */
extern const u32 lbl_8046CB50[4]; /* and their shifts */

void* fn_802D6A9C(void);
u8 fn_802D800C(void* scene, s32 bit);
void fn_802B78F4(UnkActor* self);
}

void fn_802B78F4(UnkActor* self) {
    int i;
    s32 count;

    switch (self->mState) {
        case 0:
            for (i = 0; i < self->mFlagCount; i++) {
                if (fn_802D800C(fn_802D6A9C(), (self->unk_0x90 & lbl_8046CB40[i]) >> lbl_8046CB50[i])) {
                    self->unkVirtual_0x30(0xFF, 1);
                    self->mState = 1;
                }
            }
            break;
        case 1:
        default:
            count = 0;
            for (i = 0; i < self->mFlagCount; i++) {
                if (fn_802D800C(fn_802D6A9C(), (self->unk_0x90 & lbl_8046CB40[i]) >> lbl_8046CB50[i])) {
                    count++;
                }
            }
            if (count == 0) {
                self->unkVirtual_0x30(0xFF, 0);
                self->mState = 0;
            }
            break;
    }
}
