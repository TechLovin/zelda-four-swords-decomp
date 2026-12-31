/* Functions from 0x800A68D4 to 0x800BB5F0, found by decomp-toolkit. */
#include "common.h"

/* JSystem's J2D code. The original is C++: its virtual calls and classes don't match as plain C. */
#pragma cplusplus on
typedef struct ResTIMG ResTIMG;
typedef struct JUTPalette JUTPalette;
typedef struct JUTTexture JUTTexture;
typedef struct JUTFont JUTFont;
typedef struct J2DTevBlock16 J2DTevBlock16;

typedef struct J2DTevOrder {
    /* 0x0 */ u8 mTexCoordID;
    /* 0x1 */ u8 mTexMapID;
    /* 0x2 */ u8 mColorChannelID;
    /* 0x3 */ u8 field_0x3;
} J2DTevOrder;

typedef struct J2DGXColorS10 {
    /* 0x0 */ s16 r, g, b, a;
} J2DGXColorS10;

typedef struct J2DTevStage {
    /* 0x0 */ u8 mData[8];
} J2DTevStage;

typedef struct J2DGXColor {
    /* 0x0 */ u8 r, g, b, a;
} J2DGXColor;

typedef struct J2DTevSwapModeTable {
    /* 0x0 */ u8 mIndex;
} J2DTevSwapModeTable;

typedef struct J2DIndTevStage {
    /* 0x0 */ u32 mFlags;
} J2DIndTevStage;

typedef struct J2DTevBlockVtbl {
    /* 0x00 */ void* unk_0x00[31];
    /* 0x7C */ u8 (*insertTexture)(J2DTevBlock16* self, u32 index, const ResTIMG* img, JUTPalette* palette);
} J2DTevBlockVtbl;

struct J2DTevBlock16 {
    /* 0x000 */ J2DTevBlockVtbl* vtbl;
    /* 0x004 */ u16 mTexNo[8];
    /* 0x014 */ u16 mFontNo;
    /* 0x016 */ J2DTevOrder mTevOrder[16];
    /* 0x056 */ J2DGXColorS10 mTevColor[4];
    /* 0x076 */ J2DTevStage mTevStage[16];
    /* 0x0F6 */ J2DGXColor mTevKColor[4];
    /* 0x106 */ u8 mTevKColorSel[16];
    /* 0x116 */ u8 mTevKAlphaSel[16];
    /* 0x126 */ J2DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x12C */ J2DIndTevStage mIndTevStage[16];
    /* 0x16C */ JUTTexture* mTexture[8];
    /* 0x18C */ JUTFont* mFont;
    /* 0x190 */ JUTPalette* mPalette[8];
    /* 0x1B0 */ u8 mUndeleteFlag;
};
#pragma cplusplus reset

s32 fn_800A717C(void) {
    return 0;
}

s32 fn_800A7184(void) {
    return 0;
}

void fn_800A7338(void) {

}

void fn_800AE0F4(void) {

}

void fn_800AE0F8(void) {

}

void fn_800AE0FC(void) {

}

void fn_800AE100(void) {

}

s32 fn_800AE104(void) {
    return 0;
}

void fn_800AE10C(void) {

}

s32 fn_800AE110(void) {
    return 0;
}

void fn_800AE118(void) {

}

s32 fn_800AE11C(void) {
    return 0;
}

u32 fn_800AE16C(void) {
    return 'TV16';
}

void fn_800AE180(J2DTevBlock16* self, u32 index, u16 texNo) {
    self->mTexNo[index] = texNo;
}

u16 fn_800AE190(J2DTevBlock16* self, u32 index) {
    return self->mTexNo[index];
}

void fn_800AE1A0(J2DTevBlock16* self, u16 fontNo) {
    self->mFontNo = fontNo;
}

#pragma cplusplus on
extern "C" void fn_800AE350(J2DTevBlock16* self, u32 index, J2DIndTevStage stage) {
    self->mIndTevStage[index] = stage;
}
#pragma cplusplus reset
J2DIndTevStage* fn_800AE364(J2DTevBlock16* self, u32 index) {
    return &self->mIndTevStage[index];
}

u8 fn_800AE378(J2DTevBlock16* self, u32 index, const ResTIMG* img) {
    return self->vtbl->insertTexture(self, index, img, NULL);
}

JUTTexture* fn_800AE3A8(J2DTevBlock16* self, u32 index) {
    if (index >= 8) {
        return NULL;
    }
    return self->mTexture[index];
}

void fn_800AED20(void) {

}

void fn_800AEE94(void) {

}

void fn_800AEE98(void) {

}

void fn_800AEE9C(void) {

}

void fn_800AEEA0(void) {

}

void fn_800AEEA4(void) {

}

s32 fn_800AEEA8(void) {
    return 0;
}

s32 fn_800AEEB0(void) {
    return 0;
}

void fn_800AEEB8(void) {

}

void fn_800AEEBC(void) {

}

void fn_800AEEC0(void) {

}

void fn_800AEEC4(void) {

}

s32 fn_800AEEC8(void) {
    return 0;
}

s32 fn_800AEED0(void) {
    return 0;
}

s32 fn_800AEED8(void) {
    return 0;
}

s32 fn_800AEEE0(void) {
    return 0;
}

s32 fn_800AEEE8(void) {
    return 0;
}

s32 fn_800AEEF0(void) {
    return 0;
}

s32 fn_800AEEF8(void) {
    return 0;
}

s32 fn_800AEF00(void) {
    return 0;
}

s32 fn_800AEF08(void) {
    return 0;
}

s32 fn_800AEF10(void) {
    return 0;
}

void fn_800AEF18(void) {

}

void fn_800B00DC(void) {

}

void fn_800B00E0(void) {

}

void fn_800B7960(void) {

}

void fn_800BB5EC(void) {

}

