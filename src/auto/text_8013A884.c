/* Functions from 0x8013A884 to 0x8013A8B0, found by decomp-toolkit. */
#include "common.h"

#pragma cplusplus on
/* JUtility::TColor */
struct JUTColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }
    JUTColor(const JUTColor& other) { set(other.toUInt32()); }

    u32 toUInt32() const { return *(u32*)&r; }
    void set(u32 color) { *(u32*)&r = color; }
    void set(u8 cR, u8 cG, u8 cB, u8 cA) {
        r = cR;
        g = cG;
        b = cB;
        a = cA;
    }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

struct UnkStruct_8053AB10_2C {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ JUTColor unk_0x04;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* __restrict unk_0x2C;
};

extern "C" UnkStruct_8053AB10* lbl_8053AB10;

extern "C" void fn_8013A884(const JUTColor* color) {
    lbl_8053AB10->unk_0x2C->unk_0x04.set(color->r, color->g, color->b, color->a);
}
#pragma cplusplus reset
