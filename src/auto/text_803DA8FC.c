// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
class JKRArchive;
class J2DScreen;

/* JGeometry::TVec2<f32> */
struct TVec2 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
};

/* JGeometry::TBox2<f32> */
struct TBox2 {
    /* 0x00 */ TVec2 i;
    /* 0x08 */ TVec2 f;
};

/* Class, slot and parameter names follow JSystem (inferred) */
class J2DPane {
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
    /* 0x3C */ virtual J2DPane* search(u64 tag);

    /* 0x04 */ u8 unk_0x04[0xB2 - 0x04];
    /* 0xB2 */ u8 mAlpha;
};

extern "C" {
extern void* lbl_804B04F8[];      /* UnkPressStartScreen vtable */
extern const char lbl_804774B4[]; /* "pressstart.blo" */
extern const f32 lbl_805435B0;

bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
TBox2* fn_80095FB4(J2DPane* self);
}

class J2DScreen {
public:
    J2DScreen(); /* fn_8009C4EC */

    J2DPane* search(u64 tag) { return ((J2DPane*)this)->search(tag); }

    /* 0x000 */ u8 unk_0x000[0x118];
}; // size 0x118

/* lbl_8053ADC8 (UnkStruct_8053ADC8 in text_803B7E64.c) */
class UnkPressStartScreen {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ J2DPane* unk_0x08;
    /* 0x0C */ J2DPane* unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ s16 unk_0x1C;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ JKRArchive* unk_0x20;
};

extern "C" UnkStruct_80529DEC lbl_80529DEC;
extern "C" UnkPressStartScreen* lbl_8053ADC8;
#pragma cplusplus reset

#pragma exceptions on

#pragma cplusplus on
extern "C" UnkPressStartScreen* fn_803DA8FC(UnkPressStartScreen* self) {
    self->mVtable = lbl_804B04F8;
    lbl_8053ADC8 = self;

    self->mScreen = new J2DScreen();
    fn_8009C69C(self->mScreen, lbl_804774B4, 0x1100000, lbl_80529DEC.unk_0x20);

    self->unk_0x08 = self->mScreen->search(0x7072737374727431ULL); /* prsstrt1 */
    self->unk_0x0C = self->mScreen->search(0x7072737374727432ULL); /* prsstrt2 */
    self->unk_0x10 = fn_80095FB4(self->unk_0x0C)->i.x;
    self->unk_0x14 = fn_80095FB4(self->unk_0x0C)->i.y;
    self->unk_0x1E = self->unk_0x08->mAlpha;
    self->unk_0x1F = self->unk_0x0C->mAlpha;
    self->unk_0x1C = 0;
    self->unk_0x20 = 0;
    self->unk_0x18 = lbl_805435B0;
    self->unk_0x21 = 0;
    return self;
}
#pragma cplusplus reset
