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

struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
};

struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderMode;
};

class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
}; // size 0x4

/* Same class as UnkSoundObject_8040E720 (text_8040E720.c) */
class UnkSoundObject_8040E720 {
public:
    /* 0x0 */ u8 pad_0x0[0x8];

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void startSound(JAISoundID id);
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
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    f32 getInitPosY() { return mInitPosY; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mInitPosX;
    /* 0x0C */ f32 mInitPosY;
    /* 0x10 */ u8 unk_0x10[0x22 - 0x10];
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ u8 unk_0x24[0x2];
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ u8 mInitAlpha;
};

/* same object as in text_8040B388.c */
struct UnkStruct_8040B388 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ J2DPane* mScreen;
    /* 0x014 */ u8 unk_0x014[0x208 - 0x14];
    /* 0x208 */ UnkPaneAnm* unk_0x208[8]; /* by index */
    /* 0x228 */ u8 unk_0x228[0x2C8 - 0x228];
    /* 0x2C8 */ UnkSoundObject_8040E720* mSoundObject;
    /* 0x2CC */ u8 unk_0x2CC[0x340 - 0x2CC];
    /* 0x340 */ s32 mIndex;
    /* 0x344 */ u8 unk_0x344[0x350 - 0x344];
    /* 0x350 */ s32 unk_0x350; /* state */
    /* 0x354 */ u8 unk_0x354[0x380 - 0x354];
    /* 0x380 */ s32 unk_0x380; /* frame counter */
    /* 0x384 */ u8 unk_0x384[0x38C - 0x384];
    /* 0x38C */ s32 unk_0x38C; /* flags, 4 bits per index */
    /* 0x390 */ u8 unk_0x390[0x3AC - 0x390];
    /* 0x3AC */ f32 unk_0x3AC;
    /* 0x3B0 */ f32 unk_0x3B0;
    /* 0x3B4 */ u8 unk_0x3B4[0x3B8 - 0x3B4];
    /* 0x3B8 */ f32 unk_0x3B8;
    /* 0x3BC */ u8 unk_0x3BC[0x428 - 0x3BC];
    /* 0x428 */ s16 unk_0x428; /* step of the state */
    /* 0x42A */ u8 unk_0x42A[0x662 - 0x42A];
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
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern void* lbl_8053AEC4; /* global instance */
extern UnkStruct_8050EC80 lbl_8050EC80; /* the save data */
extern const u64 lbl_8048C4F8[27]; /* pane tags */
extern const s16 lbl_80543890[4]; /* 0, 1, 2, 1: vertical shake by frame */

TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
BOOL fn_8042EDAC(void* self, s32 messageId, u8 number);
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderMode->efbHeight;
}

static inline void setEntryBit(u8 bit) {
    lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x66 |= bit;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8040B5A0(UnkStruct_8040B388* self) {
    self->unk_0x380++;
    s32 frame = self->unk_0x380 % 36 / 9;

    switch (self->unk_0x428) {
        case 0: {
            self->unk_0x3B8 += 2.0f;
            if (self->unk_0x3B8 >= self->unk_0x208[self->mIndex]->getInitPosY()) {
                self->unk_0x3B8 = self->unk_0x208[self->mIndex]->getInitPosY();
                self->unk_0x208[self->mIndex]->unk_0x22 = 0;
                fn_80402E08(self->unk_0x208[self->mIndex], 0.0f, 0.0f);
                self->unk_0x428 = 1;
                self->mSoundObject->startSound(0x30081);
            } else {
                f32 offset = self->unk_0x3B8 - self->unk_0x208[self->mIndex]->getInitPosY();
                fn_80402E08(self->unk_0x208[self->mIndex], 0.0f,
                            offset + lbl_80543890[frame] * getEfbHeight(lbl_8053A980) / 192.0f);
            }

            self->unk_0x3AC = self->unk_0x208[self->mIndex]->mPane->mGlobalBounds.x0 +
                              self->unk_0x208[self->mIndex]->mPane->getWidth() / 2.0f;
            J2DPane* pane = self->unk_0x208[self->mIndex]->mPane;
            self->unk_0x3B0 = self->unk_0x3B8 + fn_80095FB4(self->mScreen->search(lbl_8048C4F8[self->mIndex]))->y0 +
                              pane->getHeight() / 2.0f;
            break;
        }
        case 1: {
            self->unk_0x3B8 -= 2.0f;
            if (self->unk_0x3B8 <= self->unk_0x208[self->mIndex]->getInitPosY() - 400.0f) {
                setEntryBit(1 << self->mIndex);
                if (self->mIndex == 7) {
                    self->unk_0x38C |= 1 << (self->mIndex * 4 + 1);
                } else {
                    self->unk_0x38C |= 1 << (self->mIndex * 4 + 2);
                }
                self->unk_0x428 = 0;
                self->unk_0x662 = 1;
                fn_8042EDAC(lbl_8053AEC4, 0x24F, 0);
                self->unk_0x350 = 0x12;
            }

            f32 offset = self->unk_0x3B8 - self->unk_0x208[self->mIndex]->getInitPosY();
            self->unk_0x3AC = self->unk_0x208[self->mIndex]->mPane->mGlobalBounds.x0 +
                              self->unk_0x208[self->mIndex]->mPane->getWidth() / 2.0f;
            J2DPane* pane = self->unk_0x208[self->mIndex]->mPane;
            self->unk_0x3B0 = offset + (self->unk_0x3B8 + fn_80095FB4(self->mScreen->search(lbl_8048C4F8[self->mIndex]))->y0 +
                                        pane->getHeight() / 2.0f);
            break;
        }
    }
}
#pragma cplusplus reset
