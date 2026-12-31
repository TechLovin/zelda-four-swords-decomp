// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

    /* 0x004 */ u8 unk_0x4[0x8C];
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x94[0x1C];
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x17C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 mState;
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ u8 unk_0x23C[4];
    /* 0x240 */ UnkActor* mParent;
    /* 0x244 */ u8 unk_0x244[2];
    /* 0x246 */ u8 mSubState;
    /* 0x247 */ u8 unk_0x247;
    /* 0x248 */ u8 unk_0x248;
    /* 0x249 */ u8 unk_0x249[3];
    /* 0x24C */ u16 mDelay;
    /* 0x24E */ u8 unk_0x24E[0x5F];
    /* 0x2AD */ u8 unk_0x2AD;
};

extern "C" {
void fn_800F8BAC(UnkActor* self);
void fn_800F9170(UnkActor* self);
void fn_800F953C(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
}
#pragma cplusplus reset
