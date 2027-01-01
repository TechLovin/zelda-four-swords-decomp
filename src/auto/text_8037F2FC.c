// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

extern "C" {
extern const f32 lbl_805430BC; /* 0.5f */
extern const f32 lbl_805430C8; /* 0.0f */
extern const f32 lbl_805430D0; /* 20.0f */
}

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

/* JUtility::TColor */
struct JUTColor : public GXColor {
    u32 toUInt32() const { return *(u32*)&r; }
    void set(u32 color) { *(u32*)&r = color; }
}; // size 0x4

/* names from JSystem, inferred */
class J2DTextBox {
public:
    struct TFontSize {
        /* 0x0 */ f32 mSizeX;
        /* 0x4 */ f32 mSizeY;
    };

    void setFontSize(f32 sizeX, f32 sizeY) {
        mFontSizeX = sizeX > lbl_805430C8 ? sizeX : lbl_805430C8;
        mFontSizeY = sizeY > lbl_805430C8 ? sizeY : lbl_805430C8;
    }
    void setFontSize(TFontSize size) { setFontSize(size.mSizeX, size.mSizeY); }

    void setCharColor(JUTColor color) { mCharColor = color; }
    void setGradColor(JUTColor color) { mGradColor = color; }
    void setFontColor(JUTColor color) {
        setCharColor(color);
        setGradColor(color);
    }
    void setFontColor(JUTColor charColor, JUTColor gradColor) {
        mCharColor = charColor;
        mGradColor = gradColor;
    }

    /* 0x000 */ u8 unk_0x000[0x104];
    /* 0x104 */ GXColor mCharColor;
    /* 0x108 */ GXColor mGradColor;
    /* 0x10C */ u8 unk_0x10C[0x11C - 0x10C];
    /* 0x11C */ f32 mFontSizeX;
    /* 0x120 */ f32 mFontSizeY;
};

struct GXRenderModeObj {
    /* 0x0 */ u32 viTVmode;
    /* 0x4 */ u16 fbWidth;
};

struct JUTVideo {
    int getFbWidth() const { return mRenderObj->fbWidth; }

    /* 0x0 */ void* vtable;
    /* 0x4 */ const GXRenderModeObj* mRenderObj;
};

/* full layout in text_8038DA00.c */
struct UnkStruct_8053AD78 {
    /* 0x000 */ const void* vtable;
    /* 0x004 */ J2DTextBox* mTextBox;
    /* 0x008 */ u8 unk_0x008[0x3C - 0x8];
    /* 0x03C */ u32 mMessageId;
    /* 0x040 */ u8 unk_0x040[0x6C - 0x40];
    /* 0x06C */ f32 mTextWidth;
    /* 0x070 */ f32 mPosX;
    /* 0x074 */ f32 mPosY;
    /* 0x078 */ f32 mScrollSpeed;
    /* 0x07C */ s32 mScrollTime;
    /* 0x080 */ char mText[100];
    /* 0x0E4 */ u8 unk_0xE4;
    /* 0x0E5 */ u8 unk_0xE5;
};

extern "C" {
extern UnkStruct_8053AD78* lbl_8053AD78;
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */

char* fn_8009F0D0(J2DTextBox* self); /* J2DTextBox::getStringPtr */
f32 fn_803832BC(char* text, u32 messageId, s32 number, char* text2, char* text3);
}

extern "C" s32 fn_8037F2FC(u32 messageId, s32 scrollTime, u8 arg2, JUTColor color, f32 x, f32 y, f32 fontSizeX,
                           f32 fontSizeY) {
    if (lbl_8053AD78->unk_0xE4 == 0) {
        if (lbl_8053AD78->mMessageId != messageId) {
            lbl_8053AD78->mMessageId = messageId;
            char* text = fn_8009F0D0(lbl_8053AD78->mTextBox);
            lbl_8053AD78->mTextWidth = fn_803832BC(text, lbl_8053AD78->mMessageId, 0, 0, 0);
        }

        f32 scale = fontSizeX / lbl_805430D0;
        f32 width = lbl_8053AD78->mTextWidth * scale;
        f32 screenWidth = lbl_8053A980->getFbWidth();
        f32 distance = width + screenWidth;
        J2DTextBox::TFontSize size;
        size.mSizeX = fontSizeX;
        size.mSizeY = fontSizeY;
        lbl_8053AD78->mTextBox->setFontSize(size);
        JUTColor fontColor(color);
        lbl_8053AD78->mTextBox->setFontColor(fontColor, fontColor);

        lbl_8053AD78->mScrollTime = scrollTime;
        if (lbl_8053AD78->mScrollTime == 0) {
            lbl_8053AD78->mPosX = x - lbl_8053AD78->mTextWidth * scale * lbl_805430BC;
            lbl_8053AD78->mScrollSpeed = lbl_805430C8;
        } else {
            lbl_8053AD78->mPosX = lbl_8053A980->getFbWidth();
            lbl_8053AD78->mScrollSpeed = distance / lbl_8053AD78->mScrollTime;
        }
        lbl_8053AD78->mPosY = y - fontSizeY * lbl_805430BC;
        lbl_8053AD78->unk_0xE5 = arg2;
        lbl_8053AD78->unk_0xE4 = 1;
        return TRUE;
    }
    return FALSE;
}
