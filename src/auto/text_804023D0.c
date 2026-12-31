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

    u8 getAlpha() const { return mAlpha; }

    /* 0x04 */ u8 unk_0x04[0xB2 - 0x04];
    /* 0xB2 */ u8 mAlpha;
};

class UnkPane {
public:
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x28 - 0x08];
    /* 0x28 */ u8 mInitAlpha;
};

/* Sets a pane's alpha, scaled by how far this pane has faded from its initial alpha */
extern "C" void fn_804023D0(UnkPane* self, J2DPane* pane, u8 alpha) {
    pane->setAlpha(alpha * ((f32)self->mPane->getAlpha() / (f32)self->mInitAlpha));
}
#pragma cplusplus reset
