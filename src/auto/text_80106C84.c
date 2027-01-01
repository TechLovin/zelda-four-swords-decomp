// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

// Passed by value: the callee gets a pointer to the caller's copy.
class SoundID {
public:
    SoundID(u32 id) { mId = id; }
    SoundID(const SoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
};

class UnkSound {
public:
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ u32 unk_0x4;

    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14(SoundID soundID);
};

struct UnkObject_0x240 {
    /* 0x00 */ u8 unk_0x0[0xF4];
    /* 0xF4 */ u32 mFlags;
};

struct UnkScene {
    /* 0x000 */ u8 unk_0x0[0x171];
    /* 0x171 */ u8 unk_0x171;
};

extern "C" UnkScene* fn_802D6A9C(void);

class UnkActor_80106ADC {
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
    /* 0x30 */ virtual void unk_vt30();
    /* 0x34 */ virtual u8 unk_vt34();
    /* 0x38 */ virtual void unk_vt38();
    /* 0x3C */ virtual s32 unk_vt3C();

    u8 isActive() {
        switch (mCondition) {
            case 1:
                if (fn_802D6A9C()->unk_0x171) {
                    return TRUE;
                }
                return FALSE;
            case 2:
                if (!fn_802D6A9C()->unk_0x171) {
                    return TRUE;
                }
                return FALSE;
            case 0:
            default:
                if (unk_vt3C() <= 0) {
                    return TRUE;
                }
                return unk_vt34();
        }
    }

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x230 - 0x8];
    /* 0x230 */ s32 mStrength;
    /* 0x234 */ s32 mDirection;
    /* 0x238 */ s32 mCondition;
    /* 0x23C */ s32 mTimer;
    /* 0x240 */ UnkObject_0x240* unk_0x240;
    /* 0x244 */ UnkSound* mSound;
};

extern "C" {
void fn_80106ADC(UnkActor_80106ADC* self, s32 strength);
void fn_801F5930(UnkActor_80106ADC* self);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80106C84(UnkActor_80106ADC* self) {
    fn_801F5930(self);
    switch (self->mStrength) {
        case 0:
            if (self->isActive()) {
                if (self->unk_0x240 != NULL) {
                    self->unk_0x240->mFlags &= ~1;
                }
                self->mStrength = 1;
            }
            break;
        case 1:
            if (!self->isActive()) {
                if (self->unk_0x240 != NULL) {
                    self->unk_0x240->mFlags |= 1;
                }
                self->mStrength = 0;
            }
            if (self->mSound != NULL) {
                self->mSound->unk_vt14(0x50027);
            }
            fn_80106ADC(self, self->mStrength);
            break;
        case 2:
            fn_80106ADC(self, self->mStrength);
            break;
    }
    self->mTimer++;
}
#pragma cplusplus reset
