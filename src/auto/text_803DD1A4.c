// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct J2DPaneC J2DPaneC;

/* Slot and member names follow JSystem (inferred) */
typedef struct J2DPaneVtbl {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void (*setAlpha)(J2DPaneC* self, u8 alpha);
    /* 0x28 */ u8 unk_0x28[0x3C - 0x28];
    /* 0x3C */ J2DPaneC* (*search)(J2DPaneC* self, u64 tag);
} J2DPaneVtbl;

struct J2DPaneC {
    /* 0x00 */ J2DPaneVtbl* vtbl;
};

#pragma cplusplus on
#pragma exceptions on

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
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ f32 unk_0x08;
};

/* Same class as UnkSelectScreen in text_803DD3E0.c */
struct UnkSelectScreen {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ u8 unk_0x08[0x50 - 0x8];
    /* 0x50 */ UnkPane* unk_0x50;
    /* 0x54 */ UnkPane* unk_0x54;
    /* 0x58 */ UnkPane* unk_0x58;
    /* 0x5C */ u8 unk_0x5C[0x80 - 0x5C];
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s32 unk_0x84;
    /* 0x88 */ s32 mMoveFrame;
    /* 0x8C */ s32 mColorFrame;
    /* 0x90 */ u8 unk_0x90[0xA2 - 0x90];
    /* 0xA2 */ u8 mCursorAlpha;
};

extern "C" {
extern const f32 lbl_805435E8; /* 1.0f */
extern const f32 lbl_805435F8;
extern const f32 lbl_805435FC;
extern const f32 lbl_80543600;
extern const f32 lbl_80543604;

void fn_80402E08(UnkPane* self, f32 x, f32 y);
}

static inline void setCursorAlpha(UnkSelectScreen* self, f32 ratio) {
    self->mScreen->search('Paccur01')->setAlpha(self->mCursorAlpha * ratio);
    self->mScreen->search('Paccur02')->setAlpha(self->mCursorAlpha * ratio);
}

static inline f32 getColorRatio(UnkSelectScreen* self) {
    f32 ratio;

    if (self->mColorFrame < 30) {
        ratio = (f32)(self->mColorFrame * self->mColorFrame) / lbl_805435F8;
    } else {
        ratio = lbl_805435E8 - (f32)((self->mColorFrame - 30) * (self->mColorFrame - 30)) / lbl_805435F8;
    }
    return ratio;
}

static inline f32 getMoveOffset(UnkSelectScreen* self) {
    s32 frame;
    s32 moveFrame;

    moveFrame = self->mMoveFrame;
    frame = 10 - moveFrame;
    if (moveFrame < 5) {
        frame = moveFrame;
    }
    return lbl_805435FC * (f32)(frame * frame) / lbl_80543600;
}

#pragma exceptions reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma exceptions on
extern "C" void fn_803DD1A4(UnkSelectScreen* self) {
    f32 ratio;
    f32 offset;
    s32 frame;
    s32 moveFrame;

    if (self->mColorFrame < 30) {
        ratio = (f32)(self->mColorFrame * self->mColorFrame) / lbl_805435F8;
    } else {
        ratio = lbl_805435E8 - (f32)((self->mColorFrame - 30) * (self->mColorFrame - 30)) / lbl_805435F8;
    }

    moveFrame = self->mMoveFrame;
    frame = 10 - moveFrame;
    if (moveFrame < 5) {
        frame = moveFrame;
    }
    offset = lbl_805435FC * (f32)(frame * frame) / lbl_80543600;

    if (self->unk_0x80 == 0) {
        fn_80402E08(self->unk_0x50, lbl_80543604, offset);
        fn_80402E08(self->unk_0x54, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x58, lbl_80543604, offset);
    } else {
        fn_80402E08(self->unk_0x50, lbl_80543604, lbl_80543604);
        fn_80402E08(self->unk_0x54, lbl_80543604, offset);
        fn_80402E08(self->unk_0x58, self->unk_0x54->unk_0x08 - self->unk_0x50->unk_0x08, offset);
    }

    setCursorAlpha(self, ratio);
}
#pragma exceptions reset
#pragma cplusplus reset
