// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

class UnkScreen_80408114 {
public:
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ J2DPane* mScreen;
    /* 0x010 */ u8 unk_0x010[0x340 - 0x10];
    /* 0x340 */ s32 unk_0x340; // selected area
    /* 0x344 */ s32 unk_0x344; // previously selected area
    /* 0x348 */ u8 unk_0x348[0x350 - 0x348];
    /* 0x350 */ s32 mState;
    /* 0x354 */ u8 unk_0x354[0x40E - 0x354];
    /* 0x40E */ s16 mAreaTimers[8];
};

extern "C" {
extern const u64 lbl_8048C2B8[8]; /* pane tags 'Pwarea01' - 'Pwarea08' */
}
#pragma cplusplus reset
