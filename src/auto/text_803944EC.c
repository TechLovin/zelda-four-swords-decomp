// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern const f32 lbl_805431DC; /* 0.0f */

typedef struct FontSize {
    f32 mSizeX;
    f32 mSizeY;
} FontSize;

typedef struct TextPane TextPane;

typedef struct PaneVtbl {
    u8 pad0[0x3C];
    TextPane* (*search)(void* self, u64 tag);
} PaneVtbl;

struct TextPane {
    PaneVtbl* vtbl;
    u8 pad4[0x114];
    f32 mLineSpace; /* 0x118 */
    f32 mFontSizeX; /* 0x11C */
    f32 mFontSizeY; /* 0x120 */
};

typedef struct Screen {
    PaneVtbl* vtbl;
} Screen;

typedef struct MessageWindow {
    u8 pad0[0x7C];
    f32 unk7C;
    f32 unk80;
    u8 pad84[0x2C8 - 0x84];
    f32 unk2C8;
} MessageWindow;

typedef struct MessageText {
    u8 pad0[0x14];
    MessageWindow* mWindow; /* 0x14 */
    u8 pad18[8];
    Screen* mScreen; /* 0x20 */
    u8 pad24[0x3C];
    FontSize mFontSize; /* 0x60 */
    u8 pad68[0x48];
    f32 mLineSpace; /* 0xB0 */
    f32 mScale;     /* 0xB4 */
} MessageText;

static inline void TextPane_setFontSize(TextPane* self, FontSize size) {
    self->mFontSizeX = size.mSizeX > lbl_805431DC ? size.mSizeX : lbl_805431DC;
    self->mFontSizeY = size.mSizeY > lbl_805431DC ? size.mSizeY : lbl_805431DC;
}

static inline void TextPane_setLineSpace(TextPane* self, f32 space) {
    self->mLineSpace = space;
}

