// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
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

    void hide() { mVisible = false; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x4];
    /* 0xB0 */ bool mVisible;
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    void setUnk20(s16 value) { unk_0x20 = value; }
    void setUnk22(s16 value) { unk_0x22 = value; }
    void setUnk24(s16 value) { unk_0x24 = value; }
    void setUnk26(s16 value) { unk_0x26 = value; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x20 - 0x8];
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ s16 unk_0x24;
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ u8 mInitAlpha;
};

/* same object as in text_8040B93C.c */
struct UnkStruct_8040B388 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ J2DPane* mScreen;
    /* 0x014 */ u8 unk_0x014[0x28 - 0x14];
    /* 0x028 */ UnkPaneAnm* mAreas[8][5];
    /* 0x0C8 */ UnkPaneAnm* unk_0x0C8[3];
    /* 0x0D4 */ UnkPaneAnm* unk_0x0D4[18];
    /* 0x11C */ u8 unk_0x11C[0x128 - 0x11C];
    /* 0x128 */ UnkPaneAnm* unk_0x128[8 * 4]; /* 4 per index */
    /* 0x1A8 */ UnkPaneAnm* unk_0x1A8[8 * 3]; /* 3 per index */
    /* 0x208 */ UnkPaneAnm* unk_0x208[8]; /* by index */
    /* 0x228 */ UnkPaneAnm* unk_0x228[6];
    /* 0x240 */ u8 unk_0x240[0x340 - 0x240];
    /* 0x340 */ s32 mIndex;
    /* 0x344 */ u8 unk_0x344[0x350 - 0x344];
    /* 0x350 */ s32 unk_0x350; /* state */
    /* 0x354 */ u8 unk_0x354[0x38C - 0x354];
    /* 0x38C */ s32 unk_0x38C; /* flags, 4 bits per index */
    /* 0x390 */ u8 unk_0x390[0x41E - 0x390];
    /* 0x41E */ s16 unk_0x41E;
    /* 0x420 */ u8 unk_0x420[0x641 - 0x420];
    /* 0x641 */ u8 unk_0x641; /* alpha */
    /* 0x642 */ u8 unk_0x642[0x668 - 0x642];
    /* 0x668 */ s32 unk_0x668;
};

extern "C" {
extern void* lbl_8053AF80; /* global instance */
extern const u64 lbl_8048C2F8[64]; /* pane tags 'Ppoint01' - 'Ppoint64' */
extern const f32 lbl_80543898; /* 0.0f */
extern const f32 lbl_805438C0; /* -150.0f */

void fn_804023D0(UnkPaneAnm* self, J2DPane* pane, u8 alpha);
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

static inline void resetPanes(UnkStruct_8040B388* self) {
    for (int i = 0; i < 3; i++) {
        self->unk_0x0C8[i]->unk_0x20 = 0;
        self->unk_0x0C8[i]->unk_0x22 = 0;
        self->unk_0x0C8[i]->unk_0x24 = 0;
        self->unk_0x0C8[i]->unk_0x26 = 0;
    }
    for (int i = 0; i < 18; i++) {
        self->unk_0x0D4[i]->unk_0x20 = 0;
        self->unk_0x0D4[i]->unk_0x22 = 0;
        self->unk_0x0D4[i]->unk_0x24 = 0;
        self->unk_0x0D4[i]->unk_0x26 = 0;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80404648(UnkStruct_8040B388* self) {
    int i;

    if (self->unk_0x38C & 0x10) {
        for (i = 0; i < 3; i++) {
            self->unk_0x0C8[i]->unk_0x20 = 0;
            self->unk_0x0C8[i]->unk_0x22 = 0;
            self->unk_0x0C8[i]->unk_0x24 = 0;
            self->unk_0x0C8[i]->unk_0x26 = 0;
        }
        for (; i < 21; i++) {
            self->unk_0x0C8[i]->unk_0x20 = 0;
            self->unk_0x0C8[i]->unk_0x22 = 0;
            self->unk_0x0C8[i]->unk_0x24 = 0;
            self->unk_0x0C8[i]->unk_0x26 = 0;
        }
        for (i = 0; i < 6; i++) {
            self->unk_0x228[i]->unk_0x22 = 0;
        }
        self->unk_0x41E = 0;

        if (self->mIndex <= 7) {
            for (i = self->mIndex * 4; i < self->mIndex * 4 + 4; i++) {
                self->unk_0x128[i]->unk_0x26 = 0;
                self->unk_0x128[i]->mPane->setAlpha(0);
                fn_804023D0(self->unk_0x128[i], self->mScreen->search(lbl_8048C2F8[i * 2 + 1]), self->unk_0x641);
            }
            for (i = self->mIndex * 3; i < self->mIndex * 3 + 3; i++) {
                self->unk_0x1A8[i]->unk_0x26 = 0;
                self->unk_0x1A8[i]->mPane->setAlpha(0);
            }
            self->unk_0x208[self->mIndex]->unk_0x26 = 0;
            self->unk_0x208[self->mIndex]->mPane->setAlpha(0);
        }

        for (i = 0; i < 8; i++) {
            fn_80402E08(self->mAreas[i][0], lbl_805438C0, lbl_80543898);
            self->mAreas[i][0]->unk_0x20 = 0;
            for (int j = 0; j < 3; j++) {
                self->mAreas[i][j]->mPane->setAlpha(0);
                self->mAreas[i][j]->unk_0x26 = 0;
            }
        }

        self->mScreen->search('Ndata10')->hide();
        self->unk_0x350 = 0x13;
    } else {
        self->unk_0x668 = 4;
        fn_80458880(lbl_8053AF80, 11, -1);
    }
}
#pragma cplusplus reset
