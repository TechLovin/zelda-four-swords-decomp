// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);

    f32 getWidth() { return mBounds.x1 - mBounds.x0; }
    f32 getHeight() { return mBounds.y1 - mBounds.y0; }

    /* 0x04 */ u8 unk_0x04[0x20 - 0x4];
    /* 0x20 */ TBox2 mBounds;
    /* 0x30 */ TBox2 mGlobalBounds;
    /* 0x40 */ u8 unk_0x40[0xB0 - 0x40];
    /* 0xB0 */ u8 mVisible;
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    f32 getInitPosY() { return mInitPosY; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mInitPosX;
    /* 0x0C */ f32 mInitPosY;
    /* 0x10 */ u8 unk_0x10[0x26 - 0x10];
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ u8 mInitAlpha;
};

/* see fn_804446A4 */
struct UnkClass_804446A4 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ u8 unk_0x4C;
    /* 0x4D */ u8 mState;
};

/* same object as in text_8040B388.c */
struct UnkStruct_8040B388 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ UnkClass_804446A4* unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x10 - 0x8];
    /* 0x010 */ J2DPane* mScreen;
    /* 0x014 */ u8 unk_0x014[0x208 - 0x14];
    /* 0x208 */ UnkPaneAnm* unk_0x208[8]; /* by index */
    /* 0x228 */ u8 unk_0x228[0x278 - 0x228];
    /* 0x278 */ UnkPaneAnm* unk_0x278[15];
    /* 0x2B4 */ u8 unk_0x2B4[0x340 - 0x2B4];
    /* 0x340 */ s32 mIndex;
    /* 0x344 */ u8 unk_0x344[0x350 - 0x344];
    /* 0x350 */ s32 unk_0x350; /* state */
    /* 0x354 */ u8 unk_0x354[0x380 - 0x354];
    /* 0x380 */ s32 unk_0x380;
    /* 0x384 */ u8 unk_0x384[0x38C - 0x384];
    /* 0x38C */ s32 unk_0x38C; /* flags, 4 bits per index */
    /* 0x390 */ u8 unk_0x390[0x3AC - 0x390];
    /* 0x3AC */ f32 unk_0x3AC;
    /* 0x3B0 */ f32 unk_0x3B0;
    /* 0x3B4 */ u8 unk_0x3B4[0x3B8 - 0x3B4];
    /* 0x3B8 */ f32 unk_0x3B8;
    /* 0x3BC */ u8 unk_0x3BC[0x428 - 0x3BC];
    /* 0x428 */ s16 unk_0x428;
    /* 0x42A */ u8 unk_0x42A[0x658 - 0x42A];
    /* 0x658 */ u8 unk_0x658;
    /* 0x659 */ u8 unk_0x659[0x65D - 0x659];
    /* 0x65D */ u8 unk_0x65D;
    /* 0x65E */ u8 unk_0x65E[0x662 - 0x65E];
    /* 0x662 */ u8 unk_0x662;
};

/* where the 0xC8-byte entries start is a guess */
struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x66];
    /* 0x66 */ u8 unk_0x66; /* one bit per index */
    /* 0x67 */ u8 unk_0x67[0xC8 - 0x67];
}; // size 0xC8

struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
};

extern "C" {
extern void* lbl_8053AEC4; /* global instance */
extern UnkStruct_8050EC80 lbl_8050EC80; /* the save data */
extern const u64 lbl_8048C4F8[27]; /* pane tags */
extern const f32 lbl_80543898; /* 0.0f */
extern const f32 lbl_805438C8; /* 0.5f */
extern const f32 lbl_80543970; /* 400.0f */

TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
BOOL fn_8042EDAC(void* self, s32 messageId, u8 number);
bool fn_804446A4(UnkClass_804446A4* self);
}

static inline void setEntryBit(u8 bit) {
    lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x66 |= bit;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8040B93C(UnkStruct_8040B388* self) {
    int i;

    if (fn_804446A4(self->unk_0x004)) {
        if (self->unk_0x004->unk_0x4C == 0) {
            self->unk_0x380 = 0;
            self->unk_0x428 = 0;
            self->unk_0x208[self->mIndex]->mPane->mVisible = 1;
            self->unk_0x208[self->mIndex]->mPane->setAlpha(self->unk_0x208[self->mIndex]->mInitAlpha);
            self->unk_0x3B8 = self->unk_0x208[self->mIndex]->getInitPosY() - 400.0f;
            f32 offset = self->unk_0x3B8 - self->unk_0x208[self->mIndex]->getInitPosY();
            fn_80402E08(self->unk_0x208[self->mIndex], 0.0f, offset);

            self->unk_0x3AC = self->unk_0x208[self->mIndex]->mPane->mGlobalBounds.x0 +
                              self->unk_0x208[self->mIndex]->mPane->getWidth() / 2.0f;
            J2DPane* pane = self->unk_0x208[self->mIndex]->mPane;
            self->unk_0x3B0 = offset + (self->unk_0x3B8 + fn_80095FB4(self->mScreen->search(lbl_8048C4F8[self->mIndex]))->y0 +
                                        pane->getHeight() / 2.0f);

            if (self->unk_0x662 == 0) {
                self->unk_0x350 = 0x11;
            } else {
                fn_80402E08(self->unk_0x208[self->mIndex], 0.0f, 0.0f);
                setEntryBit(1 << self->mIndex);
                if (self->mIndex == 7) {
                    self->unk_0x38C |= 1 << (self->mIndex * 4 + 1);
                } else {
                    self->unk_0x38C |= 1 << (self->mIndex * 4 + 2);
                }
                fn_8042EDAC(lbl_8053AEC4, 0x24F, 0);
                self->unk_0x350 = 0x12;
            }
        } else if (self->unk_0x658 != 0) {
            self->unk_0x658 = 0;
            self->unk_0x350 = 0x15;
        } else {
            if (self->unk_0x65D == 0) {
                for (i = 0; i < 15; i++) {
                    self->unk_0x278[i]->unk_0x26 = 0;
                    self->unk_0x65D = 1;
                }
            }
            self->unk_0x350 = 0xF;
        }
    }
}
#pragma cplusplus reset
