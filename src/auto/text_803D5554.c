// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void resize(f32 width, f32 height);
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ bool mVisible;
};

/* A layout pane and its movement (see fn_80402940). */
class UnkPane {
public:
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x22 - 0x08];
    /* 0x22 */ s16 mMoveTimer;
    /* 0x24 */ s16 mScaleTimer;
    /* 0x26 */ s16 mAlphaTimer;
};

struct UnkSelectWindow;

class UnkClass_803D5090 {
public:
    /* 0x0000 */ u8 unk_0x0000[0x14];
    /* 0x0014 */ UnkPane* unk_0x14;
    /* 0x0018 */ UnkPane* unk_0x18;
    /* 0x001C */ UnkPane* unk_0x1C[2];
    /* 0x0024 */ UnkPane* unk_0x24;
    /* 0x0028 */ UnkPane* unk_0x28;
    /* 0x002C */ UnkPane* unk_0x2C[8];
    /* 0x004C */ UnkPane* unk_0x4C;
    /* 0x0050 */ s32 unk_0x50;
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x0058[0x78 - 0x58];
    /* 0x0078 */ s32 unk_0x78;
    /* 0x007C */ s32 unk_0x7C;
    /* 0x0080 */ s16 unk_0x80;
    /* 0x0082 */ s16 unk_0x82;
    /* 0x0084 */ s16 mTimer;
    /* 0x0086 */ s16 unk_0x86;
    /* 0x0088 */ u8 unk_0x88;
    /* 0x0089 */ u8 unk_0x0089[0x1B4 - 0x89];
    /* 0x01B4 */ u8 unk_0x01B4;
    /* 0x01B5 */ u8 unk_0x01B5[0x216C - 0x1B5];
    /* 0x216C */ u8 mState;
    /* 0x216D */ u8 mNextState;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F;
    /* 0x2170 */ u8 unk_0x2170;
    /* 0x2171 */ u8 unk_0x2171;
    /* 0x2172 */ u8 unk_0x2172;
    /* 0x2173 */ u8 mWindowAlpha;
    /* 0x2174 */ u8 mWindowState;
    /* 0x2175 */ u8 unk_0x2175;
    /* 0x2176 */ u8 unk_0x2176;
    /* 0x2177 */ u8 unk_0x2177;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x243];
    /* 0x243 */ u8 unk_0x243; // one bit per player
}; // only the start is known

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkSelectWindow* lbl_8053AEC0;
extern const f32 lbl_805434C0;
extern f32 lbl_805434D0; // not const: the original reloads it in the loop
extern const f32 lbl_805434D4;
extern const f32 lbl_805434E8;
extern const f32 lbl_805434F0;

void fn_803D49A4(UnkClass_803D5090* self);
void fn_80402CE0(UnkPane* self, f32 scaleX, f32 scaleY);
void fn_80402E08(UnkPane* self, f32 x, f32 y);
void fn_804310CC(UnkSelectWindow* self);
}

/* Scales the pane by the same factor both ways */
static inline void UnkPane_setScale(UnkPane* self, f32 scale) {
    fn_80402CE0(self, scale, scale);
}

extern "C" void fn_803D5554(UnkClass_803D5090* self) {
    s32 i;

    fn_804310CC(lbl_8053AEC0);
    self->unk_0x54 = 0;
    self->unk_0x50 = 0;
    self->unk_0x216E = 0;
    self->unk_0x78 = 0;
    self->unk_0x88 = 0;
    self->unk_0x2170 = 0;
    self->unk_0x2171 = 0;
    self->unk_0x7C = -1;
    self->mTimer = 0;
    self->unk_0x216F = 0;
    self->unk_0x80 = 0;
    self->unk_0x82 = 0;
    self->unk_0x86 = 0;
    self->mWindowState = 0;
    self->mWindowAlpha = 0;
    self->unk_0x2177 = 0;
    self->unk_0x2175 = 0;
    self->unk_0x01B4 = 0;
    self->unk_0x2170 = 0;
    self->unk_0x54 = 123;
    self->unk_0x2177 = 1;
    self->mState = 2;

    self->unk_0x14->mPane->setAlpha(0);
    self->unk_0x14->mAlphaTimer = 0;
    fn_80402E08(self->unk_0x18, lbl_805434C0, lbl_805434F0);
    self->unk_0x18->mMoveTimer = 0;
    for (i = 0; i < 2; i++) {
        fn_80402E08(self->unk_0x1C[i], lbl_805434C0, lbl_805434D4);
        self->unk_0x1C[i]->mMoveTimer = 0;
    }
    fn_80402E08(self->unk_0x24, lbl_805434C0, lbl_805434E8);
    self->unk_0x24->mMoveTimer = 0;
    self->unk_0x28->mPane->mVisible = FALSE;
    for (i = 0; i < 8; i++) {
        fn_80402CE0(self->unk_0x2C[i], lbl_805434D0, lbl_805434D0);
        self->unk_0x2C[i]->mScaleTimer = 0;
        self->unk_0x2C[i]->mPane->setAlpha(0);
        self->unk_0x2C[i]->mAlphaTimer = 0;
    }
    fn_803D49A4(self);
    lbl_80529DEC.unk_0x243 = 0;
}
