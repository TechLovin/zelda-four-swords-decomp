// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

class UnkScreen_80411A94 {
public:
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ J2DPane* mScreen;
    /* 0x014 */ u8 unk_0x014[0x637];
    /* 0x64B */ u8 mAlpha[2];
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80411A94(UnkScreen_80411A94* self, f32 rate) {
    self->mScreen->search('Ttlv11')->setAlpha(self->mAlpha[0] * rate);
    self->mScreen->search('Ttlv12')->setAlpha(self->mAlpha[1] * rate);
    self->mScreen->search('Ttlv13')->setAlpha(self->mAlpha[0] * (1.0f - rate));
    self->mScreen->search('Ttlv14')->setAlpha(self->mAlpha[1] * (1.0f - rate));
}
#pragma cplusplus reset
