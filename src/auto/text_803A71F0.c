// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct JUTColor : public GXColor {
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }

    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

// Probably JFWDisplay: same place for the clear color.
struct UnkStruct_8053AA48 {
    void setClearColor(JUTColor color) { mClearColor.set(color.r, color.g, color.b, color.a); }

    u8 unk_0x00[0x8];
    JUTColor mClearColor; // 0x08
};

struct UnkStruct_8053AB10 {
    u8 unk_0x00[0x10];
    s32 unk_0x10;
};

struct UnkStruct_803A71F0 {
    s32 unk_0x00;
    s32 unk_0x04;
};

struct UnkStruct_80440EE8;

extern "C" {
extern UnkStruct_8053AA48* lbl_8053AA48;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_80440EE8* lbl_8053AED8;
extern const f32 lbl_80543370;

void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(s32, s32, f32, f32);
void fn_80440EE8(UnkStruct_80440EE8*);
}

extern "C" void fn_803A71F0(UnkStruct_803A71F0* self) {
    lbl_8053AA48->setClearColor(JUTColor(0, 0, 0, 0));
    fn_8013B490(lbl_8053AB10);
    fn_8009D340(self->unk_0x04, lbl_8053AB10->unk_0x10, lbl_80543370, lbl_80543370);
    fn_80440EE8(lbl_8053AED8);
}
