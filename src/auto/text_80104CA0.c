// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkClass_80105068 {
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
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ u8 pad_0x004[0x8C];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 pad_0x094[0x19C];
    /* 0x230 */ s32 unk_0x230[4]; /* flag ids, 0 for none */
    /* 0x240 */ s32 unk_0x240;    /* how the flags are combined: 0 all, 1 any, 2 some but not all */
    /* 0x244 */ s32 unk_0x244;    /* nonzero: stays on once it was turned on */
    /* 0x248 */ u16 mTimer;
    /* 0x24A */ u16 mFrame;
    /* 0x24C */ u8 unk_0x24C; /* a sound is pending */
    /* 0x24D */ u8 unk_0x24D; /* frames since 0x24C was set */
    /* 0x24E */ u8 unk_0x24E;
    /* 0x24F */ u8 mState;
};

extern "C" {
bool fn_80104EB0(UnkClass_80105068* self);
void fn_801F0D20(UnkClass_80105068* self, u32 soundId);
u8 fn_80230534(s32 index);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
}
#pragma cplusplus reset
