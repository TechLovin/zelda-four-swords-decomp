// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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
    /* 0x24 */ virtual void setAlpha(u8 alpha);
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
    bool isVisible() { return mVisible; }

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

// Same object as in text_80421A34.c (inferred)
struct UnkScreen_80421A34 {
    /* 0x000 */ u8 unk_0x000[0x2C];
    /* 0x02C */ J2DPane* unk_0x02C[4]; // screen per player
    /* 0x03C */ u8 unk_0x03C[0x208 - 0x3C];
    /* 0x208 */ s16 unk_0x208[4]; // per player, counts down to 0
    /* 0x210 */ u8 unk_0x210[0x25E - 0x210];
    /* 0x25E */ u8 mShownSeconds[4]; // per player, 0 if no time is shown
};

extern "C" {
extern const u64 lbl_8048F158[6];    // pane tags: shadow and digit, first and second place, then two more
extern const char* lbl_804B1434[10]; // texture names of the digits

s32 fn_8022EA0C(s32 player); /* the player whose turn it is in this player's group */
s32 fn_802366CC(s32 player); /* frames left */
void* fn_804030C4(u32 type, const char* name); /* gets a resource from the archive */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80421D78(UnkScreen_80421A34* self, s32 player) {
    if (fn_802366CC(fn_8022EA0C(player)) > 0 && fn_802366CC(fn_8022EA0C(player)) < 300) {
        s32 seconds = fn_802366CC(fn_8022EA0C(player)) / 60 + 1;

        if (seconds != self->mShownSeconds[player]) {
            if (seconds > 99) {
                seconds = 99;
            }
            if (seconds < 0) {
                seconds = 0;
            }

            if (seconds < 10) {
                const ResTIMG* timg = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1434[seconds]);
                ((J2DPicture*)self->unk_0x02C[player]->search(lbl_8048F158[0]))->changeTexture(timg, 0);
                ((J2DPicture*)self->unk_0x02C[player]->search(lbl_8048F158[1]))->changeTexture(timg, 0);

                if (self->unk_0x02C[player]->search(lbl_8048F158[2])->isVisible() == true) {
                    self->unk_0x02C[player]->search(lbl_8048F158[2])->hide();
                    self->unk_0x02C[player]->search(lbl_8048F158[3])->hide();
                }
            } else {
                const ResTIMG* timg = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1434[seconds / 10]);
                ((J2DPicture*)self->unk_0x02C[player]->search(lbl_8048F158[0]))->changeTexture(timg, 0);
                ((J2DPicture*)self->unk_0x02C[player]->search(lbl_8048F158[1]))->changeTexture(timg, 0);

                timg = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1434[seconds % 10]);
                ((J2DPicture*)self->unk_0x02C[player]->search(lbl_8048F158[2]))->changeTexture(timg, 0);
                ((J2DPicture*)self->unk_0x02C[player]->search(lbl_8048F158[3]))->changeTexture(timg, 0);

                if (self->unk_0x02C[player]->search(lbl_8048F158[2])->isVisible() == false) {
                    self->unk_0x02C[player]->search(lbl_8048F158[2])->show();
                    self->unk_0x02C[player]->search(lbl_8048F158[3])->show();
                }
            }
            self->mShownSeconds[player] = seconds;
        }
    } else {
        self->mShownSeconds[player] = 0;
    }

    if (self->unk_0x208[player] > 0) {
        self->unk_0x208[player]--;
    }
}
#pragma cplusplus reset
