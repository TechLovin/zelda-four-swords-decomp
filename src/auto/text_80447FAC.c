// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
struct ResTIMG;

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
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();

    void show() { mVisible = true; }
    void hide() { mVisible = false; }
    bool isVisible() const { return mVisible; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ bool mVisible;
};

class J2DPicture : public J2DPane {
public:
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual void unkVirtual_0xC4();
    /* 0xC8 */ virtual void unkVirtual_0xC8();
    /* 0xCC */ virtual void unkVirtual_0xCC();
    /* 0xD0 */ virtual void unkVirtual_0xD0();
    /* 0xD4 */ virtual void unkVirtual_0xD4();
    /* 0xD8 */ virtual void unkVirtual_0xD8();
    /* 0xDC */ virtual void unkVirtual_0xDC();
    /* 0xE0 */ virtual void unkVirtual_0xE0();
    /* 0xE4 */ virtual void unkVirtual_0xE4();
    /* 0xE8 */ virtual void unkVirtual_0xE8();
    /* 0xEC */ virtual void unkVirtual_0xEC();
    /* 0xF0 */ virtual void unkVirtual_0xF0();
    /* 0xF4 */ virtual void unkVirtual_0xF4();
    /* 0xF8 */ virtual void unkVirtual_0xF8();
    /* 0xFC */ virtual void unkVirtual_0xFC();
    /* 0x100 */ virtual void unkVirtual_0x100();
    /* 0x104 */ virtual void unkVirtual_0x104();
    /* 0x108 */ virtual void unkVirtual_0x108();
    /* 0x10C */ virtual const ResTIMG* changeTexture(const char* name, u8 index);
    /* 0x110 */ virtual const ResTIMG* changeTexture(const ResTIMG* img, u8 index);
};

class UnkPane;
class UnkClass_8053AED0;

class UnkKokkoScreen {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ UnkPane* unk_0x08[4];
    /* 0x18 */ UnkPane* unk_0x18[4];
    /* 0x28 */ u8 unk_0x28[4]; /* number shown per player, up to 99 */
    /* 0x2C */ u8 unk_0x2C;    /* bit per player */
};

extern "C" {
extern const u64 lbl_804906A8[4][2][7]; /* pane tags: player, side */
extern const char* lbl_804B1C30[10];    /* texture names */
extern UnkClass_8053AED0* lbl_8053AED0;
extern const f32 lbl_80543DA0; /* 0.0f */

void fn_80402E08(UnkPane* self, f32 x, f32 y);
void* fn_804030C4(u32 type, const char* name); /* gets a resource from the archive */
f32 fn_8043D514(UnkClass_8053AED0* self);
f32 fn_8043D57C(UnkClass_8053AED0* self);
}
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma exceptions on

#pragma cplusplus on
extern "C" void fn_80447FAC(UnkKokkoScreen* self) {
    const ResTIMG* timg;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i < 2) {
            fn_80402E08(self->unk_0x08[i], lbl_80543DA0, fn_8043D514(lbl_8053AED0));
            fn_80402E08(self->unk_0x18[i], lbl_80543DA0, fn_8043D514(lbl_8053AED0));
        } else {
            fn_80402E08(self->unk_0x08[i], lbl_80543DA0, fn_8043D57C(lbl_8053AED0));
            fn_80402E08(self->unk_0x18[i], lbl_80543DA0, fn_8043D57C(lbl_8053AED0));
        }

        if (self->unk_0x2C & (u8)(1 << i)) {
            if (!self->mScreen->search(lbl_804906A8[i][0][6])->isVisible()) {
                self->mScreen->search(lbl_804906A8[i][0][6])->show();
                self->mScreen->search(lbl_804906A8[i][1][6])->show();
            }
        } else {
            if (self->mScreen->search(lbl_804906A8[i][0][6])->isVisible()) {
                self->mScreen->search(lbl_804906A8[i][0][6])->hide();
                self->mScreen->search(lbl_804906A8[i][1][6])->hide();
            }
        }

        if (self->mScreen->search(lbl_804906A8[i][0][6])->isVisible()) {
            if (self->unk_0x28[i] >= 100) {
                self->unk_0x28[i] = 99;
            }

            s32 tens = self->unk_0x28[i] / 10;
            s32 ones = self->unk_0x28[i] % 10;

            timg = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1C30[tens]);
            ((J2DPicture*)self->mScreen->search(lbl_804906A8[i][1][2]))->changeTexture(timg, 0);
            ((J2DPicture*)self->mScreen->search(lbl_804906A8[i][1][3]))->changeTexture(timg, 0);

            timg = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1C30[ones]);
            ((J2DPicture*)self->mScreen->search(lbl_804906A8[i][1][4]))->changeTexture(timg, 0);
            ((J2DPicture*)self->mScreen->search(lbl_804906A8[i][1][5]))->changeTexture(timg, 0);
        }
    }

    self->unk_0x2C = 0;
}
#pragma cplusplus reset
