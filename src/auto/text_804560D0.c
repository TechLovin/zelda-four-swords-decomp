// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Passed by value; probably JAudio's JAISoundID. */
struct UnkSoundID {
    /* 0x0 */ u32 unk_0x0;
};

class UnkSoundInfo {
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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual u32 unkVirtual_0x50(UnkSoundID id);
};

struct UnkSound {
    UnkSoundID getID() const { return unk_0x18; }

    /* 0x00 */ u8 unk_0x0[0x18];
    /* 0x18 */ UnkSoundID unk_0x18;
};

struct UnkGlobal {
    UnkSoundInfo* getSoundInfo() const { return unk_0x40; }
    u32 getSoundFlags(UnkSoundID id) const { return unk_0x40->unkVirtual_0x50(id); }

    /* 0x00 */ u8 unk_0x0[0x40];
    /* 0x40 */ UnkSoundInfo* unk_0x40;
};

extern "C" UnkGlobal* lbl_8053AF80;
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_804560D0(void* self, UnkSound** sound) {
    UnkSoundInfo* info = lbl_8053AF80->getSoundInfo();
    if (info->unkVirtual_0x50((*sound)->getID()) & 0x8000) {
        return FALSE;
    }
    return TRUE;
}
#pragma cplusplus reset
