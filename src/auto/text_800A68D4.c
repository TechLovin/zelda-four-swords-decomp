/* Functions from 0x800A68D4 to 0x800BB5F0, found by decomp-toolkit. */
#include "common.h"
typedef struct JSUIosBase {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 mState;
} JSUIosBase;

typedef struct UnkStruct_8002C54C {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ u32 unk_0x4;
} UnkStruct_8002C54C;

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


/* JSystem's J2D code. The original is C++: its virtual calls and classes don't match as plain C. */
#pragma cplusplus on
typedef struct ResTIMG {
    /* 0x00 */ u8 format;
    /* 0x01 */ u8 alphaEnabled;
    /* 0x02 */ u16 width;
    /* 0x04 */ u16 height;
    /* 0x06 */ u8 wrapS;
    /* 0x07 */ u8 wrapT;
    /* 0x08 */ u8 indexTexture;
    /* 0x09 */ u8 colorFormat;
    /* 0x0A */ u16 numColors;
    /* 0x0C */ u32 paletteOffset;
} ResTIMG;
typedef struct JUTPalette JUTPalette;
typedef struct JUTTexture JUTTexture;
typedef struct JUTFont JUTFont;
typedef struct J2DTevBlock16 J2DTevBlock16;

typedef struct J2DTevOrderInfo {
    /* 0x0 */ u8 mTexCoordID;
    /* 0x1 */ u8 mTexMapID;
    /* 0x2 */ u8 mColorChannelID;
} J2DTevOrderInfo;

typedef struct J2DTevOrder : public J2DTevOrderInfo {
    /* 0x3 */ u8 field_0x3;
} J2DTevOrder;

typedef struct GXColorS10 {
    /* 0x0 */ s16 r, g, b, a;
} GXColorS10;

typedef struct J2DGXColorS10 : public GXColorS10 {
    J2DGXColorS10() {}
    J2DGXColorS10(const J2DGXColorS10& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
    }
    J2DGXColorS10(const GXColorS10& color) {
        r = color.r;
        g = color.g;
        b = color.b;
        a = color.a;
    }
} J2DGXColorS10;

typedef struct J2DTevStage {
    /* 0x0 */ u8 mData[8]; // 0, 4: BP registers, 1: color op, 2-3: color in, 5: alpha op, 6-7: alpha in, 7: swap mode

    void setStageNo(u32 stageNo) {
        mData[0] = 0xC0 + stageNo * 2;
        mData[4] = 0xC1 + stageNo * 2;
    }

    void setTevColorAB(u8 a, u8 b) { mData[2] = (a << 4) | b; }
    void setTevColorCD(u8 c, u8 d) { mData[3] = (c << 4) | d; }
    void setTevColorOp(u8 op, u8 bias, u8 scale, u8 clamp, u8 reg) {
        mData[1] = (mData[1] & ~0x04) | (op << 2);
        if (op <= 1) {
            mData[1] = (mData[1] & ~0x30) | (scale << 4);
            mData[1] = (mData[1] & ~0x03) | bias;
        } else {
            mData[1] = (mData[1] & ~0x30) | ((op >> 1 & 3) << 4);
            mData[1] = (mData[1] & ~0x03) | 3;
        }
        mData[1] = (mData[1] & ~0x08) | (clamp << 3);
        mData[1] = (mData[1] & ~0xC0) | (reg << 6);
    }
    void setAlphaABCD(u8 a, u8 b, u8 c, u8 d) {
        mData[6] = (mData[6] & ~0xE0) | (a << 5);
        mData[6] = (mData[6] & ~0x1C) | (b << 2);
        mData[6] = (mData[6] & ~0x03) | (c >> 1);
        mData[7] = (mData[7] & ~0x80) | (c << 7);
        mData[7] = (mData[7] & ~0x70) | (d << 4);
    }
    void setTevAlphaOp(u8 op, u8 bias, u8 scale, u8 clamp, u8 reg) {
        mData[5] = (mData[5] & ~0x04) | (op << 2);
        if (op <= 1) {
            mData[5] = (mData[5] & ~0x03) | bias;
            mData[5] = (mData[5] & ~0x30) | (scale << 4);
        } else {
            mData[5] = (mData[5] & ~0x30) | ((op >> 1 & 3) << 4);
            mData[5] = (mData[5] & ~0x03) | 3;
        }
        mData[5] = (mData[5] & ~0x08) | (clamp << 3);
        mData[5] = (mData[5] & ~0xC0) | (reg << 6);
    }

    u8 getColorA() const { return (mData[2] >> 4) & 0x0F; }
    u8 getColorB() const { return mData[2] & 0x0F; }
    u8 getColorC() const { return (mData[3] >> 4) & 0x0F; }
    u8 getColorD() const { return mData[3] & 0x0F; }
    u8 getAlphaA() const { return (mData[6] & 0xE0) >> 5; }
    u8 getAlphaB() const { return (mData[6] & 0x1C) >> 2; }
    u8 getAlphaC() const { return ((mData[6] & 0x03) << 1) | ((mData[7] & 0x80) >> 7); }
    u8 getAlphaD() const { return (mData[7] & 0x70) >> 4; }

    u8 getCOpMode() const { return (mData[1] & 0x04) >> 2; }
    u8 getCBias() const { return mData[1] & 0x03; }
    u8 getCScale() const { return (mData[1] & 0x30) >> 4; }
    u8 getCClamp() const { return (mData[1] & 0x08) >> 3; }
    u8 getCReg() const { return (mData[1] & 0xC0) >> 6; }
    /* bias 3 selects a compare op, which the scale bits and the op bit pick */
    u8 getCOp() const {
        u8 op = getCOpMode();
        if (getCBias() != 3) {
            return op;
        }
        return op + 8 + ((mData[1] & 0x30) >> 3);
    }

    u8 getAOpMode() const { return (mData[5] & 0x04) >> 2; }
    u8 getABias() const { return mData[5] & 0x03; }
    u8 getAScale() const { return (mData[5] & 0x30) >> 4; }
    u8 getAClamp() const { return (mData[5] & 0x08) >> 3; }
    u8 getAReg() const { return (mData[5] & 0xC0) >> 6; }
    u8 getAOp() const {
        u8 op = getAOpMode();
        if (getABias() != 3) {
            return op;
        }
        return op + 8 + ((mData[5] & 0x30) >> 3);
    }

    u8 getRasSel() const { return mData[7] & 3; }
    u8 getTexSel() const { return (mData[7] >> 2) & 3; }
} J2DTevStage;

typedef struct J2DGXColor {
    /* 0x0 */ u8 r, g, b, a;
} J2DGXColor;

typedef struct J2DTevSwapModeTable {
    /* 0x0 */ u8 mIndex;

    u8 getR() const { return (mIndex >> 6) & 3; }
    u8 getG() const { return (mIndex >> 4) & 3; }
    u8 getB() const { return (mIndex >> 2) & 3; }
    u8 getA() const { return mIndex & 3; }
} J2DTevSwapModeTable;

typedef struct J2DIndTevStageInfo {
    /* 0x0 */ u8 mIndStage;
    /* 0x1 */ u8 mIndFormat;
    /* 0x2 */ u8 mBiasSel;
    /* 0x3 */ u8 mMtxSel;
    /* 0x4 */ u8 mWrapS;
    /* 0x5 */ u8 mWrapT;
    /* 0x6 */ u8 mPrev;
    /* 0x7 */ u8 mLod;
    /* 0x8 */ u8 mAlphaSel;
    /* 0x9 */ u8 field_0x9[3];
} J2DIndTevStageInfo; // size 0xC

extern "C" J2DIndTevStageInfo lbl_80463264; /* j2dDefaultIndTevStageInfo */

typedef struct J2DIndTevStage {
    /* 0x0 */ u32 mFlags;

    J2DIndTevStage() { setIndTevStageInfo(lbl_80463264); }
    J2DIndTevStage(const J2DIndTevStageInfo& info) { setIndTevStageInfo(info); }

    void setIndTevStageInfo(J2DIndTevStageInfo info) {
        mFlags = (info.mAlphaSel << 22) | (info.mLod << 21) | (info.mPrev << 20) | (info.mMtxSel << 16) |
                 (info.mWrapT << 11) | (info.mWrapS << 8) | (info.mBiasSel << 4) | (info.mIndFormat << 2) |
                 (info.mIndStage << 0);
    }

    u8 getIndStage() const { return mFlags & 3; }
    u8 getIndFormat() const { return (mFlags >> 2) & 3; }
    u8 getBiasSel() const { return (mFlags >> 4) & 7; }
    u8 getMtxSel() const { return (mFlags >> 16) & 0xF; }
    u8 getWrapS() const { return (mFlags >> 8) & 7; }
    u8 getWrapT() const { return (mFlags >> 11) & 7; }
    u8 getPrev() const { return (mFlags >> 20) & 1; }
    u8 getLod() const { return (mFlags >> 21) & 1; }
    u8 getAlphaSel() const { return (mFlags >> 22) & 3; }
} J2DIndTevStage;

struct J2DTevBlock {
    /* 0x08 */ virtual void initialize();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void loadTexture(s32 texMapID, u32 index);
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual u8 getMaxStage();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void unk_0x24();
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void setTevOrder(u32 index, J2DTevOrder order);
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void setTevColor(u32 index, J2DGXColorS10 color);
    /* 0x38 */ virtual J2DGXColorS10* getTevColor(u32 index);
    /* 0x3C */ virtual void unk_0x3C();
    /* 0x40 */ virtual void unk_0x40();
    /* 0x44 */ virtual void setTevKColorSel(u32 index, u8 sel);
    /* 0x48 */ virtual void unk_0x48();
    /* 0x4C */ virtual void setTevKAlphaSel(u32 index, u8 sel);
    /* 0x50 */ virtual void unk_0x50();
    /* 0x54 */ virtual void setTevStageNum(u8 num);
    /* 0x58 */ virtual u8 getTevStageNum();
    /* 0x5C */ virtual void unk_0x5C();
    /* 0x60 */ virtual J2DTevStage* getTevStage(u32 index);
    /* 0x64 */ virtual void unk_0x64();
    /* 0x68 */ virtual void unk_0x68();
    /* 0x6C */ virtual void unk_0x6C();
    /* 0x70 */ virtual void unk_0x70();
    /* 0x74 */ virtual void unk_0x74();
    /* 0x78 */ virtual void unk_0x78();
    /* 0x7C */ virtual bool insertTexture(u32 index, const ResTIMG* img, JUTPalette* palette);
    /* 0x80 */ virtual bool insertTexture(u32 index, JUTTexture* texture);
    /* 0x84 */ virtual void unk_0x84();
    /* 0x88 */ virtual void unk_0x88();
    /* 0x8C */ virtual bool removeTexture(u32 index);
    /* 0x90 */ virtual void unk_0x90();
    /* 0x94 */ virtual bool setFont(struct JUTFont* font);
    /* 0x98 */ virtual bool setPalette(u32 index, JUTPalette* palette);
    /* 0x9C */ virtual bool prepareTexture(u8 textureNum);
    /* 0xA0 */ virtual JUTTexture* getTexture(u32 index);
    /* 0xA4 */ virtual JUTPalette* getPalette(u32 index);
    /* 0xA8 */ virtual struct JUTFont* getFont();
    /* 0xAC */ virtual void shiftDeleteFlag(u8 index, bool insert);
    /* 0xB0 */ virtual void unk_0xB0();
    /* 0xB4 */ virtual void unk_0xB4();
    /* 0xB8 */ virtual ~J2DTevBlock();
};

struct J2DIndBlock {
    /* 0x08 */ virtual void unk_0x08();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void unk_0x10();
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void unk_0x24();
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual ~J2DIndBlock();
};

extern "C" void* fn_80084370(u32 size); /* operator new */

/* JUTTexture::storeTIMG(const ResTIMG*, u8) */
extern "C" void fn_800923D8(JUTTexture* self, const ResTIMG* img, u8 tlutName);
/* JUTTexture::storeTIMG(const ResTIMG*, JUTPalette*) */
extern "C" void fn_80092584(JUTTexture* self, const ResTIMG* img, JUTPalette* palette);

struct JUTTexture {
    JUTTexture() {
        mFlags &= 2;
        mEmbPalette = 0;
        mTexInfo = 0;
    }
    JUTTexture(const ResTIMG* img, u8 tlutName) {
        mEmbPalette = 0;
        fn_800923D8(this, img, tlutName);
        mFlags &= 2;
    }

    void* operator new(u32 size) { return fn_80084370(size); }

    s32 getWidth() const { return mTexInfo->width; }
    s32 getHeight() const { return mTexInfo->height; }
    const ResTIMG* getTexInfo() const { return mTexInfo; }
    s32 getFormat() const { return mTexInfo->format; }
    s32 getTransparency() const { return mTexInfo->alphaEnabled; }

    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ const ResTIMG* mTexInfo;
    /* 0x24 */ void* mTexData;
    /* 0x28 */ JUTPalette* mEmbPalette;
    /* 0x2C */ u8 unk_0x2C[0x3A - 0x2C];
    /* 0x3A */ u8 mTlutName;
    /* 0x3B */ u8 mFlags;
    /* 0x3C */ u8 unk_0x3C[0x4];
}; // size 0x40

typedef struct ResTLUT ResTLUT;

/* JUTPalette::storeTLUT(_GXTlut, ResTLUT*) */
extern "C" void fn_8008EB34(JUTPalette* self, s32 tlutName, const ResTLUT* tlut);
/* JUTTexture::load(_GXTexMapID) */
extern "C" void fn_80092984(JUTTexture* self, s32 texMapID);
/* JUTTexture::attachPalette(JUTPalette*) */
extern "C" void fn_800926F0(JUTTexture* self, JUTPalette* palette);

/* JUTPalette::storeTLUT(_GXTlut, _GXTlutFmt, JUTTransparency, u16, void*) */
extern "C" void fn_8008EBCC(JUTPalette* self, s32 tlutName, u8 format, u8 transparency, u16 numColors,
                            void* colorTable);

struct JUTPalette {
    JUTPalette(s32 tlutName, const ResTLUT* tlut) { fn_8008EB34(this, tlutName, tlut); }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x00 */ u8 unk_0x00[0x18];
}; // size 0x18

typedef struct J2DMaterial {
    /* 0x08 */ virtual ~J2DMaterial();

    u16 getIndex() const { return mIndex; }
    s32 getMaterialAlphaCalc() const { return mMaterialAlphaCalc; }

    u32 getTexGenNum() const { return mTexGenNum; }
    J2DTevBlock* getTevBlock() const { return mTevBlock; }

    /* 0x04 */ struct J2DPane* unk_0x04; // the pane that uses the material
    /* 0x08 */ u32 mMaterialMode;
    /* 0x0C */ u16 mIndex;
    /* 0x0E */ u8 mVisible;
    /* 0x0F */ u8 mMaterialAlphaCalc;
    /* 0x10 */ J2DGXColor mMatColor; // the start of the material's J2DColorBlock
    /* 0x14 */ u8 unk_0x14[0x22 - 0x14];
    /* 0x22 */ u8 mCullMode;
    /* 0x23 */ u8 unk_0x23[0x28 - 0x23];
    /* 0x28 */ u32 mTexGenNum; // the start of the material's J2DTexGenBlock
    /* 0x2C */ u8 unk_0x2C[0x70 - 0x2C];
    /* 0x70 */ J2DTevBlock* mTevBlock;
    /* 0x74 */ J2DIndBlock* mIndBlock;
    /* 0x78 */ u8 unk_0x78[0x84 - 0x78];
    /* 0x84 */ struct J2DMaterialAnmPointer* mAnmPointer;
} J2DMaterial;

typedef struct ResFONT ResFONT;
typedef struct J2DAnmColor J2DAnmColor;
typedef struct J2DAnmVisibilityFull J2DAnmVisibilityFull;

struct JUTFont {
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void unk_0x10();
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void unk_0x24();
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual ResFONT* getResFont();
};

/* JUTResFont::JUTResFont(const ResFONT*, JKRHeap*); a JUTResFont is 0x70 bytes */
extern "C" JUTFont* fn_80090DF0(JUTFont* self, const ResFONT* resFont, void* heap);

typedef enum GXCullMode {
    GX_CULL_NONE,
    GX_CULL_FRONT,
    GX_CULL_BACK,
    GX_CULL_ALL
} GXCullMode;

typedef enum GXTevRegID {
    GX_TEVPREV,
    GX_TEVREG0,
    GX_TEVREG1,
    GX_TEVREG2
} GXTevRegID;

typedef enum GXTevOp {
    GX_TEV_ADD = 0,
    GX_TEV_SUB = 1,
    GX_TEV_COMP_R8_GT = 8,
    GX_TEV_COMP_R8_EQ = 9,
    GX_TEV_COMP_GR16_GT = 10,
    GX_TEV_COMP_GR16_EQ = 11,
    GX_TEV_COMP_BGR24_GT = 12,
    GX_TEV_COMP_BGR24_EQ = 13,
    GX_TEV_COMP_RGB8_GT = 14,
    GX_TEV_COMP_RGB8_EQ = 15
} GXTevOp;

typedef enum GXTevBias {
    GX_TB_ZERO,
    GX_TB_ADDHALF,
    GX_TB_SUBHALF,
    GX_MAX_TEVBIAS
} GXTevBias;

typedef enum GXTevScale {
    GX_CS_SCALE_1,
    GX_CS_SCALE_2,
    GX_CS_SCALE_4,
    GX_CS_DIVIDE_2
} GXTevScale;

typedef enum GXTevKColorSel {
    GX_TEV_KCSEL_1 = 0x00,
    GX_TEV_KCSEL_K3_A = 0x1F
} GXTevKColorSel;

typedef enum GXTevKAlphaSel {
    GX_TEV_KASEL_1 = 0x00,
    GX_TEV_KASEL_K3_A = 0x1F
} GXTevKAlphaSel;

typedef struct J2DTextBoxEx {
    /* 0x08 */ virtual void unk_0x08();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void unk_0x10();
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void setCullBack(GXCullMode cullMode);
    /* 0x24 */ virtual void unk_0x24();
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual void unk_0x3C();
    /* 0x40 */ virtual void unk_0x40();
    /* 0x44 */ virtual void unk_0x44();
    /* 0x48 */ virtual void makeMatrix(f32 x, f32 y, f32 offsetX, f32 offsetY);
    /* 0x4C */ virtual void unk_0x4C();
    /* 0x50 */ virtual void unk_0x50();
    /* 0x54 */ virtual void unk_0x54();
    /* 0x58 */ virtual void unk_0x58();
    /* 0x5C */ virtual void unk_0x5C();
    /* 0x60 */ virtual void unk_0x60();
    /* 0x64 */ virtual void unk_0x64();
    /* 0x68 */ virtual void unk_0x68();
    /* 0x6C */ virtual void unk_0x6C();
    /* 0x70 */ virtual void unk_0x70();
    /* 0x74 */ virtual void unk_0x74();
    /* 0x78 */ virtual void unk_0x78();
    /* 0x7C */ virtual void unk_0x7C();
    /* 0x80 */ virtual void unk_0x80();
    /* 0x84 */ virtual void unk_0x84();
    /* 0x88 */ virtual void unk_0x88();
    /* 0x8C */ virtual void unk_0x8C();
    /* 0x90 */ virtual void unk_0x90();
    /* 0x94 */ virtual void unk_0x94();
    /* 0x98 */ virtual void unk_0x98();
    /* 0x9C */ virtual void unk_0x9C();
    /* 0xA0 */ virtual JUTFont* getFont();
    /* 0xA4 */ virtual void unk_0xA4();
    /* 0xA8 */ virtual void unk_0xA8();
    /* 0xAC */ virtual bool setBlackWhite(struct JUTColor black, struct JUTColor white);

    /* 0x004 */ u8 unk_0x004[0x20 - 0x4];
    struct { // laid out like TBox2
        /* 0x020 */ struct { f32 x, y; } i;
        /* 0x028 */ struct { f32 x, y; } f;
    } mBounds;
    /* 0x030 */ u8 unk_0x030[0x50 - 0x30];
    /* 0x050 */ f32 mPositionMtx[3][4];
    /* 0x080 */ f32 mGlobalMtx[3][4];
    /* 0x0B0 */ bool mVisible;
    /* 0x0B1 */ u8 mCullMode;
    /* 0x0B2 */ u8 mAlpha;
    /* 0x0B3 */ u8 mColorAlpha;
    /* 0x0B4 */ bool mInfluencedAlpha;
    /* 0x0B5 */ u8 unk_0x0B5[0x104 - 0xB5];
    /* 0x104 */ u32 mCharColor;     // JUtility::TColor
    /* 0x108 */ u32 mGradientColor; // JUtility::TColor
    /* 0x10C */ f32 unk_0x10C[2];
    /* 0x114 */ f32 mCharSpacing;
    /* 0x118 */ f32 mLineSpacing;
    /* 0x11C */ f32 mFontSizeX;
    /* 0x120 */ f32 mFontSizeY;
    /* 0x124 */ char* mStringPtr;
    /* 0x128 */ u32 mWhite; // JUtility::TColor
    /* 0x12C */ u32 mBlack; // JUtility::TColor
    /* 0x130 */ u8 mBinding; // horizontal << 2 | vertical
    /* 0x131 */ u8 unk_0x131[0x138 - 0x131];
    /* 0x138 */ J2DMaterial* mMaterial;
    /* 0x13C */ u16 mAnmVisibilityIndex;
    /* 0x13E */ u8 unk_0x13E[0x140 - 0x13E];
    /* 0x140 */ u8 unk_0x140; // set when the destructor has to delete mMaterial
    /* 0x144 */ J2DAnmVisibilityFull* mAnmVisibility;
} J2DTextBoxEx;

/* The preset TEV stage settings a J2DTextBoxEx can use (index into setStage's tables) */
typedef enum J2DTextBoxExStage {
    J2DTEXTBOXEX_STAGE_0,
    J2DTEXTBOXEX_STAGE_1,
    J2DTEXTBOXEX_STAGE_2
} J2DTextBoxExStage;

/* One preset per J2DTextBoxExStage */
typedef struct J2DTevStageArgs {
    struct {
        /* 0x0 */ u8 a, b, c, d;
    } mStage[3];
} J2DTevStageArgs; // size 0xC

typedef struct J2DTevStageOps {
    struct {
        /* 0x0 */ u8 op, bias, scale, clamp, reg;
    } mStage[3];
} J2DTevStageOps; // size 0xF

/* J2DTextBoxEx::setStage(J2DTevStage*, stage_enum) */
extern "C" void fn_800B6E00(J2DTextBoxEx* self, J2DTevStage* stage, J2DTextBoxExStage type);
extern "C" bool fn_800B73E4(const J2DTextBoxEx* self, struct JUTColor* black, struct JUTColor* white);

/* J2DPane::isUsed(const ResFONT*) */
extern "C" bool fn_800963B0(J2DTextBoxEx* self, const ResFONT* font);
/* J2DMaterial::setAnimation(J2DAnmColor*) */
extern "C" void fn_800AF5F4(J2DMaterial* self, J2DAnmColor* anm);

/* J2DPane::isUsed(const ResTIMG*) */
extern "C" bool fn_80096328(struct J2DPictureEx* self, const ResTIMG* img);

typedef struct J2DAnmVtxColorIndexData {
    /* 0x0 */ u16 mNum;
    /* 0x4 */ u32 mOffset;
} J2DAnmVtxColorIndexData;

typedef struct J2DAnmVtxColor {
    /* 0x08 */ virtual ~J2DAnmVtxColor();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void getColor(u8 tableNo, u16 index, J2DGXColor* color) const;

    /* 0x04 */ u8 unk_0x04[0x10 - 0x4];
    /* 0x10 */ u16 mAnmTableNum[2];
    /* 0x14 */ J2DAnmVtxColorIndexData* mVtxColorIndexData[2];
    /* 0x1C */ u16* mVtxColorIndexPointer[2];

    u16 getAnmTableNum(u8 index) const { return mAnmTableNum[index]; }
} J2DAnmVtxColor;

/* JGeometry::TVec2<f32> */
struct TVec2 {
    TVec2() {}
    TVec2(const TVec2& other) {
        x = other.x;
        y = other.y;
    }

    void set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }

    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
};

/* JGeometry::TBox2<f32> */
struct TBox2 {
    TBox2() {}
    TBox2(f32 x0, f32 y0, f32 x1, f32 y1) {
        i.set(x0, y0);
        f.set(x1, y1);
    }
    TBox2(const TBox2& other) : i(other.i), f(other.f) {}

    f32 getWidth() const { return f.x - i.x; }
    f32 getHeight() const { return f.y - i.y; }

    /* 0x00 */ TVec2 i;
    /* 0x08 */ TVec2 f;
};

/* JGeometry::TVec2<s16> */
struct TVec2S16 {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
};

typedef f32 Mtx[3][4];

/* Slot names follow JSystem where the use is clear */
typedef struct J2DPictureEx {
    /* 0x08 */ virtual ~J2DPictureEx();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void setCullBack(GXCullMode cullMode);
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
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
    /* 0x9C */ virtual bool append(const ResTIMG* img, f32 blend);
    /* 0xA0 */ virtual bool append(const ResTIMG* img, struct JUTPalette* palette, f32 blend);
    /* 0xA4 */ virtual bool append(const char* name, f32 blend);
    /* 0xA8 */ virtual bool append(const char* name, struct JUTPalette* palette, f32 blend);
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual bool insert(const ResTIMG* img, u8 index, f32 blend);
    /* 0xC8 */ virtual bool insert(const ResTIMG* img, JUTPalette* palette, u8 index, f32 blend);
    /* 0xCC */ virtual bool insert(const char* name, u8 index, f32 blend);
    /* 0xD0 */ virtual bool insert(const char* name, JUTPalette* palette, u8 index, f32 blend);
    /* 0xD4 */ virtual bool insert(JUTTexture* texture, u8 index, f32 blend);
    /* 0xD8 */ virtual bool remove(u8 index);
    /* 0xDC */ virtual void unkVirtual_0xDC();
    /* 0xE0 */ virtual void unkVirtual_0xE0();
    /* 0xE4 */ virtual void unkVirtual_0xE4();
    /* 0xE8 */ virtual void draw(f32 x, f32 y, u8 index, bool mirrorX, bool mirrorY, bool rotate90);
    /* 0xEC */ virtual void draw(f32 x, f32 y, f32 width, f32 height, bool mirrorX, bool mirrorY, bool rotate90);
    /* 0xF0 */ virtual void unkVirtual_0xF0();
    /* 0xF4 */ virtual void unkVirtual_0xF4();
    /* 0xF8 */ virtual void drawOut(const TBox2& box, const TBox2& texBox);
    /* 0xFC */ virtual void load(s32 texMapID, u8 index);
    /* 0x100 */ virtual void unkVirtual_0x100();
    /* 0x104 */ virtual void unkVirtual_0x104();
    /* 0x108 */ virtual void unkVirtual_0x108();
    /* 0x10C */ virtual const ResTIMG* changeTexture(const char* name, u8 index);
    /* 0x110 */ virtual const ResTIMG* changeTexture(const ResTIMG* img, u8 index);
    /* 0x114 */ virtual const ResTIMG* changeTexture(const char* name, u8 index, JUTPalette* palette);
    /* 0x118 */ virtual const ResTIMG* changeTexture(const ResTIMG* img, u8 index, JUTPalette* palette);
    /* 0x11C */ virtual void unkVirtual_0x11C();
    /* 0x120 */ virtual JUTTexture* getTexture(u8 index);
    /* 0x124 */ virtual void unkVirtual_0x124();
    /* 0x128 */ virtual void unkVirtual_0x128();
    /* 0x12C */ virtual void unkVirtual_0x12C();
    /* 0x130 */ virtual bool setBlackWhite(struct JUTColor black, struct JUTColor white);
    /* 0x134 */ virtual void unkVirtual_0x134();
    /* 0x138 */ virtual void unkVirtual_0x138();
    /* 0x13C */ virtual void unkVirtual_0x13C();
    /* 0x140 */ virtual void drawFullSet(f32 x, f32 y, f32 width, f32 height, Mtx* mtx);
    /* 0x144 */ virtual void drawTexCoord(f32 x, f32 y, s16 s0, s16 t0, s16 s1, s16 t1, s16 s2, s16 t2, s16 s3, s16 t3,
                                          Mtx* mtx);
    /* 0x148 */ virtual u8 getUsableTlut(u8 index);

    TVec2S16& texCoord(u32 corner) { return mTexCoord[corner]; }
    J2DGXColor& cornerColor(u32 corner) { return mCornerColor[corner]; }
    u16& vtxColorIndex(u32 corner) { return mVtxColorIndex[corner]; }

    /* 0x004 */ u8 unk_0x004[0x8 - 0x4];
    /* 0x008 */ u32 mKind;
    /* 0x00C */ u8 unk_0x00C[0x20 - 0xC];
    /* 0x020 */ TBox2 mBounds;
    /* 0x030 */ u8 unk_0x030[0x80 - 0x30];
    /* 0x080 */ Mtx mGlobalMtx;
    /* 0x0B0 */ bool mVisible;
    /* 0x0B1 */ u8 mCullMode;
    /* 0x0B2 */ u8 mAlpha;
    /* 0x0B3 */ u8 mColorAlpha;
    /* 0x0B4 */ bool mInfluencedAlpha;
    /* 0x0B5 */ u8 unk_0x0B5[0x112 - 0xB5];
    /* 0x112 */ TVec2S16 mTexCoord[4];
    /* 0x122 */ u8 unk_0x122[0x124 - 0x122];
    /* 0x124 */ f32 mBlendColorRatio[4];
    /* 0x134 */ f32 mBlendAlphaRatio[4];
    /* 0x144 */ u8 unk_0x144[0x150 - 0x144];
    /* 0x150 */ J2DGXColor mCornerColor[4];
    /* 0x160 */ u8 unk_0x160[0x168 - 0x160];
    /* 0x168 */ J2DMaterial* mMaterial;
    /* 0x16C */ u16 mAnmVisibilityIndex;
    /* 0x16E */ u16 mMaterialIndex;
    /* 0x170 */ u16 mVtxColorIndex[4];
    /* 0x178 */ f32 mBlendColorRatioEx[4]; // textures 4-7
    /* 0x188 */ f32 mBlendAlphaRatioEx[4]; // textures 4-7
    /* 0x198 */ u8 unk_0x198; // set when the destructor has to delete mMaterial
    /* 0x19C */ J2DAnmVisibilityFull* unk_0x19C; // mAnmVisibility
    /* 0x1A0 */ const J2DAnmVtxColor* mAnmVtxColor;
    /* 0x1A4 */ u8 mAnmVtxColorFlag;
} J2DPictureEx;

extern "C" void fn_800AF174(J2DMaterial* self);  /* J2DMaterial::setGX */
extern "C" void fn_800A6C44(struct J2DColorBlock* self);  /* J2DColorBlock::setGX */
extern "C" void fn_800A6E28(struct J2DTexGenBlock* self); /* J2DTexGenBlock::setGX */
extern "C" void fn_8005AD7C(void);               /* GXClearVtxDesc */
extern "C" void fn_8005A464(s32 attr, s32 type); /* GXSetVtxDesc */

typedef struct J2DTevBlock8 : public J2DTevBlock {
    /* 0x004 */ u16 mTexNo[8];
    /* 0x014 */ u16 mFontNo;
    /* 0x016 */ J2DTevOrder mTevOrder[8];
    /* 0x036 */ J2DGXColorS10 mTevColor[4];
    /* 0x056 */ u8 mTevStageNum;
    /* 0x057 */ J2DTevStage mTevStage[8];
    /* 0x097 */ u8 unk_0x097;
    /* 0x098 */ J2DGXColor mTevKColor[4];
    /* 0x0A8 */ u8 mTevKColorSel[8];
    /* 0x0B0 */ u8 mTevKAlphaSel[8];
    /* 0x0B8 */ J2DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x0BC */ J2DIndTevStage mIndTevStage[8];
    /* 0x0DC */ JUTTexture* mTexture[8];
    /* 0x0FC */ JUTPalette* mPalette[8];
    /* 0x11C */ JUTFont* mFont;
    /* 0x120 */ u8 mUndeleteFlag;
    /* 0x121 */ u8 field_0x121;
} J2DTevBlock8;

struct J2DTevBlock16 : public J2DTevBlock {
    /* 0x004 */ u16 mTexNo[8];
    /* 0x014 */ u16 mFontNo;
    /* 0x016 */ J2DTevOrder mTevOrder[16];
    /* 0x056 */ J2DGXColorS10 mTevColor[4];
    /* 0x076 */ u8 mTevStageNum;
    /* 0x077 */ J2DTevStage mTevStage[16];
    /* 0x0F7 */ u8 unk_0x0F7;
    /* 0x0F8 */ J2DGXColor mTevKColor[4];
    /* 0x108 */ u8 mTevKColorSel[16];
    /* 0x118 */ u8 mTevKAlphaSel[16];
    /* 0x128 */ J2DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x12C */ J2DIndTevStage mIndTevStage[16];
    /* 0x16C */ JUTTexture* mTexture[8];
    /* 0x18C */ JUTPalette* mPalette[8];
    /* 0x1AC */ JUTFont* mFont;
    /* 0x1B0 */ u8 mUndeleteFlag;
    /* 0x1B1 */ u8 field_0x1B1; // set when the destructor has to delete mFont
};

typedef struct J2DTevBlock4 : public J2DTevBlock {
    /* 0x04 */ u16 mTexNo[4];
    /* 0x0C */ u16 mFontNo;
    /* 0x0E */ J2DTevOrder mTevOrder[4];
    /* 0x1E */ J2DGXColorS10 mTevColor[4];
    /* 0x3E */ u8 mTevStageNum;
    /* 0x3F */ J2DTevStage mTevStage[4];
    /* 0x5F */ u8 unk_0x5F;
    /* 0x60 */ J2DGXColor mTevKColor[4];
    /* 0x70 */ u8 mTevKColorSel[4];
    /* 0x74 */ u8 mTevKAlphaSel[4];
    /* 0x78 */ J2DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x7C */ J2DIndTevStage mIndTevStage[4];
    /* 0x8C */ JUTTexture* mTexture[4];
    /* 0x9C */ JUTPalette* mPalette[4];
    /* 0xAC */ JUTFont* mFont;
    /* 0xB0 */ u8 mUndeleteFlag;
} J2DTevBlock4;
#pragma cplusplus reset

#pragma cplusplus on
typedef struct J2DTevBlock2 : public J2DTevBlock {
    /* 0x04 */ u16 mTexNo[2];
    /* 0x08 */ u16 mFontNo;
    /* 0x0A */ J2DTevOrder mTevOrder[2];
    /* 0x12 */ J2DGXColorS10 mTevColor[4];
    /* 0x32 */ u8 mTevStageNum;
    /* 0x33 */ J2DTevStage mTevStage[2];
    /* 0x43 */ u8 unk_0x43;
    /* 0x44 */ J2DGXColor mTevKColor[4];
    /* 0x54 */ u8 mTevKColorSel[2];
    /* 0x56 */ u8 mTevKAlphaSel[2];
    /* 0x58 */ J2DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x5C */ J2DIndTevStage mIndTevStage[2];
    /* 0x64 */ JUTTexture* mTexture[2];
    /* 0x6C */ JUTPalette* mPalette[2];
    /* 0x74 */ JUTFont* mFont;
    /* 0x78 */ u8 mUndeleteFlag;
} J2DTevBlock2;
#pragma cplusplus reset

typedef struct J2DTevBlock1 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u16 mTexNo[1];
    /* 0x06 */ u16 mFontNo;
    /* 0x08 */ J2DTevOrder mTevOrder[1];
    /* 0x0C */ J2DGXColorS10 mTevColor[4];
    /* 0x2C */ J2DTevStage mTevStage[1];
    /* 0x34 */ J2DGXColor mTevKColor[4];
    /* 0x44 */ u8 mTevKColorSel[1];
    /* 0x45 */ u8 mTevKAlphaSel[1];
    /* 0x46 */ J2DTevSwapModeTable mTevSwapModeTable[4];
    /* 0x4C */ J2DIndTevStage mIndTevStage[1];
    /* 0x50 */ JUTTexture* mTexture[1];
    /* 0x54 */ JUTPalette* mPalette[1];
    /* 0x58 */ JUTFont* mFont;
    /* 0x5C */ u8 mUndeleteFlag;
} J2DTevBlock1;

#pragma cplusplus on
typedef struct J2DAlphaCompInfo {
    /* 0x0 */ u8 mComp0;
    /* 0x1 */ u8 mRef0;
    /* 0x2 */ u8 mOp;
    /* 0x3 */ u8 mComp1;
    /* 0x4 */ u8 mRef1;
    /* 0x5 */ u8 unk_0x5[3];
} J2DAlphaCompInfo; // size 0x8

typedef struct J2DBlendInfo {
    /* 0x0 */ u8 mType;
    /* 0x1 */ u8 mSrcFactor;
    /* 0x2 */ u8 mDstFactor;
    /* 0x3 */ u8 mOp;
} J2DBlendInfo; // size 0x4

extern "C" J2DBlendInfo lbl_8053BB18; /* j2dDefaultBlendInfo */
extern "C" const u16 lbl_8053BB26;    /* j2dDefaultAlphaCmp */

static inline u16 J2DCalcAlphaCmp(s32 comp0, s32 op, s32 comp1) {
    return (comp0 << 5) | (op << 3) | comp1;
}

typedef struct J2DAlphaComp {
    J2DAlphaComp() {
        mAlphaCmp = lbl_8053BB26;
        mRef0 = 0;
        mRef1 = 0;
    }
    J2DAlphaComp(const J2DAlphaCompInfo& info) {
        mAlphaCmp = J2DCalcAlphaCmp(info.mComp0, info.mOp, info.mComp1);
        mRef0 = info.mRef0;
        mRef1 = info.mRef1;
    }

    /* 0x0 */ u16 mAlphaCmp; /* comp0 << 5 | op << 3 | comp1 */
    /* 0x2 */ u8 mRef0;
    /* 0x3 */ u8 mRef1;
} J2DAlphaComp;

typedef struct J2DBlend : public J2DBlendInfo {
    J2DBlend() { setBlendInfo(lbl_8053BB18); }
    J2DBlend(const J2DBlendInfo& info) { setBlendInfo(info); }

    void setBlendInfo(const J2DBlendInfo& info) {
        mType = info.mType;
        mSrcFactor = info.mSrcFactor;
        mDstFactor = info.mDstFactor;
        mOp = info.mOp;
    }
} J2DBlend;
#pragma cplusplus reset

typedef struct J2DPEBlock {
    /* 0x0 */ J2DAlphaComp mAlphaComp;
    /* 0x4 */ J2DBlend mBlend;
    /* 0x8 */ u8 mDither;
} J2DPEBlock;

void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);  /* GXSetAlphaCompare */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op); /* GXSetBlendMode */
void fn_8005F674(u8 dither);                                      /* GXSetDither */

static inline u8 J2DAlphaComp_getComp0(const J2DAlphaComp* self) {
    return (self->mAlphaCmp >> 5) & 7;
}

static inline u8 J2DAlphaComp_getOp(const J2DAlphaComp* self) {
    return (self->mAlphaCmp >> 3) & 3;
}

static inline u8 J2DAlphaComp_getComp1(const J2DAlphaComp* self) {
    return self->mAlphaCmp & 7;
}

static inline u8 J2DAlphaComp_getRef0(const J2DAlphaComp* self) {
    return self->mRef0;
}

static inline void J2DBlend_setGX(const J2DBlend* self) {
    fn_8005F48C(self->mType, self->mSrcFactor, self->mDstFactor, self->mOp);
}

#pragma cplusplus on
typedef struct J2DIndTexOrderInfo {
    /* 0x0 */ u8 mTexCoordID;
    /* 0x1 */ u8 mTexMapID;

    J2DIndTexOrderInfo& operator=(const J2DIndTexOrderInfo& other) {
        mTexCoordID = other.mTexCoordID;
        mTexMapID = other.mTexMapID;
        return *this;
    }
} J2DIndTexOrderInfo;

extern "C" const J2DIndTexOrderInfo lbl_8053BAFC; /* j2dDefaultIndTexOrderInfo */

typedef struct J2DIndTexOrder : public J2DIndTexOrderInfo {
    J2DIndTexOrder() { J2DIndTexOrderInfo::operator=(lbl_8053BAFC); }
    J2DIndTexOrder(const J2DIndTexOrderInfo& info) { J2DIndTexOrderInfo::operator=(info); }
} J2DIndTexOrder;

typedef struct J2DIndTexMtxInfo {
    /* 0x00 */ f32 mMtx[2][3];
    /* 0x18 */ s8 mScaleExp;

    J2DIndTexMtxInfo& operator=(const J2DIndTexMtxInfo& other) {
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                mMtx[i][j] = other.mMtx[i][j];
            }
        }
        mScaleExp = other.mScaleExp;
        return *this;
    }
} J2DIndTexMtxInfo;

extern "C" const J2DIndTexMtxInfo lbl_80463234; /* j2dDefaultIndTexMtxInfo */

typedef struct J2DIndTexMtx : public J2DIndTexMtxInfo {
    J2DIndTexMtx() { J2DIndTexMtxInfo::operator=(lbl_80463234); }
    J2DIndTexMtx(const J2DIndTexMtxInfo& info) { J2DIndTexMtxInfo::operator=(info); }
} J2DIndTexMtx;

typedef struct J2DIndTexCoordScaleInfo {
    /* 0x0 */ u8 mScaleS;
    /* 0x1 */ u8 mScaleT;

    J2DIndTexCoordScaleInfo& operator=(const J2DIndTexCoordScaleInfo& other) {
        mScaleS = other.mScaleS;
        mScaleT = other.mScaleT;
        return *this;
    }
} J2DIndTexCoordScaleInfo;

extern "C" const J2DIndTexCoordScaleInfo lbl_8053BB08; /* j2dDefaultIndTexCoordScaleInfo */

typedef struct J2DIndTexCoordScale : public J2DIndTexCoordScaleInfo {
    J2DIndTexCoordScale() { J2DIndTexCoordScaleInfo::operator=(lbl_8053BB08); }
    J2DIndTexCoordScale(const J2DIndTexCoordScaleInfo& info) { J2DIndTexCoordScaleInfo::operator=(info); }
} J2DIndTexCoordScale;

/* The indirect texture part of a material */
typedef struct J2DIndInitData {
    /* 0x000 */ u8 mEnabled;
    /* 0x001 */ u8 mIndTexStageNum;
    /* 0x002 */ u8 unk_0x002[0x2];
    /* 0x004 */ J2DIndTexOrderInfo mIndTexOrder[4];
    /* 0x00C */ J2DIndTexMtxInfo mIndTexMtx[3];
    /* 0x060 */ J2DIndTexCoordScaleInfo mIndTexCoordScale[4];
    /* 0x068 */ J2DIndTevStageInfo mIndTevStage[16];
} J2DIndInitData; // size 0x128

/* JUtility::TColor */
struct JUTColor : public J2DGXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }
    JUTColor(J2DGXColor color) { *(J2DGXColor*)this = color; }
    JUTColor(u8 cR, u8 cG, u8 cB, u8 cA) { set((u32)((cR << 24) | (cG << 16) | (cB << 8) | cA)); }

    JUTColor& operator=(const JUTColor& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }

    u32 toUInt32() const { return *(u32*)&r; }
    void set(u32 color) { *(u32*)&r = color; }
    void set(u8 cR, u8 cG, u8 cB, u8 cA) {
        r = cR;
        g = cG;
        b = cB;
        a = cA;
    }
};

typedef struct J2DTevStageInfo {
    /* 0x00 */ u8 unk_0x00[0x14];
} J2DTevStageInfo; // size 0x14

typedef struct J2DTevSwapModeInfo {
    /* 0x0 */ u8 mRasSel;
    /* 0x1 */ u8 mTexSel;
    /* 0x2 */ u8 unk_0x2[2];
} J2DTevSwapModeInfo; // size 0x4

typedef struct J2DTevSwapModeTableInfo {
    /* 0x0 */ u8 mR;
    /* 0x1 */ u8 mG;
    /* 0x2 */ u8 mB;
    /* 0x3 */ u8 mA;
} J2DTevSwapModeTableInfo; // size 0x4

typedef struct J2DMaterialInitData {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 mCullModeIdx;
    /* 0x02 */ u8 mColorChanNumIdx;
    /* 0x03 */ u8 mTexGenNumIdx;
    /* 0x04 */ u8 mTevStageNumIdx;
    /* 0x05 */ u8 mDitherIdx;
    /* 0x06 */ u8 unk_0x06[0x2];
    /* 0x08 */ u16 mMatColorIdx[2];
    /* 0x0C */ u16 mColorChanIdx[4];
    /* 0x14 */ u16 mTexCoordIdx[8];
    /* 0x24 */ u16 mTexMtxIdx[8];
    /* 0x34 */ u8 unk_0x34[0x38 - 0x34];
    /* 0x38 */ u16 mTexNoIdx[8];
    /* 0x48 */ u16 mFontNoIdx;
    /* 0x4A */ u16 mTevKColorIdx[4];
    /* 0x52 */ u8 unk_0x52[0x72 - 0x52];
    /* 0x72 */ u16 mTevOrderIdx[16];
    /* 0x92 */ u16 mTevColorIdx[4];
    /* 0x9A */ u16 mTevStageIdx[16];
    /* 0xBA */ u8 unk_0xBA[0xDA - 0xBA];
    /* 0xDA */ u16 mTevSwapModeTableIdx[4];
    /* 0xE2 */ u16 mAlphaCompIdx;
    /* 0xE4 */ u16 mBlendIdx;
    /* 0xE6 */ u8 unk_0xE6[0xE8 - 0xE6];
} J2DMaterialInitData; // size 0xE8

/* The MAT1 block of a screen file: offsets from the block's start */
typedef struct J2DMaterialBlock {
    /* 0x00 */ u32 mType;
    /* 0x04 */ u32 mSize;
    /* 0x08 */ u16 mMaterialNum;
    /* 0x0A */ u8 unk_0x0A[0x2];
    /* 0x0C */ u32 mMaterialInitDataOffset;
    /* 0x10 */ u32 mMaterialIDOffset;
    /* 0x14 */ u32 mNameTableOffset;
    /* 0x18 */ u32 mIndInitDataOffset;
    /* 0x1C */ u32 mCullModeOffset;
    /* 0x20 */ u32 mMatColorOffset;
    /* 0x24 */ u32 mColorChanNumOffset;
    /* 0x28 */ u32 mColorChanInfoOffset;
    /* 0x2C */ u32 mTexGenNumOffset;
    /* 0x30 */ u32 mTexCoordInfoOffset;
    /* 0x34 */ u32 mTexMtxInfoOffset;
    /* 0x38 */ u32 mTexNoOffset;
    /* 0x3C */ u32 mFontNoOffset;
    /* 0x40 */ u32 mTevOrderInfoOffset;
    /* 0x44 */ u32 mTevColorOffset;
    /* 0x48 */ u32 mTevKColorOffset;
    /* 0x4C */ u32 mTevStageNumOffset;
    /* 0x50 */ u32 mTevStageInfoOffset;
    /* 0x54 */ u32 mTevSwapModeInfoOffset;
    /* 0x58 */ u32 mTevSwapModeTableInfoOffset;
    /* 0x5C */ u32 mAlphaCompInfoOffset;
    /* 0x60 */ u32 mBlendInfoOffset;
    /* 0x64 */ u32 mDitherOffset;
} J2DMaterialBlock; // size 0x68

typedef struct J2DMaterialFactory {
    /* 0x00 */ u16 mMaterialNum;
    /* 0x02 */ u8 unk_0x02[0x2];
    /* 0x04 */ J2DMaterialInitData* mpMaterialInitData;
    /* 0x08 */ u16* mpMaterialID;
    /* 0x0C */ J2DIndInitData* mpIndInitData;
    /* 0x10 */ J2DGXColor* mpMatColor;
    /* 0x14 */ u8* mpColorChanNum;
    /* 0x18 */ struct J2DColorChanInfo* mpColorChanInfo;
    /* 0x1C */ u8* mpTexGenNum;
    /* 0x20 */ struct J2DTexCoordInfo* mpTexCoordInfo;
    /* 0x24 */ struct J2DTexMtxInfo* mpTexMtxInfo;
    /* 0x28 */ u16* mpTexNo;
    /* 0x2C */ u16* mpFontNo;
    /* 0x30 */ u32* mpCullMode;
    /* 0x34 */ J2DTevOrder* mpTevOrderInfo;
    /* 0x38 */ GXColorS10* mpTevColor;
    /* 0x3C */ J2DGXColor* mpTevKColor;
    /* 0x40 */ u8* mpTevStageNum;
    /* 0x44 */ J2DTevStageInfo* mpTevStageInfo;
    /* 0x48 */ J2DTevSwapModeInfo* mpTevSwapModeInfo;
    /* 0x4C */ J2DTevSwapModeTableInfo* mpTevSwapModeTableInfo;
    /* 0x50 */ J2DAlphaCompInfo* mpAlphaCompInfo;
    /* 0x54 */ J2DBlendInfo* mpBlendInfo;
    /* 0x58 */ u8* mpDither;
} J2DMaterialFactory;

extern "C" {
extern const GXColorS10 lbl_8053BB00;             /* j2dDefaultTevColor */
extern const J2DGXColor lbl_8053BB0C;             /* j2dDefaultTevKColor */
extern J2DTevSwapModeInfo lbl_8053BB10;            /* j2dDefaultTevSwapMode */
extern J2DTevSwapModeTableInfo lbl_8053BB14;       /* default swap table: r, g, b, a */

J2DTevStage* fn_800A6650(J2DTevStage* self);                              /* J2DTevStage::J2DTevStage() */
void fn_800A66B8(J2DTevStage* self, const J2DTevStageInfo* info);         /* J2DTevStage::setTevStageInfo */
J2DTevStage* fn_800B12A0(J2DTevStage* self, const J2DTevStageInfo* info); /* J2DTevStage::J2DTevStage(info) */
}

/* J2DTevStage::setTevSwapModeInfo */
static inline void J2DTevStage_setTevSwapModeInfo(J2DTevStage* self, const J2DTevSwapModeInfo* info) {
    self->mData[7] = (self->mData[7] & ~0x0C) | (info->mTexSel << 2);
    self->mData[7] = (self->mData[7] & ~0x03) | info->mRasSel;
}

/* J2DTevSwapModeTable::setTevSwapModeTableInfo */
static inline void J2DTevSwapModeTable_setTevSwapModeTableInfo(J2DTevSwapModeTable* self,
                                                               const J2DTevSwapModeTableInfo* info) {
    self->mIndex = (info->mR << 6) + (info->mG << 4) + (info->mB << 2) + info->mA;
}

extern "C" const J2DIndTexMtxInfo lbl_80463234;    /* j2dDefaultIndTexMtxInfo */
extern "C" const J2DIndTexCoordScaleInfo lbl_8053BB08; /* j2dDefaultIndTexCoordScaleInfo */
#pragma cplusplus reset

typedef struct J2DIndBlockFull {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mIndTexStageNum;
    /* 0x05 */ J2DIndTexOrder mIndTexOrder[4];
    /* 0x10 */ J2DIndTexMtx mIndTexMtx[3];
    /* 0x64 */ J2DIndTexCoordScale mIndTexCoordScale[4];
} J2DIndBlockFull;

extern const J2DTevOrder lbl_8053BAF8;         /* j2dDefaultTevOrderInfo */
extern const J2DTevSwapModeTable lbl_8053BB24; /* j2dDefaultTevSwapModeTable */

/* J2DTevOrder::setTevOrderInfo(const J2DTevOrderInfo&) */
#pragma cplusplus on
static inline void J2DTevOrder_setTevOrderInfo(J2DTevOrder* __restrict self, const J2DTevOrder* __restrict info) {
    self->mTexCoordID = info->mTexCoordID;
    self->mTexMapID = info->mTexMapID;
    self->mColorChannelID = info->mColorChannelID;
}
#pragma cplusplus reset

extern void* lbl_80499D58[]; /* J2DTevBlock4's vtable */
extern void* lbl_80499ED0[]; /* J2DTevBlock1's vtable */
extern void* lbl_80499E14[]; /* J2DTevBlock2's vtable */
void fn_80092984(JUTTexture* self, s32 texMapID); /* JUTTexture::load(GXTexMapID) */
extern void* lbl_80499F8C[]; /* J2DTevBlock's vtable */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void fn_8009711C(s32* color);                                                /* JUtility::TColor::TColor() */
J2DIndTevStage* fn_800A7298(J2DIndTevStage* self);                           /* J2DIndTevStage::J2DIndTevStage() */
J2DTevSwapModeTable* fn_800A732C(J2DTevSwapModeTable* self);                 /* J2DTevSwapModeTable::J2DTevSwapModeTable() */
void fn_800A7338(void);                                                      /* J2DGXColorS10::J2DGXColorS10() */
J2DTevOrder* fn_800A733C(J2DTevOrder* self);                                 /* J2DTevOrder::J2DTevOrder() */

#pragma cplusplus on
extern "C" void dtor_80084580(void* ptr);                     /* operator delete */
extern "C" void dtor_80092364(JUTTexture* self, s16 destroy); /* JUTTexture::~JUTTexture() */
extern "C" void dtor_8009EC54(void* self, s16 destroy);       /* J2DTextBox::~J2DTextBox() */

extern "C" void dtor_8009828C(void* self, s16 destroy);       /* J2DPicture::~J2DPicture() */

extern "C" void* lbl_8049A0A8[]; /* J2DPictureEx's vtable */
extern "C" void* lbl_8049A1F8[]; /* J2DTextBoxEx's vtable */

/* GXSetTevIndirect */
extern "C" void fn_8005E4A4(s32 tevStage, s32 indStage, s32 format, s32 biasSel, s32 mtxSel, s32 wrapS, s32 wrapT,
                            u8 addPrev, u8 utcLod, s32 alphaSel);
/* GXSetIndTexMtx */
extern "C" void fn_8005E510(s32 mtxID, const f32 offset[2][3], s8 scaleExp);
/* GXSetIndTexCoordScale */
extern "C" void fn_8005E688(s32 indStage, s32 scaleS, s32 scaleT);

typedef struct J2DVec {
    /* 0x0 */ f32 x, y, z;
} J2DVec;

typedef struct J2DTextureSRTInfo {
    /* 0x00 */ f32 mScaleX;
    /* 0x04 */ f32 mScaleY;
    /* 0x08 */ f32 mRotationDeg;
    /* 0x0C */ f32 mTranslationX;
    /* 0x10 */ f32 mTranslationY;
} J2DTextureSRTInfo; // size 0x14

typedef struct J2DTexMtxInfo {
    /* 0x00 */ u8 mTexMtxType;
    /* 0x01 */ u8 mTexMtxDCC; // 0: Maya-independent, 1: Maya
    /* 0x04 */ J2DVec mCenter;
    /* 0x10 */ J2DTextureSRTInfo mTexSRT;

    J2DTexMtxInfo& operator=(const J2DTexMtxInfo& other) {
        mCenter.x = other.mCenter.x;
        mCenter.y = other.mCenter.y;
        mCenter.z = other.mCenter.z;
        mTexMtxType = other.mTexMtxType;
        mTexMtxDCC = other.mTexMtxDCC;
        mTexSRT.mScaleX = other.mTexSRT.mScaleX;
        mTexSRT.mScaleY = other.mTexSRT.mScaleY;
        mTexSRT.mRotationDeg = other.mTexSRT.mRotationDeg;
        mTexSRT.mTranslationX = other.mTexSRT.mTranslationX;
        mTexSRT.mTranslationY = other.mTexSRT.mTranslationY;
        return *this;
    }
} J2DTexMtxInfo; // size 0x24

typedef struct J2DTexMtx : public J2DTexMtxInfo {
    /* 0x24 */ f32 mTexMtx[3][4];

    J2DTexMtx(const J2DTexMtxInfo& info) { J2DTexMtxInfo::operator=(info); }

    void* operator new(u32 size) { return fn_80084370(size); }

    void setTexMtxInfo(J2DTexMtxInfo info) { *(J2DTexMtxInfo*)this = info; }
    const J2DTexMtxInfo& getTexMtxInfo() const { return *this; }
} J2DTexMtx; // size 0x54

extern "C" void fn_800B5CFC(J2DTexMtx* self); /* J2DTexMtx::calc */

struct J2DTexCoordInfo {
    /* 0x0 */ u8 mTexGenType;
    /* 0x1 */ u8 mTexGenSrc;
    /* 0x2 */ u8 mTexGenMtx;
    /* 0x3 */ u8 field_0x3;

    J2DTexCoordInfo& operator=(const J2DTexCoordInfo& other) {
        mTexGenType = other.mTexGenType;
        mTexGenSrc = other.mTexGenSrc;
        mTexGenMtx = other.mTexGenMtx;
        return *this;
    }
}; // size 0x4

extern "C" const J2DTexCoordInfo lbl_804631F0[8]; /* j2dDefaultTexCoordInfo */

typedef struct J2DTexCoord {
    /* 0x0 */ u8 unk_0x0[0x4];
} J2DTexCoord; // size 0x4

/* J2DTexCoord::setTexCoordInfo(const J2DTexCoordInfo&) */
static inline void J2DTexCoord_setTexCoordInfo(J2DTexCoord* self, const J2DTexCoordInfo* info) {
    self->unk_0x0[0] = info->mTexGenType;
    self->unk_0x0[1] = info->mTexGenSrc;
    self->unk_0x0[2] = info->mTexGenMtx;
}

typedef struct J2DTexGenBlock {
    /* 0x00 */ u32 mTexGenNum;
    /* 0x04 */ J2DTexCoord mTexCoord[8];
    /* 0x24 */ J2DTexMtx* mTexMtx[8];
    /* 0x44 */ void* vtable;
} J2DTexGenBlock; // size 0x48

extern "C" void* lbl_8049A048[]; /* J2DTexGenBlock's vtable */
extern "C" void* lbl_8049A090[]; /* J2DMaterial's vtable */
extern "C" void* lbl_8049A09C[]; /* J2DColorBlock's vtable */
extern "C" J2DTexCoord* fn_800AF03C(J2DTexCoord* self);          /* J2DTexCoord::J2DTexCoord() */
extern "C" struct J2DColorChan* fn_800AF0A4(struct J2DColorChan* self); /* J2DColorChan::J2DColorChan() */
extern "C" const J2DTexMtxInfo lbl_80463210; /* j2dDefaultTexMtxInfo */

/* J2DTexGenBlock::setTexMtx(u32, const J2DTexMtx&) */
extern "C" void fn_800A6F6C(J2DTexGenBlock* self, u32 index, const J2DTexMtx& texMtx);

/* GXLoadTexMtxImm */
extern "C" void fn_8005FEC8(const f32 mtx[3][4], u32 id, s32 type);
/* J2DTexMtx::getTextureMtx */
extern "C" void fn_800B5D64(J2DTexMtx* self, const J2DTextureSRTInfo* info, J2DVec center, f32 mtx[3][4]);
/* J2DTexMtx::getTextureMtxMaya */
extern "C" void fn_800B5EF4(J2DTexMtx* self, const J2DTextureSRTInfo* info, f32 mtx[3][4]);

extern "C" f64 fn_8006FCD4(f64 x); /* cos */
extern "C" f64 fn_8007023C(f64 x); /* sin */

static inline f32 cosf(f32 x) { return (f32)fn_8006FCD4(x); }
static inline f32 sinf(f32 x) { return (f32)fn_8007023C(x); }

typedef struct J3DTransformInfo J3DTransformInfo;

typedef struct J2DAnmTransformKey {
    /* 0x08 */ virtual ~J2DAnmTransformKey();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void getTransform(u16 index, J3DTransformInfo* info) const;
    /* 0x14 */ virtual void calcTransform(f32 frame, u16 index, J3DTransformInfo* info) const;

    f32 getFrame() const { return mFrame; }

    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
} J2DAnmTransformKey;
#pragma cplusplus reset

typedef struct JUTNameTab {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xC];
} JUTNameTab; // size 0x10

typedef struct J2DAnmBase {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x06 */ s16 mFrameMax;
    /* 0x08 */ f32 mFrame;
    /* 0x0C */ s32 unk_0x0C;
} J2DAnmBase; // size 0x10

static inline f32 J2DAnmBase_getFrame(const J2DAnmBase* self) { return self->mFrame; }

struct J2DAnmColor {
    /* 0x00 */ J2DAnmBase base;
    /* 0x10 */ u8 unk_0x10[0x8];
    /* 0x18 */ u16 mUpdateMaterialNum;
    /* 0x1C */ u16* mUpdateMaterialID;
    /* 0x20 */ JUTNameTab mUpdateMaterialName;
};

typedef struct J2DAnmColorKeyTable J2DAnmColorKeyTable;

typedef struct J2DAnmColorKey {
    /* 0x00 */ J2DAnmColor base;
    /* 0x30 */ s16* mRValues;
    /* 0x34 */ s16* mGValues;
    /* 0x38 */ s16* mBValues;
    /* 0x3C */ s16* mAValues;
    /* 0x40 */ J2DAnmColorKeyTable* mAnmTable;
} J2DAnmColorKey;

typedef struct J2DAnmColorFullTable {
    /* 0x0 */ u16 mRMaxFrame;
    /* 0x2 */ u16 mROffset;
    /* 0x4 */ u16 mGMaxFrame;
    /* 0x6 */ u16 mGOffset;
    /* 0x8 */ u16 mBMaxFrame;
    /* 0xA */ u16 mBOffset;
    /* 0xC */ u16 mAMaxFrame;
    /* 0xE */ u16 mAOffset;
} J2DAnmColorFullTable; // size 0x10

typedef struct J2DAnmColorFull {
    /* 0x00 */ J2DAnmColor base;
    /* 0x30 */ u8* mRValues;
    /* 0x34 */ u8* mGValues;
    /* 0x38 */ u8* mBValues;
    /* 0x3C */ u8* mAValues;
    /* 0x40 */ J2DAnmColorFullTable* mAnmTable;
} J2DAnmColorFull;

typedef struct J2DAnmVtxColorFull {
    /* 0x00 */ J2DAnmBase base;
    /* 0x10 */ u16 mAnmTableNum[2];
    /* 0x14 */ void* mVtxColorIndexData[2];
    /* 0x1C */ u16* mVtxColorIndexPointer[2];
    /* 0x24 */ J2DAnmColorFullTable* mAnmTable[2];
    /* 0x2C */ u8* mRValues;
    /* 0x30 */ u8* mGValues;
    /* 0x34 */ u8* mBValues;
    /* 0x38 */ u8* mAValues;
} J2DAnmVtxColorFull;

typedef struct J2DAnmVtxColorKey {
    /* 0x00 */ J2DAnmBase base;
    /* 0x10 */ u16 mAnmTableNum[2];
    /* 0x14 */ void* mVtxColorIndexData[2];
    /* 0x1C */ u16* mVtxColorIndexPointer[2];
    /* 0x24 */ J2DAnmColorKeyTable* mAnmTable[2];
    /* 0x2C */ s16* mRValues;
    /* 0x30 */ s16* mGValues;
    /* 0x34 */ s16* mBValues;
    /* 0x38 */ s16* mAValues;
} J2DAnmVtxColorKey;

typedef struct J2DAnmVisibilityFullTable {
    /* 0x0 */ u16 mMaxFrame;
    /* 0x2 */ u16 mOffset;
} J2DAnmVisibilityFullTable; // size 0x4

struct J2DAnmVisibilityFull {
    /* 0x00 */ J2DAnmBase base;
    /* 0x10 */ u8 unk_0x10[0x4];
    /* 0x14 */ J2DAnmVisibilityFullTable* mAnmTable;
    /* 0x18 */ u8* mValues;
};

#pragma cplusplus on
struct J2DResReference;

typedef struct J2DScreen {
    /* 0x000 */ u8 unk_0x000[0x108];
    /* 0x108 */ J2DResReference* mTexRes;
    /* 0x10C */ J2DResReference* mFontRes;
    /* 0x110 */ JUTNameTab* mNameTable;
} J2DScreen;

/* See text_80097064.c */
struct J2DPrint {
    void setFontSize(f32 sizeX, f32 sizeY) {
        mFontSizeX = sizeX > 0.0f ? sizeX : 0.0f;
        mFontSizeY = sizeY > 0.0f ? sizeY : 0.0f;
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x50 - 0x4];
    /* 0x50 */ f32 mFontSizeX;
    /* 0x54 */ f32 mFontSizeY;
    /* 0x58 */ s16 mTabWidth;
    /* 0x5A */ u8 unk_0x5A;
}; // size 0x5C

extern "C" {
/* J2DPrint::J2DPrint(JUTFont*, f32, f32, TColor, TColor, TColor, TColor) */
J2DPrint* fn_8009AB8C(J2DPrint* self, JUTFont* font, f32 charSpacing, f32 lineSpacing, JUTColor charColor, JUTColor gradColor,
                      JUTColor black, JUTColor white);
void* fn_8009AC20(void* self, s16 flag);                                           /* J2DPrint::~J2DPrint */
void fn_8009AF54(J2DPrint* self, f32 x, f32 y);                                    /* J2DPrint::locate */
f32 fn_8009AF70(J2DPrint* self, f32 x, f32 y, u8 alpha, const char* format, ...);  /* J2DPrint::print */
/* J2DPrint::printReturn */
void fn_8009B090(J2DPrint* self, const char* string, f32 width, f32 height, int hBinding, int vBinding, f32 x, f32 y,
                 u8 alpha);
void fn_80046898(Mtx mtx);                                                         /* PSMTXIdentity */
void fn_8005E8B8(u8 num);                                                          /* GXSetNumIndStages */
void fn_8005E8DC(s32 tevStage);                                                    /* GXSetTevDirect */
void fn_8005EE30(s32 table, s32 red, s32 green, s32 blue, s32 alpha);              /* GXSetTevSwapModeTable */
void fn_8005FDF4(const Mtx mtx, u32 id);                                           /* GXLoadPosMtxImm */
void fn_8005FE94(u32 id);                                                          /* GXSetCurrentMtx */
}
#pragma cplusplus reset

s32 fn_8008E9F4(const JUTNameTab* self, const char* name); /* JUTNameTab::getIndex */
const char* fn_8008EA8C(const JUTNameTab* self, u16 index); /* JUTNameTab::getName */

typedef struct J3DAnmKeyTableBase {
    /* 0x0 */ u16 mMaxFrame;
    /* 0x2 */ u16 mOffset;
    /* 0x4 */ u16 mType;
} J3DAnmKeyTableBase; // size 0x6

struct J2DAnmColorKeyTable {
    /* 0x00 */ J3DAnmKeyTableBase mRInfo;
    /* 0x06 */ J3DAnmKeyTableBase mGInfo;
    /* 0x0C */ J3DAnmKeyTableBase mBInfo;
    /* 0x12 */ J3DAnmKeyTableBase mAInfo;
}; // size 0x18

/* One axis' key tables */
typedef struct J3DAnmTransformKeyTable {
    /* 0x0 */ J3DAnmKeyTableBase mScaleInfo;
    /* 0x6 */ J3DAnmKeyTableBase mRotationInfo;
    /* 0xC */ J3DAnmKeyTableBase mTranslateInfo;
} J3DAnmTransformKeyTable; // size 0x12

typedef struct J3DTextureSRTInfo {
    /* 0x00 */ f32 mScaleX;
    /* 0x04 */ f32 mScaleY;
    /* 0x08 */ s16 mRotation;
    /* 0x0C */ f32 mTranslationX;
    /* 0x10 */ f32 mTranslationY;
} J3DTextureSRTInfo; // size 0x14

#pragma cplusplus on
extern "C" f32 fn_800BA194(const J3DAnmKeyTableBase* table, const s16* data, f32 frame);
extern "C" f32 fn_800BA3C8(const J3DAnmKeyTableBase* table, const f32* data, f32 frame);

typedef struct J2DAnmTextureSRTKey {
    u16 getUpdateMaterialNum() const { return mTrackNum / 3; }
    u16 getUpdateMaterialID(u16 index) const { return mUpdateMaterialID[index]; }
    u8 getUpdateTexMtxID(u16 index) const { return mUpdateTexMtxID[index]; }

    /* 0x00 */ J2DAnmBase base;
    /* 0x10 */ s32 mDecShift;
    /* 0x14 */ u16 mTrackNum; // three tracks per material
    /* 0x18 */ J3DAnmTransformKeyTable* mAnmTable;
    /* 0x1C */ u8 unk_0x1C[0x8];
    /* 0x24 */ f32* mScaleData;
    /* 0x28 */ s16* mRotationData;
    /* 0x2C */ f32* mTranslateData;
    /* 0x30 */ u8* mUpdateTexMtxID;
    /* 0x34 */ u16* mUpdateMaterialID;
    /* 0x38 */ JUTNameTab mUpdateMaterialName;
    /* 0x48 */ u8 unk_0x48[0x28];
    /* 0x70 */ JUTNameTab mPostUpdateMaterialName;
} J2DAnmTextureSRTKey;
#pragma cplusplus reset

typedef struct J2DAnmTexPatternTIMGPointer {
    /* 0x0 */ const ResTIMG* mRes;
    /* 0x4 */ JUTPalette* mPalette;
} J2DAnmTexPatternTIMGPointer; // size 0x8

typedef struct J2DAnmTexPatternFullTable {
    /* 0x0 */ u16 mMaxFrame;
    /* 0x2 */ u16 mOffset;
    /* 0x4 */ u8 mTexNo;
    /* 0x6 */ u16 unk_0x06;
} J2DAnmTexPatternFullTable; // size 0x8

typedef struct J2DAnmTexPattern {
    /* 0x00 */ J2DAnmBase base;
    /* 0x10 */ u16* mValues;
    /* 0x14 */ J2DAnmTexPatternFullTable* mAnmTable;
    /* 0x18 */ u8 unk_0x18[0x2];
    /* 0x1A */ u16 mUpdateMaterialNum;
    /* 0x1C */ u16* mUpdateMaterialID;
    /* 0x20 */ JUTNameTab mUpdateMaterialName;
    /* 0x30 */ J2DAnmTexPatternTIMGPointer* mTIMGPtrArray;
} J2DAnmTexPattern;

/* Key tables of one TEV register's four components, and the register they animate */
typedef struct J2DAnmTevRegKeyTable {
    /* 0x00 */ J3DAnmKeyTableBase mRInfo;
    /* 0x06 */ J3DAnmKeyTableBase mGInfo;
    /* 0x0C */ J3DAnmKeyTableBase mBInfo;
    /* 0x12 */ J3DAnmKeyTableBase mAInfo;
    /* 0x18 */ u8 mRegID;
    /* 0x1A */ u16 unk_0x1A;
} J2DAnmTevRegKeyTable; // size 0x1C

typedef struct J2DAnmTevRegKey {
    /* 0x00 */ J2DAnmBase base;
    /* 0x10 */ u16 mCRegUpdateMaterialNum;
    /* 0x12 */ u16 mKRegUpdateMaterialNum;
    /* 0x14 */ u8 unk_0x14[0x10];
    /* 0x24 */ u16* mCRegUpdateMaterialID;
    /* 0x28 */ JUTNameTab mCRegUpdateMaterialName;
    /* 0x38 */ u16* mKRegUpdateMaterialID;
    /* 0x3C */ JUTNameTab mKRegUpdateMaterialName;
    /* 0x4C */ J2DAnmTevRegKeyTable* mAnmCRegKeyTable;
    /* 0x50 */ J2DAnmTevRegKeyTable* mAnmKRegKeyTable;
    /* 0x54 */ s16* mCRValues;
    /* 0x58 */ s16* mCGValues;
    /* 0x5C */ s16* mCBValues;
    /* 0x60 */ s16* mCAValues;
    /* 0x64 */ s16* mKRValues;
    /* 0x68 */ s16* mKGValues;
    /* 0x6C */ s16* mKBValues;
    /* 0x70 */ s16* mKAValues;
} J2DAnmTevRegKey;

#pragma cplusplus on
/* The animations attached to a J2DMaterial, and the material's index in each (0xFFFF: none) */
struct J2DMaterialAnmPointer {
    J2DMaterialAnmPointer() {
        s32 i;

        mAnmColor = 0;
        mColorIndex = 0xFFFF;
        mAnmTextureSRTKey = 0;
        for (i = 0; i < 8; i++) {
            mTextureSRTIndex[i] = 0xFFFF;
        }
        mAnmTexPattern = 0;
        for (i = 0; i < 8; i++) {
            mTexPatternIndex[i] = 0xFFFF;
        }
        mAnmTevRegKey = 0;
        for (i = 0; i < 4; i++) {
            mCRegIndex[i] = 0xFFFF;
        }
        for (i = 0; i < 4; i++) {
            mKRegIndex[i] = 0xFFFF;
        }
    }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x00 */ J2DAnmColor* mAnmColor;
    /* 0x04 */ J2DAnmTextureSRTKey* mAnmTextureSRTKey;
    /* 0x08 */ J2DAnmTexPattern* mAnmTexPattern;
    /* 0x0C */ J2DAnmTevRegKey* mAnmTevRegKey;
    /* 0x10 */ u16 mColorIndex;
    /* 0x12 */ u16 mTextureSRTIndex[8];
    /* 0x22 */ u16 mTexPatternIndex[8];
    /* 0x32 */ u16 mCRegIndex[4];
    /* 0x3A */ u16 mKRegIndex[4];
}; // size 0x44
#pragma cplusplus reset

extern void* lbl_804994B0[]; /* JUTNameTab's vtable */
extern void* lbl_80499B5C[]; /* J2DAnmBase's vtable */
extern void* lbl_8049A2B8[]; /* J2DAnmTevRegKey's vtable */
extern void* lbl_8049A2C8[]; /* J2DAnmTexPattern's vtable */
extern void* lbl_8049A2D8[]; /* J2DAnmTextureSRTKey's vtable */
extern void* lbl_8049A310[]; /* J2DAnmColorKey's vtable */
extern void* lbl_8049A338[]; /* J2DAnmColor's vtable */

extern void* lbl_80499B70[]; /* J2DIndBlockFull's vtable */
extern u8 lbl_80499BA8[];    /* J2DIndBlock's vtable */

/* __destroy_arr */
void fn_80066F84(void* array, void* dtor, u32 size, u32 count);
/* J2DIndTexMtx::~J2DIndTexMtx() */
J2DIndTexMtx* fn_800AE07C(J2DIndTexMtx* self, s16 flag);
/* J2DIndTexCoordScale::~J2DIndTexCoordScale() */
J2DIndTexCoordScale* fn_800AE0B8(J2DIndTexCoordScale* self, s16 flag);

/* __destroy_new_array */
void fn_80066F08(void* array, void* dtor);
/* J2DAnmTexPattern::J2DAnmTexPatternTIMGPointer::~J2DAnmTexPatternTIMGPointer() */
J2DAnmTexPatternTIMGPointer* fn_800B932C(J2DAnmTexPatternTIMGPointer* self, s16 flag);

#pragma cplusplus on
/* J2DDataManage: a list of named resources */
typedef struct J2DDataManageNode {
    /* 0x0 */ void* mData;
    /* 0x4 */ const char* mName;
    /* 0x8 */ struct J2DDataManageNode* mNext;
} J2DDataManageNode;

typedef struct J2DDataManage {
    /* 0x0 */ J2DDataManageNode* mList;
} J2DDataManage;

struct JSUInputStream {
    /* 0x08 */ virtual ~JSUInputStream();
    /* 0x0C */ virtual s32 getAvailable() const;
    /* 0x10 */ virtual s32 skip(s32 amount);
    /* 0x14 */ virtual u32 readData(void* buffer, s32 length);
};

typedef struct J2DResReference {
    /* 0x0 */ u16 mCount;
    /* 0x2 */ u16 mOffsets[1];
} J2DResReference;

struct JUTResReference {
    /* 0x000 */ u8 mType;
    /* 0x001 */ u8 mNameLength;
    /* 0x002 */ char mName[0x100];
}; // size 0x102

extern "C" {
void* fn_80084478(u32 size); /* operator new[] */
/* __construct_new_array */
void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count);
/* J2DAnmTexPattern::J2DAnmTexPatternTIMGPointer::J2DAnmTexPatternTIMGPointer() */
void fn_800B931C(UnkStruct_8002C54C* self);
/* JUTResReference::getResource(const void*, u32, JKRArchive*) */
void* fn_80092154(JUTResReference* self, const void* data, u32 resType, void* archive);
extern J2DDataManage* lbl_8053A9B0; /* J2DScreen::mDataManage */
}

typedef struct J2DColorChanInfo {
    /* 0x0 */ u8 field_0x0;
    /* 0x1 */ u8 mColorChan;
    /* 0x2 */ u8 field_0x2[2];
} J2DColorChanInfo; // size 0x4

typedef struct J2DColorChan {
    /* 0x0 */ u16 mColorChan;

    void setColorChanInfo(const J2DColorChanInfo& info) { mColorChan = info.mColorChan; }
    u8 getMatSrc() const { return mColorChan & 1; }
} J2DColorChan; // size 0x2

typedef struct J2DColorBlock {
    /* 0x00 */ JUTColor mMatColor[2];
    /* 0x08 */ u8 mColorChanNum;
    /* 0x0A */ J2DColorChan mColorChan[4];
    /* 0x12 */ u8 mCullMode;
    /* 0x14 */ void* vtable;
} J2DColorBlock; // size 0x18

extern "C" {
s32 fn_8006D828(const char* a, const char* b);                   /* strcmp */
s32 fn_80086AF8(JSUInputStream* self, void* buffer, s32 length); /* JSUInputStream::read */
extern const J2DGXColor lbl_8053BAF4;                            /* j2dDefaultColInfo */
extern J2DColorChanInfo lbl_8053BB20;                            /* j2dDefaultColorChanInfo */
}

#define J2DPICTUREEX_STREAM_DECLS
struct JSURandomInputStream : public JSUInputStream {
    /* 0x18 */ virtual s32 getLength() const;
    /* 0x1C */ virtual s32 getPosition() const;
    /* 0x20 */ virtual s32 seekPos(s32 offset, s32 whence);
};

/* The header of a block in a screen resource */
struct J2DScrnBlockHeader {
    /* 0x0 */ u32 mTag;
    /* 0x4 */ s32 mSize;
}; // size 0x8

/* A J2DPictureEx's data in a screen resource, after its pane block */
struct J2DPictureExInfo {
    /* 0x00 */ u16 unk_0x00;
    /* 0x02 */ u16 mAnmVisibilityIndex;
    /* 0x04 */ u16 mMaterialIndex;
    /* 0x06 */ u16 unk_0x06;
    /* 0x08 */ u16 mVtxColorIndex[4];
    /* 0x10 */ TVec2S16 mTexCoord[4];
    /* 0x20 */ u32 mCornerColor[4];
}; // size 0x30

extern "C" {
void fn_80097064(J2DPictureEx* self); /* J2DPicture::J2DPicture() */
void fn_80097128(void);               /* JGeometry::TVec2<s16>::TVec2 */
s32 fn_80086CC0(JSURandomInputStream* self, void* buffer, s32 length); /* JSURandomInputStream::peek */
s32 fn_80086D7C(JSURandomInputStream* self, s32 offset, s32 whence);   /* JSURandomInputStream::seek */
/* J2DPane::makePaneExStream */
void fn_80096684(struct J2DPane* self, struct J2DPane* parent, JSURandomInputStream* stream);

void fn_800468F8(const Mtx a, const Mtx b, Mtx ab);                               /* PSMTXConcat */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac);                /* GXSetVtxAttrFmt */
void fn_8005B6BC(s32 dst, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx); /* GXSetTexCoordGen2 */
void fn_8005B93C(u8 numTexGens);                                                  /* GXSetNumTexGens */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                                   /* GXBegin */
void fn_8005C46C(GXCullMode mode);                                                /* GXSetCullMode */
void fn_8005D2D8(s32 chan, J2DGXColor color);                                     /* GXSetChanMatColor */
void fn_8005D3C8(u8 numChans);                                                    /* GXSetNumChans */
/* GXSetChanCtrl */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn);
void fn_800B5CCC(J2DTexMtx* self, u32 index); /* J2DTexMtx::load(u32) */
}

#define J2D_DECLS_AT_TOP
/* the GX write gather pipe */
typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    s16 s16;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor1u32(const u32 color) {
    GXWGFifo.u32 = color;
}

static inline void GXTexCoord2s16(const s16 s, const s16 t) {
    GXWGFifo.s16 = s;
    GXWGFifo.s16 = t;
}

/* The preset TEV stage settings a J2DPictureEx can use (index into setStage's tables) */
typedef enum J2DPictureExStage {
    J2DPICTUREEX_STAGE_TEXTURE,               // texture * vertex color
    J2DPICTUREEX_STAGE_INTENSITY,             // the same, for a texture without alpha
    J2DPICTUREEX_STAGE_BLEND_FIRST,           // texture * blend ratio
    J2DPICTUREEX_STAGE_BLEND_NEXT,            // the same, added to the previous stage
    J2DPICTUREEX_STAGE_MODULATE,              // previous stage * vertex color
    J2DPICTUREEX_STAGE_BLACK_WHITE_TEXTURE,   // black to white by the texture
    J2DPICTUREEX_STAGE_BLACK_WHITE_INTENSITY, // the same, for a texture without alpha
    J2DPICTUREEX_STAGE_BLACK_WHITE_BLEND      // black to white by the previous stage
} J2DPictureExStage;

/* TEV inputs and operation of one J2DPictureExStage */
typedef struct J2DPictureExStageArgs {
    /* 0x0 */ u8 a, b, c, d;
} J2DPictureExStageArgs; // size 0x4

typedef struct J2DPictureExStageOp {
    /* 0x0 */ u8 op, bias, scale, clamp, reg;
} J2DPictureExStageOp; // size 0x5

typedef struct J2DAnmTransform J2DAnmTransform;

extern "C" {
void* fn_8009DB08(const char* name);
void fn_800B407C(J2DPictureEx* self, u8 textureNum);
/* J2DPictureEx::insertCommon */
void fn_800B2508(J2DPictureEx* self, u8 index, f32 blend);
/* J2DPictureEx::isInsert */
bool fn_800B283C(const J2DPictureEx* self, u8 index);
/* J2DPictureEx::isRemove */
bool fn_800B2C0C(J2DPictureEx* self, u8 index);
/* J2DPictureEx::setTevOrder */
void fn_800B38C4(J2DPictureEx* self, u8 textureNum, u8 stageNum, bool hasBlackWhite);
/* J2DPictureEx::setTevStage */
void fn_800B3AC0(J2DPictureEx* self, u8 textureNum, u8 stageNum, bool hasBlackWhite);
/* J2DPictureEx::setStage(J2DTevStage*, stage_enum) */
void fn_800B3D7C(J2DPictureEx* self, J2DTevStage* stage, J2DPictureExStage type);
/* J2DPictureEx::setTevKColorSel */
void fn_800B4520(J2DPictureEx* self, u8 stageNum);
/* J2DPictureEx::setTevKAlphaSel */
void fn_800B45D0(J2DPictureEx* self, u8 stageNum);
/* J2DPictureEx::shiftSetBlendRatio */
void fn_800B4680(J2DPictureEx* self, u8 index, f32 blend, bool isColor, bool insert);
/* J2DPictureEx::getBlackWhite */
bool fn_800B5184(const J2DPictureEx* self, JUTColor* black, JUTColor* white);
/* JUTTexture::storeTIMG */
void fn_800925B8(JUTTexture* self, const ResTIMG* img, JUTPalette* palette, s32 tlutName);
s32 fn_8009A69C(J2DPictureEx* self, const ResTIMG* img, u8 index);
/* J2DPane::setCullBack(GXCullMode) */
void fn_80096578(struct J2DPane* self, GXCullMode cullMode);
/* J2DPane::setAnimation(J2DAnmTransform*) */
void fn_80096B7C(struct J2DPane* self, struct J2DAnmTransform* anm);
/* J2DPane::setAnimation(J2DAnmBase*) */
void fn_80096A94(struct J2DPane* self, J2DAnmBase* anm);
/* J2DPane::animationPane */
const J2DAnmTransform* fn_80096E40(J2DTextBoxEx* self, const J2DAnmTransform* transform);
/* J2DMaterial::setAnimation(J2DAnmTextureSRTKey*) */
void fn_800AF738(J2DMaterial* self, J2DAnmTextureSRTKey* anm);
/* J2DMaterial::setAnimation(J2DAnmTexPattern*) */
void fn_800AF8DC(J2DMaterial* self, J2DAnmTexPattern* anm);
/* J2DMaterial::setAnimation(J2DAnmTevRegKey*) */
void fn_800AFA70(J2DMaterial* self, J2DAnmTevRegKey* anm);
/* J2DAnmVisibilityFull::getVisibility */
void fn_800B95C0(const J2DAnmVisibilityFull* self, u16 index, u8* visible);
/* J2DTextBoxEx::isSetBlackWhite */
bool fn_800B7578(const J2DTextBoxEx* self, JUTColor black, JUTColor white);
}

/* J2DTextBoxEx::setTevOrder */
static inline void J2DTextBoxEx_setTevOrder(J2DTextBoxEx* self, bool twoStages) {
    /* high byte: texture coordinate and map, low byte: color channel */
    u16 tevOrder[2];

    if (!twoStages) {
        tevOrder[0] = 0x0004;
        tevOrder[1] = 0xFFFF;
    } else {
        tevOrder[0] = 0x00FF;
        tevOrder[1] = 0xFF04;
    }
    for (u8 i = 0; i < 2; i++) {
        if (self->mMaterial->getTevBlock()->getMaxStage() > i) {
            s32 orderInfo = tevOrder[i];
            u8 texID = orderInfo >> 8;
            J2DTevOrder order;
            order.mTexCoordID = texID;
            order.mTexMapID = texID;
            order.mColorChannelID = orderInfo;
            self->mMaterial->getTevBlock()->setTevOrder(i, order);
        }
    }
}

/* Cubic between two keys: (time, value, tangent) */
static inline f32 J3DHermiteInterpolation(f32 frame, f32 time0, f32 value0, f32 tangent0, f32 time1, f32 value1,
                                          f32 tangent1) {
    f32 elapsed = frame - time0;
    f32 t = elapsed / (time1 - time0);
    f32 t2 = t * t;
    f32 doubleT = t + t;
    f32 t2MinusT = t2 - t;
    f32 value = value0 + (doubleT * t2MinusT - t2) * (value0 - value1);
    f32 slope = t * tangent0 - (tangent0 + tangent0 * t2MinusT + tangent1 * t2MinusT);

    return value - elapsed * slope;
}

/* The same cubic for s16 keys */
static inline f32 J3DHermiteInterpolationS(f32 frame, const s16* time0, const s16* value0, const s16* tangent0,
                                           const s16* time1, const s16* value1, const s16* tangent1) {
    f32 start = *time0;
    f32 length = *time1 - start;
    f32 from = *value0;
    f32 to = *value1;
    f32 t = (frame - start) / length;
    f32 slope = *tangent0;
    f32 excess = (to - from) - length * slope;
    f32 t2 = t * t;
    f32 cubic = t2 * (*tangent1 * length + from - to - excess);

    return excess * t2 + ((length * slope + cubic) * t + from) - cubic;
}

#define GX_LOAD_INDX_A 0x20
#define GX_LOAD_INDX_B 0x28

static inline void J3DFifoLoadIndx(u8 cmd, u16 index, u16 addr) {
    GXWGFifo.u8 = cmd;
    GXWGFifo.u16 = index;
    GXWGFifo.u16 = addr;
}

typedef struct J3DTexCoordScaleInfo {
    /* 0x0 */ u16 mScaleS;
    /* 0x2 */ u16 mScaleT;
    /* 0x4 */ u16 mWrapS;
    /* 0x6 */ u16 mWrapT;
} J3DTexCoordScaleInfo; // size 0x8

typedef struct J3DSys {
    /* 0x000 */ Mtx mViewMtx;
    /* 0x030 */ u8 unk_0x30[0x4];
    /* 0x034 */ u32 mFlags;
    /* 0x038 */ struct J3DModel* mModel;
    /* 0x03C */ struct J3DMatPacket* mMatPacket;
    /* 0x040 */ struct J3DShapePacket* mShapePacket;
    /* 0x044 */ struct J3DShape* mShape;
    /* 0x048 */ struct J3DDrawBuffer* mDrawBuffer[2];
    /* 0x050 */ u32 mDrawMode;
    /* 0x054 */ u32 mMaterialMode;
    /* 0x058 */ struct J3DTexture* mTexture;
    /* 0x05C */ u8 unk_0x5C[0xA8];
    /* 0x104 */ Mtx* mModelDrawMtx;
    /* 0x108 */ f32 (*mModelNrmMtx)[3][3];
    /* 0x10C */ void* mVtxPos;
    /* 0x110 */ void* mVtxNrm;
    /* 0x114 */ void* mVtxCol;
    /* 0x118 */ f32* mNBTScale;
} J3DSys;

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj; // size 0x20

extern "C" {
extern u8 lbl_80499B34[];    /* JSUInputStream's vtable */
extern u8 lbl_80499B48[];    /* JSUInputStream's vtable */
extern u8 lbl_8049A2E8[];    /* JSURandomInputStream's vtable */
extern u8 lbl_8049A2FC[];    /* JSURandomInputStream's vtable */
extern void* lbl_8049A324[]; /* J2DAnmColorKey's vtable */
extern u8 lbl_8049A34C[];    /* JSURandomInputStream's vtable */
extern void* lbl_8049A364[]; /* J2DAnmTransformFull's vtable (inferred) */

extern J3DTexCoordScaleInfo lbl_80536E3C[8]; /* J3DSys::sTexCoordScaleTable */
extern J2DGXColor lbl_80539DB8;              /* ColorBlack (inferred) */
extern J2DGXColor lbl_80539DBC;              /* ColorWhite (inferred) */
extern u8 lbl_8049A380[0x10];                /* NullTexData (inferred) */
extern const f32 lbl_8049A3C0[2][3];         /* IndMtx (inferred) */

void fn_800C19AC(void); /* makeTexCoordTable */
void fn_800C1B0C(void); /* makeAlphaCmpTable */
void fn_800C1C3C(void); /* makeZModeTable */
void fn_800C1D74(void); /* makeTevSwapTable */

void fn_8005C4B0(u8 enable);                  /* GXSetCoPlanar */
void fn_8005D1E8(s32 chan, J2DGXColor color); /* GXSetChanAmbColor */
/* GXInitTexObj */
void fn_8005D6E0(GXTexObj* obj, const void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap);
void fn_8005DC74(GXTexObj* obj, s32 mapID);                   /* GXLoadTexObj */
void fn_8005E7CC(s32 indStage, s32 texCoord, s32 texMap);     /* GXSetIndTexOrder */
void fn_8005F11C(u8 numStages);                               /* GXSetNumTevStages */
/* GXSetFog */
void fn_8005F144(s32 type, f32 startZ, f32 endZ, f32 nearZ, f32 farZ, J2DGXColor color);
void fn_8005F368(u8 enable, u16 center, const void* table);      /* GXSetFogRangeAdj */
void fn_8005F4E0(u32 updateEnable);                              /* GXSetColorUpdate */
void fn_8005F50C(u8 updateEnable);                               /* GXSetAlphaUpdate */
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable); /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                  /* GXSetZCompLoc */

/* J3DSys, names inferred from J3DGraphBase */
void fn_800BAEB8(J3DSys* self); /* reinitGenMode */
void fn_800BAF04(J3DSys* self); /* reinitLighting */
void fn_800BAFB0(J3DSys* self); /* reinitTransform */
void fn_800BB0B4(J3DSys* self); /* reinitTexture */
void fn_800BB158(J3DSys* self); /* reinitTevStages */
void fn_800BB460(J3DSys* self); /* reinitIndStages */
void fn_800BB558(J3DSys* self); /* reinitPixelProc */
J3DSys* fn_800BA544(J3DSys* self); /* J3DSys */
void fn_800BA658(void* self, s32 slot, u16 index);
void fn_800BA67C(void* self, s32 slot, u16 index);
void fn_800BAE5C(J3DSys* self); /* reinitGX */
void fn_800BB5EC(void);

/* J2DPictureEx and J2DTextBoxEx */
void fn_800B55F8(J2DPictureEx* self, J2DAnmColor* anm);
void fn_800B56A8(J2DPictureEx* self, J2DAnmVisibilityFull* anm);
void fn_800B76CC(J2DTextBoxEx* self, u8 alpha);
void fn_800B76EC(J2DTextBoxEx* self, GXCullMode cullMode);
void fn_800B7720(J2DTextBoxEx* self);
void fn_800B77C4(J2DTextBoxEx* self, J2DAnmColor* anm);
void fn_800B77F0(J2DTextBoxEx* self, J2DAnmTextureSRTKey* anm);
void fn_800B781C(J2DTextBoxEx* self, J2DAnmTexPattern* anm);
void fn_800B7874(J2DTextBoxEx* self, J2DAnmVisibilityFull* anm);
s32 fn_800B78FC(void* arg0);
void fn_800B7960(void);

void* fn_800A68D4(J2DDataManage* self, const char* name);             /* J2DDataManage::get */
const void* fn_800A6A00(const J2DResReference* self, u16 index);      /* J2DResReference::getResReference */
const char* fn_800A6A34(const J2DResReference* self, u16 index);      /* J2DResReference::getName */

/* J2DAnm classes */
void fn_800B9380(const J2DAnmTexPattern* self, u16 idx, u16* texNo);
const ResTIMG* fn_800B9434(const J2DAnmTexPattern* self, u16 idx);
JUTPalette* fn_800B94F8(const J2DAnmTexPattern* self, u16 idx);
void fn_800B9668(const J2DAnmTevRegKey* self, u16 index, GXColorS10* color);
void fn_800B9934(const J2DAnmTevRegKey* self, u16 index, J2DGXColor* color);
void fn_800B9C00(J2DAnmTevRegKey* self, J2DScreen* screen);
J2DAnmTevRegKey* fn_800B9D0C(J2DAnmTevRegKey* self, s16 flag);
J2DAnmTexPattern* fn_800B9D94(J2DAnmTexPattern* self, s16 flag);
J2DAnmTextureSRTKey* fn_800B9E24(J2DAnmTextureSRTKey* self, s16 flag);
JSUIosBase* fn_800B9EAC(JSUIosBase* self, s16 shouldDelete);
JSUIosBase* fn_800B9F18(JSUIosBase* self, s16 shouldDelete);
J2DAnmColorKey* fn_800B9F84(J2DAnmColorKey* self, s16 flag);
J2DAnmColorKey* fn_800BA008(J2DAnmColorKey* self, s16 flag);
JSUIosBase* fn_800BA08C(JSUIosBase* self, s16 shouldDelete);
}

/* J2DDataManage::get(const char*) */
extern "C" void* fn_800A68D4(J2DDataManage* self, const char* name) {
    for (J2DDataManageNode* node = self->mList; node != NULL; node = node->mNext) {
        if (fn_8006D828(node->mName, name) == 0) {
            return node->mData;
        }
    }
    return NULL;
}

extern "C" void* fn_800A6938(J2DDataManage* self, JSUInputStream* stream) {
    u8 length;
    char name[257];

    stream->skip(1);
    fn_80086AF8(stream, &length, 1);
    u8 nameLength = length;
    if (nameLength == 0) {
        return NULL;
    }
    fn_80086AF8(stream, name, nameLength);
    name[nameLength] = '\0';
    return fn_800A68D4(self, name);
}

extern "C" const void* fn_800A6A00(const J2DResReference* self, u16 index) {
    if (self->mCount <= index || index == 0xFFFF) {
        return NULL;
    }
    return (const u8*)self + self->mOffsets[index];
}

extern "C" char lbl_804BA4C0[257]; /* J2DResReference::getName's buffer */
extern "C" const char* fn_800A6A34(const J2DResReference* self, u16 index) {
    const char* resource = (const char*)fn_800A6A00(self, index);
    if (resource == NULL) {
        lbl_804BA4C0[0] = '\0';
        return lbl_804BA4C0;
    }

    switch (resource[0]) {
        case 2:
        case 3: {
            for (int i = 0; i < resource[1]; i++) {
                lbl_804BA4C0[i] = resource[i + 2];
            }
            lbl_804BA4C0[resource[1]] = '\0';
            break;
        }
        case 4: {
            int i;
            int length;
            for (i = resource[1] + 1; i >= 2; i--) {
                if (resource[i] == '\\' || resource[i] == '/') {
                    break;
                }
            }
            i++;
            for (length = 0; i < resource[1] + 2; length++, i++) {
                lbl_804BA4C0[length] = resource[i];
            }
            lbl_804BA4C0[length] = '\0';
            break;
        }
        default:
            lbl_804BA4C0[0] = '\0';
            break;
    }
    return lbl_804BA4C0;
}

#pragma auto_inline off /* J2DMaterial, a separate file, calls it */
/* J2DColorBlock::initialize() */
extern "C" void fn_800A6B98(J2DColorBlock* self) {
    for (int i = 0; i < 2; i++) {
        self->mMatColor[i] = JUTColor(lbl_8053BAF4);
    }
    self->mColorChanNum = 2;
    for (int i = 0; i < 4; i++) {
        self->mColorChan[i].setColorChanInfo(lbl_8053BB20);
    }
    self->mCullMode = GX_CULL_NONE;
}
#pragma auto_inline reset

extern "C" {
void fn_8005B6BC(s32 dst, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx); /* GXSetTexCoordGen2 */
void fn_8005B93C(u8 numTexGens);                                                  /* GXSetNumTexGens */
void fn_8005C46C(GXCullMode mode);                                                /* GXSetCullMode */
void fn_8005D2D8(s32 chan, J2DGXColor color);                                     /* GXSetChanMatColor */
void fn_8005D3C8(u8 numChans);                                                    /* GXSetNumChans */
/* GXSetChanCtrl */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn);
void fn_800B5CCC(J2DTexMtx* self, u32 index); /* J2DTexMtx::load(u32) */
}

#pragma auto_inline off /* J2DMaterial, a separate file, calls it */
/* J2DColorBlock::setGX() */
extern "C" void fn_800A6C44(J2DColorBlock* self) {
    for (int i = 0; i < 2; i++) {
        fn_8005D2D8(i + 4, self->mMatColor[i]); /* GX_COLOR0A0 */
    }
    fn_8005D3C8(self->mColorChanNum);

    s32 channels[4] = {0, 2, 1, 3}; /* GX_COLOR0, GX_ALPHA0, GX_COLOR1, GX_ALPHA1 */
    for (int i = 0; i < self->mColorChanNum * 2; i++) {
        fn_8005D404(channels[i], 0, 0, self->mColorChan[i].getMatSrc(), 0, 0, 2); /* GX_DF_NONE, GX_AF_NONE */
    }
    fn_8005C46C((GXCullMode)self->mCullMode);
}
#pragma auto_inline reset

#pragma auto_inline off /* J2DMaterial, a separate file, calls it */
/* J2DTexGenBlock::initialize() */
extern "C" void fn_800A6D38(J2DTexGenBlock* self) {
    self->mTexGenNum = 0;
    for (int i = 0; i < 8; i++) {
        J2DTexCoord_setTexCoordInfo(&self->mTexCoord[i], &lbl_804631F0[0]);
    }
    for (int i = 0; i < 8; i++) {
        self->mTexMtx[i] = 0;
    }
}
#pragma auto_inline reset

#pragma auto_inline off /* J2DMaterial, a separate file, calls it */
/* J2DTexGenBlock::setGX() */
extern "C" void fn_800A6E28(J2DTexGenBlock* self) {
    fn_8005B93C(self->mTexGenNum);
    for (u32 i = 0; i < self->mTexGenNum; i++) {
        J2DTexCoord* texCoord = &self->mTexCoord[i];
        fn_8005B6BC(i, texCoord->unk_0x0[0], texCoord->unk_0x0[1], texCoord->unk_0x0[2], 0, 0x7D); /* GX_PTIDENTITY */
    }
    for (u8 i = 0; i < 8; i++) {
        if (self->mTexMtx[i] != NULL) {
            fn_800B5CCC(self->mTexMtx[i], i);
        }
    }
}
#pragma auto_inline reset

#pragma auto_inline off /* J2DMaterial, a separate file, calls it */
/* J2DTexGenBlock::~J2DTexGenBlock() */
extern "C" J2DTexGenBlock* fn_800A6EDC(J2DTexGenBlock* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049A048;
        for (s32 i = 0; i < 8; i++) {
            if (self->mTexMtx[i] != NULL) {
                dtor_80084580(self->mTexMtx[i]);
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma auto_inline reset
#pragma auto_inline off /* J2DPictureEx, a separate file, calls it */
/* J2DTexGenBlock::setTexMtx(u32, const J2DTexMtx&) */
extern "C" void fn_800A6F6C(J2DTexGenBlock* self, u32 index, const J2DTexMtx& texMtx) {
    if (self->mTexMtx[index] == 0) {
        self->mTexMtx[index] = new J2DTexMtx(texMtx.getTexMtxInfo());
        if (self->mTexMtx[index] == 0) {
            return;
        }
    } else {
        self->mTexMtx[index]->setTexMtxInfo(texMtx.getTexMtxInfo());
    }
    fn_800B5CFC(self->mTexMtx[index]);
}
#pragma auto_inline reset

/* J2DTexGenBlock::getTexMtx(u32, J2DTexMtx&) */
extern "C" void fn_800A70C4(J2DTexGenBlock* self, u32 index, J2DTexMtx* texMtx) {
    if (self->mTexMtx[index] != NULL) {
        texMtx->setTexMtxInfo(*self->mTexMtx[index]);
    }
}
#pragma cplusplus reset

s32 fn_800A717C(void) {
    return 0;
}

s32 fn_800A7184(void) {
    return 0;
}

#pragma cplusplus on
extern "C" J2DTevBlock1* fn_800A718C(J2DTevBlock1* self) {
    self->vtable = lbl_80499F8C;
    self->vtable = lbl_80499ED0;
    fn_80066FFC(self->mTevOrder, (void*)fn_800A733C, 0, sizeof(J2DTevOrder), 1);
    fn_80066FFC(self->mTevColor, (void*)fn_800A7338, 0, sizeof(J2DGXColorS10), 4);
    fn_80066FFC(self->mTevStage, (void*)fn_800A6650, 0, sizeof(J2DTevStage), 1);
    fn_80066FFC(self->mTevKColor, (void*)fn_8009711C, 0, sizeof(J2DGXColor), 4);
    fn_80066FFC(self->mTevSwapModeTable, (void*)fn_800A732C, 0, sizeof(J2DTevSwapModeTable), 4);
    fn_80066FFC(self->mIndTevStage, (void*)fn_800A7298, 0, sizeof(J2DIndTevStage), 1);
    self->mTexture[0] = 0;
    self->mUndeleteFlag = 0;
    ((J2DTevBlock*)self)->initialize();
    return self;
}
#pragma cplusplus reset

J2DIndTevStage* fn_800A7298(J2DIndTevStage* self) {
    J2DIndTevStageInfo info = lbl_80463264;
    self->mFlags = (info.mAlphaSel << 22) | (info.mLod << 21) | (info.mPrev << 20) | (info.mMtxSel << 16) |
                   (info.mWrapT << 11) | (info.mWrapS << 8) | (info.mBiasSel << 4) | (info.mIndFormat << 2) |
                   (info.mIndStage << 0);
    return self;
}

J2DTevSwapModeTable* fn_800A732C(J2DTevSwapModeTable* self) {
    self->mIndex = lbl_8053BB24.mIndex;
    return self;
}

void fn_800A7338(void) {

}

#pragma cplusplus on
extern "C" J2DTevOrder* fn_800A733C(J2DTevOrder* self) {
    J2DTevOrder_setTevOrderInfo(self, &lbl_8053BAF8);
    return self;
}

/* J2DTevBlock::~J2DTevBlock() */
extern "C" J2DTevBlock* fn_800A735C(J2DTevBlock* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499F8C;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" J2DTevBlock1* fn_800A73A4(J2DTevBlock1* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_80499ED0;
        if (self->mUndeleteFlag & 1) {
            dtor_80092364(self->mTexture[0], 1);
        }
        dtor_80084580(self->mPalette[0]);
        if (self->mUndeleteFlag & 0x80) {
            delete self->mFont;
        }
        if (self != NULL) {
            self->vtable = lbl_80499F8C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" void fn_800A745C(J2DTevBlock1* self) {
    self->mTexNo[0] = 0xFFFF;
    self->mFontNo = 0xFFFF;
    J2DTevOrder_setTevOrderInfo(&self->mTevOrder[0], &lbl_8053BAF8);
    for (s32 i = 0; i < 4; i++) {
        self->mTevColor[i].r = lbl_8053BB00.r;
        self->mTevColor[i].g = lbl_8053BB00.g;
        self->mTevColor[i].b = lbl_8053BB00.b;
        self->mTevColor[i].a = lbl_8053BB00.a;
    }
    self->mTevStage[0].setStageNo(0);
    for (s32 i = 0; i < 4; i++) {
        *(JUTColor*)&self->mTevKColor[i] = JUTColor(lbl_8053BB0C);
    }
    self->mTevKColorSel[0] = 0xFF;
    self->mTevKAlphaSel[0] = 0xFF;
    for (s32 i = 0; i < 4; i++) {
        J2DTevSwapModeTable_setTevSwapModeTableInfo(&self->mTevSwapModeTable[i], &lbl_8053BB14);
    }
    self->mIndTevStage[0].setIndTevStageInfo(lbl_80463264);
    self->mPalette[0] = 0;
    self->mFont = 0;
}

/* J2DTevBlock1::prepareTexture(u8) */
extern "C" bool fn_800A76D4(J2DTevBlock1* self, u8 count) {
    if (count == 0) {
        return true;
    }
    if (self->mTexture[0] == NULL) {
        self->mTexture[0] = new JUTTexture();
        if (self->mTexture[0] == NULL) {
            return false;
        }
        self->mUndeleteFlag = (self->mUndeleteFlag & 0x80) | 1;
    }
    return count <= 1;
}

#pragma cplusplus on
extern "C" bool fn_800A7790(J2DTevBlock1* self, u32 index, const ResTIMG* img, JUTPalette* palette) {
    if (index != 0 || img == NULL) {
        return false;
    }
    if (self->mTexture[0] != NULL && self->mTexture[0]->mTexInfo != NULL) {
        return false;
    }
    if (self->mTexture[0] == NULL) {
        self->mTexture[0] = new JUTTexture(img, 0);
        if (self->mTexture[0] == NULL) {
            return false;
        }
        if (palette != NULL) {
            fn_80092584(self->mTexture[0], img, palette);
        }
    } else if (palette == NULL) {
        fn_800923D8(self->mTexture[0], img, 0);
    } else {
        fn_80092584(self->mTexture[0], img, palette);
    }
    self->mUndeleteFlag = (self->mUndeleteFlag & 0x80) | 1;
    self->mPalette[0] = 0;
    self->mTexNo[0] = 0xFFFF;
    return true;
}
#pragma cplusplus reset

/* J2DTevBlock1::insertTexture(u32, JUTTexture*) */
extern "C" bool fn_800A78C4(J2DTevBlock1* self, u32 index, JUTTexture* texture) {
    if (self->mTexture[0] != NULL && self->mTexture[0]->mTexInfo != NULL) {
        return false;
    }
    if (index != 0 || texture == NULL) {
        return false;
    }
    if (self->mUndeleteFlag & 1) {
        dtor_80092364(self->mTexture[0], 1);
    }
    self->mTexture[0] = texture;
    self->mUndeleteFlag &= 0x80;
    self->mPalette[0] = 0;
    self->mTexNo[0] = 0xFFFF;
    return true;
}

extern "C" bool fn_800A796C(J2DTevBlock1* self, u32 index, const ResTIMG* img) {
    if (index != 0) {
        return false;
    }
    if (self->mTexture[0] == NULL) {
        if (img != NULL) {
            self->mTexture[0] = new JUTTexture(img, 0);
            if (self->mTexture[0] == NULL) {
                return false;
            }
            self->mUndeleteFlag = (self->mUndeleteFlag & 0x80) | 1;
        } else {
            self->mUndeleteFlag &= 0x80;
        }
    } else if (self->mUndeleteFlag & 1) {
        if (img != NULL) {
            fn_800923D8(self->mTexture[0], img, 0);
        } else {
            dtor_80092364(self->mTexture[0], 1);
            self->mTexture[0] = 0;
            self->mUndeleteFlag &= 0x80;
        }
    } else {
        self->mTexture[0] = 0;
        if (img != NULL) {
            self->mTexture[0] = new JUTTexture(img, 0);
            if (self->mTexture[0] == NULL) {
                return false;
            }
            self->mUndeleteFlag = (self->mUndeleteFlag & 0x80) | 1;
        }
    }
    dtor_80084580(self->mPalette[0]);
    self->mPalette[0] = 0;
    self->mTexNo[0] = 0xFFFF;
    return true;
}

extern "C" bool fn_800A7B04(J2DTevBlock1* self, u32 index, JUTTexture* texture) {
    if (index != 0) {
        return false;
    }
    if (self->mUndeleteFlag & 1) {
        dtor_80092364(self->mTexture[0], 1);
    }
    self->mTexture[0] = texture;
    self->mUndeleteFlag &= 0x80;
    dtor_80084580(self->mPalette[0]);
    self->mPalette[0] = 0;
    self->mTexNo[0] = 0xFFFF;
    return true;
}

extern "C" bool fn_800A7B90(J2DTevBlock1* self, u32 index) {
    if (index >= 1) {
        return false;
    }
    if (self->mUndeleteFlag & 1) {
        dtor_80092364(self->mTexture[0], 1);
    }
    self->mTexture[0] = 0;
    self->mUndeleteFlag &= 0x80;
    dtor_80084580(self->mPalette[0]);
    self->mTexNo[0] = 0xFFFF;
    return true;
}

extern "C" bool fn_800A7C0C(J2DTevBlock1* self, ResFONT* resFont) {
    if (resFont == NULL) {
        return false;
    }
    JUTFont* font = (JUTFont*)fn_80084370(0x70);
    if (font != NULL) {
        font = fn_80090DF0(font, resFont, NULL);
    }
    if (font == NULL) {
        return false;
    }
    if (self->mUndeleteFlag & 0x80) {
        delete self->mFont;
    }
    self->mFont = font;
    self->mUndeleteFlag = (self->mUndeleteFlag & 0x7F) | 0x80;
    return true;
}

extern "C" bool fn_800A7CC8(J2DTevBlock1* self, JUTFont* font) {
    if (font == NULL) {
        return false;
    }
    if (self->mUndeleteFlag & 0x80) {
        delete self->mFont;
    }
    self->mFont = font;
    self->mUndeleteFlag &= 0x7F;
    return true;
}

extern "C" bool fn_800A7D48(J2DTevBlock1* self, u32 index, const ResTLUT* tlut) {
    if (index != 0) {
        return false;
    }
    if (tlut != NULL) {
        if (self->mPalette[0] == NULL) {
            self->mPalette[0] = new JUTPalette(0, tlut);
            if (self->mPalette[0] == NULL) {
                return false;
            }
        } else {
            fn_8008EB34(self->mPalette[0], 0, tlut);
        }
        if (self->mTexture[0] != NULL) {
            fn_800926F0(self->mTexture[0], self->mPalette[0]);
        }
    } else {
        dtor_80084580(self->mPalette[0]);
        self->mPalette[0] = 0;
    }
    return true;
}

extern "C" void fn_800A7E10(J2DTevBlock1* self) {
    self->mUndeleteFlag &= 0x80;
}

extern "C" void fn_8005EA6C(s32 stage, s32 a, s32 b, s32 c, s32 d);                               /* GXSetTevColorIn */
extern "C" void fn_8005EAB0(s32 stage, s32 a, s32 b, s32 c, s32 d);                               /* GXSetTevAlphaIn */
extern "C" void fn_8005EAF4(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);        /* GXSetTevColorOp */
extern "C" void fn_8005EB5C(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);        /* GXSetTevAlphaOp */
extern "C" void fn_8005EC40(s32 id, GXColorS10 color);                                            /* GXSetTevColorS10 */
extern "C" void fn_8005ECBC(s32 id, J2DGXColor color);                                            /* GXSetTevKColor */
extern "C" void fn_8005ED30(s32 stage, s32 sel);                                                  /* GXSetTevKColorSel */
extern "C" void fn_8005ED8C(s32 stage, s32 sel);                                                  /* GXSetTevKAlphaSel */
extern "C" void fn_8005EDE8(s32 stage, s32 rasSel, s32 texSel);                                   /* GXSetTevSwapMode */
extern "C" void fn_8005EE30(s32 table, s32 red, s32 green, s32 blue, s32 alpha);                  /* GXSetTevSwapModeTable */
extern "C" void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color);                            /* GXSetTevOrder */
extern "C" void fn_8005F11C(u8 numStages);                                                        /* GXSetNumTevStages */
extern "C" void fn_800B6074(J2DIndTevStage* self, u8 tevStage);                                   /* J2DIndTevStage::load */
extern "C" void fn_800A7E20(J2DTevBlock1* self) {
    ((J2DTevBlock*)self)->loadTexture(0, 0);
    fn_8005EF80(0, self->mTevOrder[0].mTexCoordID, self->mTevOrder[0].mTexMapID, self->mTevOrder[0].mColorChannelID);
    for (int i = 0; i < 4; i++) {
        fn_8005EC40(i != 3 ? (GXTevRegID)(i + 1) : GX_TEVPREV, *(GXColorS10*)&self->mTevColor[i]);
    }
    fn_8005F11C(1);
    fn_8005EA6C(0, self->mTevStage[0].getColorA(), self->mTevStage[0].getColorB(), self->mTevStage[0].getColorC(),
                self->mTevStage[0].getColorD());
    fn_8005EAB0(0, self->mTevStage[0].getAlphaA(), self->mTevStage[0].getAlphaB(), self->mTevStage[0].getAlphaC(),
                self->mTevStage[0].getAlphaD());
    fn_8005EAF4(0, self->mTevStage[0].getCOp(), self->mTevStage[0].getCBias(), self->mTevStage[0].getCScale(),
                self->mTevStage[0].getCClamp(), self->mTevStage[0].getCReg());
    fn_8005EB5C(0, self->mTevStage[0].getAOp(), self->mTevStage[0].getABias(), self->mTevStage[0].getAScale(),
                self->mTevStage[0].getAClamp(), self->mTevStage[0].getAReg());
    fn_8005ED30(0, self->mTevKColorSel[0] != 0xFF ? (GXTevKColorSel)self->mTevKColorSel[0] : GX_TEV_KCSEL_1);
    fn_8005ED8C(0, self->mTevKAlphaSel[0] != 0xFF ? (GXTevKAlphaSel)self->mTevKAlphaSel[0] : GX_TEV_KASEL_1);
    for (int i = 0; i < 4; i++) {
        fn_8005ECBC(i, self->mTevKColor[i]);
    }
    fn_8005EDE8(0, self->mTevStage[0].getRasSel(), self->mTevStage[0].getTexSel());
    for (int i = 0; i < 4; i++) {
        fn_8005EE30(i, self->mTevSwapModeTable[i].getR(), self->mTevSwapModeTable[i].getG(),
                    self->mTevSwapModeTable[i].getB(), self->mTevSwapModeTable[i].getA());
    }
    fn_800B6074(&self->mIndTevStage[0], 0);
}

extern "C" void fn_800A806C(J2DTevBlock1* self, s32 texMapID, u32 index) {
    if (index == 0 && self->mTexture[index] != NULL && self->mTexture[index]->mTexInfo != NULL) {
        fn_80092984(self->mTexture[index], texMapID);
    }
}

extern "C" J2DTevBlock2* fn_800A80B4(J2DTevBlock2* self) {
    *(void**)self = lbl_80499F8C;
    *(void**)self = lbl_80499E14;
    fn_80066FFC(self->mTevOrder, (void*)fn_800A733C, 0, sizeof(J2DTevOrder), 2);
    fn_80066FFC(self->mTevColor, (void*)fn_800A7338, 0, sizeof(J2DGXColorS10), 4);
    fn_80066FFC(self->mTevStage, (void*)fn_800A6650, 0, sizeof(J2DTevStage), 2);
    fn_80066FFC(self->mTevKColor, (void*)fn_8009711C, 0, sizeof(J2DGXColor), 4);
    fn_80066FFC(self->mTevSwapModeTable, (void*)fn_800A732C, 0, sizeof(J2DTevSwapModeTable), 4);
    fn_80066FFC(self->mIndTevStage, (void*)fn_800A7298, 0, sizeof(J2DIndTevStage), 2);
    for (int i = 0; i < 2; i++) {
        self->mTexture[i] = 0;
    }
    self->mUndeleteFlag = 0;
    self->initialize();
    return self;
}

extern "C" J2DTevBlock2* fn_800A81C4(J2DTevBlock2* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499E14;
        if (self->mUndeleteFlag & 1) {
            dtor_80092364(self->mTexture[0], 1);
        }
        if (self->mUndeleteFlag & 2) {
            dtor_80092364(self->mTexture[1], 1);
        }
        dtor_80084580(self->mPalette[0]);
        dtor_80084580(self->mPalette[1]);
        if (self->mUndeleteFlag & 0x80) {
            delete self->mFont;
        }
        if (self != NULL) {
            *(void**)self = lbl_80499F8C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" void fn_800A829C(J2DTevBlock2* self) {
    for (int i = 0; i < 2; i++) {
        self->mTexNo[i] = 0xFFFF;
    }
    self->mFontNo = 0xFFFF;
    for (int i = 0; i < 2; i++) {
        J2DTevOrder_setTevOrderInfo(&self->mTevOrder[i], &lbl_8053BAF8);
    }
    for (int i = 0; i < 4; i++) {
        self->mTevColor[i].r = lbl_8053BB00.r;
        self->mTevColor[i].g = lbl_8053BB00.g;
        self->mTevColor[i].b = lbl_8053BB00.b;
        self->mTevColor[i].a = lbl_8053BB00.a;
    }
    self->mTevStageNum = 1;
    for (int i = 0; i < 2; i++) {
        self->mTevStage[i].setStageNo(i);
    }
    for (int i = 0; i < 4; i++) {
        *(JUTColor*)&self->mTevKColor[i] = JUTColor(lbl_8053BB0C);
    }
    for (int i = 0; i < 2; i++) {
        self->mTevKColorSel[i] = 0xFF;
    }
    for (int i = 0; i < 2; i++) {
        self->mTevKAlphaSel[i] = 0xFF;
    }
    J2DTevSwapModeTable_setTevSwapModeTableInfo(&self->mTevSwapModeTable[0], &lbl_8053BB14);
    J2DTevSwapModeTable_setTevSwapModeTableInfo(&self->mTevSwapModeTable[1], &lbl_8053BB14);
    J2DTevSwapModeTable_setTevSwapModeTableInfo(&self->mTevSwapModeTable[2], &lbl_8053BB14);
    J2DTevSwapModeTable_setTevSwapModeTableInfo(&self->mTevSwapModeTable[3], &lbl_8053BB14);
    self->mIndTevStage[0].setIndTevStageInfo(lbl_80463264);
    self->mIndTevStage[1].setIndTevStageInfo(lbl_80463264);
    for (int i = 0; i < 2; i++) {
        self->mPalette[i] = 0;
    }
    self->mFont = 0;
}

extern "C" bool fn_800A85EC(J2DTevBlock2* self, u8 num) {
    for (u8 i = 0; i < num; i++) {
        if (i >= 2) {
            return false;
        }
        if (self->mTexture[i] == NULL) {
            self->mTexture[i] = new JUTTexture();
            if (self->mTexture[i] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << i;
        }
    }
    return true;
}

#pragma push
#pragma use_lmw_stmw on
extern "C" bool fn_800A86CC(J2DTevBlock2* self, u32 index, const ResTIMG* img, JUTPalette* palette) {
    if (index >= 2 || img == NULL) {
        return false;
    }

    u8 textureNum;
    for (textureNum = 0; textureNum < 2; textureNum++) {
        if (self->mTexture[textureNum] == NULL || self->mTexture[textureNum]->mTexInfo == NULL) {
            break;
        }
    }
    if (textureNum < index) {
        return false;
    }
    if (textureNum == 2) {
        return false;
    }

    JUTTexture* texture;
    u8 tlutName = 0;
    if (img->indexTexture != 0 && palette == NULL) {
        JUTTexture* other = self->mTexture[0];
        if (other != NULL && other->mTexInfo != NULL && other->mTexInfo->indexTexture != 0) {
            s32 otherTlut = other->mTlutName;
            if (otherTlut == 0 || otherTlut == 0x10) {
                tlutName = 1;
            }
        }
    }

    texture = self->mTexture[textureNum];
    if (texture == NULL) {
        JUTTexture* newTexture = new JUTTexture(img, tlutName);
        if (newTexture == NULL) {
            return false;
        }
        if (palette != NULL) {
            fn_80092584(newTexture, img, palette);
        }
        if (index == 0) {
            self->mTexture[1] = self->mTexture[0];
            self->mPalette[1] = self->mPalette[0];
            self->mTexNo[1] = self->mTexNo[0];
        }
        self->mTexture[index] = newTexture;
        self->shiftDeleteFlag(index, true);
        self->mUndeleteFlag |= 1 << index;
    } else {
        if (palette == NULL) {
            fn_800923D8(texture, img, tlutName);
        } else {
            fn_80092584(texture, img, palette);
        }
        u8 undeleteFlag[2];
        undeleteFlag[0] = self->mUndeleteFlag & 1;
        undeleteFlag[1] = (self->mUndeleteFlag >> 1) & 1;
        if (index == 0 && textureNum == 1) {
            self->mTexture[1] = self->mTexture[0];
            self->mPalette[1] = self->mPalette[0];
            self->mTexNo[1] = self->mTexNo[0];
            undeleteFlag[1] = undeleteFlag[0];
        }
        self->mTexture[index] = texture;
        self->mUndeleteFlag &= 0x80;
        for (u8 i = 0; i < 2; i++) {
            if (undeleteFlag[i] != 0) {
                self->mUndeleteFlag |= 1 << i;
            }
        }
        self->mUndeleteFlag |= 1 << index;
    }
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}
#pragma pop

extern "C" bool fn_800A8998(J2DTevBlock2* self, u32 index, JUTTexture* texture) {
    if (index >= 2 || texture == NULL) {
        return false;
    }

    u8 textureNum;
    for (textureNum = 0; textureNum < 2; textureNum++) {
        if (self->mTexture[textureNum] == NULL || self->mTexture[textureNum]->mTexInfo == NULL) {
            break;
        }
    }
    if (textureNum < index) {
        return false;
    }
    if (textureNum == 2) {
        return false;
    }

    if (self->mTexture[1] != NULL && self->mTexture[1]->mTexInfo == NULL) {
        if (self->mUndeleteFlag & 2) {
            dtor_80092364(self->mTexture[1], 1);
        }
        self->mUndeleteFlag &= ~2;
    }
    if (index == 0) {
        self->mTexture[1] = self->mTexture[0];
        self->mPalette[1] = self->mPalette[0];
        self->mTexNo[1] = self->mTexNo[0];
    }
    self->mTexture[index] = texture;
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    self->shiftDeleteFlag(index, true);
    self->mUndeleteFlag &= ~(1 << index);
    return true;
}

#pragma push
#pragma use_lmw_stmw on
extern "C" bool fn_800A8B00(J2DTevBlock2* self, u32 index, const ResTIMG* img) {
    if (index >= 2) {
        return false;
    }

    u8 tlutName = 0;
    if (img != NULL && img->indexTexture != 0) {
        JUTTexture* other = self->mTexture[index == 0];
        if (other != NULL && other->mTexInfo != NULL && other->mTexInfo->indexTexture != 0) {
            s32 base = 0;
            s32 otherTlut = other->mTlutName;
            if (otherTlut >= 0x10) {
                base = 0x10;
            }
            u8 tlut = otherTlut - base;
            if (tlut == 0) {
                tlutName = 1;
            }
        }
    }

    if (self->mTexture[index] == NULL) {
        if (img != NULL) {
            self->mTexture[index] = new JUTTexture(img, tlutName);
            if (self->mTexture[index] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << index;
        } else {
            self->mUndeleteFlag &= ~(1 << index);
        }
    } else if (self->mUndeleteFlag & (1 << index)) {
        if (img != NULL) {
            fn_800923D8(self->mTexture[index], img, tlutName);
        } else {
            dtor_80092364(self->mTexture[index], 1);
            self->mTexture[index] = 0;
            self->mUndeleteFlag &= ~(1 << index);
        }
    } else {
        self->mTexture[index] = 0;
        if (img != NULL) {
            self->mTexture[index] = new JUTTexture(img, 0);
            if (self->mTexture[index] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << index;
        }
    }
    dtor_80084580(self->mPalette[index]);
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
extern "C" bool fn_800A8D1C(J2DTevBlock2* self, u32 index, JUTTexture* texture) {
    if (index >= 2) {
        return false;
    }
    if (self->mUndeleteFlag & (1 << index)) {
        dtor_80092364(self->mTexture[index], 1);
    }
    self->mTexture[index] = texture;
    self->mUndeleteFlag &= ~(1 << index);
    dtor_80084580(self->mPalette[index]);
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}

#pragma push
#pragma use_lmw_stmw on
extern "C" bool fn_800A8DC4(J2DTevBlock2* self, u32 index) {
    if (index >= 2) {
        return false;
    }
    if (self->mUndeleteFlag & (1 << index)) {
        dtor_80092364(self->mTexture[index], 1);
    }
    dtor_80084580(self->mPalette[index]);
    if (index == 0) {
        self->mTexture[0] = self->mTexture[1];
        self->mPalette[0] = self->mPalette[1];
        self->mTexNo[0] = self->mTexNo[1];
    }
    self->mTexture[1] = 0;
    self->mPalette[1] = 0;
    self->mTexNo[1] = 0xFFFF;
    self->shiftDeleteFlag(index, false);
    return true;
}

#pragma push
#pragma use_lmw_stmw on
extern "C" bool fn_800A8E98(J2DTevBlock2* self, ResFONT* resFont) {
    if (resFont == NULL) {
        return false;
    }
    JUTFont* font = (JUTFont*)fn_80084370(0x70);
    if (font != NULL) {
        font = fn_80090DF0(font, resFont, NULL);
    }
    if (font == NULL) {
        return false;
    }
    if (self->mUndeleteFlag & 0x80) {
        delete self->mFont;
    }
    self->mFont = font;
    self->mUndeleteFlag = (self->mUndeleteFlag & 0x7F) | 0x80;
    return true;
}

#pragma push
#pragma use_lmw_stmw on
extern "C" bool fn_800A8F54(J2DTevBlock2* self, JUTFont* font) {
    if (font == NULL) {
        return false;
    }
    if (self->mUndeleteFlag & 0x80) {
        delete self->mFont;
    }
    self->mFont = font;
    self->mUndeleteFlag &= 0x7F;
    return true;
}

#pragma pop

#pragma push
#pragma use_lmw_stmw on
extern "C" bool fn_800A8FD4(J2DTevBlock2* self, u32 index, const ResTLUT* tlut) {
    if (index >= 2) {
        return false;
    }
    if (tlut != NULL) {
        if (self->mPalette[index] == NULL) {
            self->mPalette[index] = new JUTPalette(index, tlut);
            if (self->mPalette[index] == NULL) {
                return false;
            }
        } else {
            fn_8008EB34(self->mPalette[index], 0, tlut);
        }
        if (self->mTexture[index] != NULL) {
            fn_800926F0(self->mTexture[index], self->mPalette[index]);
        }
    } else {
        dtor_80084580(self->mPalette[index]);
        self->mPalette[index] = 0;
    }
    return true;
}
#pragma pop

extern "C" void fn_800A90A4(J2DTevBlock2* self, u8 index, bool insert) {
    u8 fontFlag = self->mUndeleteFlag & 0x80;

    self->mUndeleteFlag &= 0x7F;
    if (insert) {
        self->mUndeleteFlag = (self->mUndeleteFlag & ((1 << index) - 1)) |
                              ((self->mUndeleteFlag & ~((1 << index) - 1)) << 1);
    } else {
        self->mUndeleteFlag = (self->mUndeleteFlag & ((1 << index) - 1)) |
                              ((self->mUndeleteFlag & ~((1 << (index + 1)) - 1)) >> 1);
    }
    self->mUndeleteFlag |= fontFlag;
}

extern "C" void fn_800A912C(J2DTevBlock2* self) {
    for (int i = 0; i < 2; i++) {
        self->loadTexture(i, i);
    }
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EF80(i, self->mTevOrder[i].mTexCoordID, self->mTevOrder[i].mTexMapID,
                    self->mTevOrder[i].mColorChannelID);
    }
    for (int i = 0; i < 4; i++) {
        fn_8005EC40(i != 3 ? (GXTevRegID)(i + 1) : GX_TEVPREV, *(GXColorS10*)&self->mTevColor[i]);
    }
    fn_8005F11C(self->mTevStageNum);
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EA6C(i, self->mTevStage[i].getColorA(), self->mTevStage[i].getColorB(), self->mTevStage[i].getColorC(),
                    self->mTevStage[i].getColorD());
        fn_8005EAB0(i, self->mTevStage[i].getAlphaA(), self->mTevStage[i].getAlphaB(), self->mTevStage[i].getAlphaC(),
                    self->mTevStage[i].getAlphaD());
        fn_8005EAF4(i, (GXTevOp)self->mTevStage[i].getCOp(), (GXTevBias)self->mTevStage[i].getCBias(),
                    (GXTevScale)self->mTevStage[i].getCScale(), self->mTevStage[i].getCClamp(),
                    (GXTevRegID)self->mTevStage[i].getCReg());
        fn_8005EB5C(i, (GXTevOp)self->mTevStage[i].getAOp(), (GXTevBias)self->mTevStage[i].getABias(),
                    (GXTevScale)self->mTevStage[i].getAScale(), self->mTevStage[i].getAClamp(),
                    (GXTevRegID)self->mTevStage[i].getAReg());
        fn_8005ED30(i, self->mTevKColorSel[i] != 0xFF ? (GXTevKColorSel)self->mTevKColorSel[i] : GX_TEV_KCSEL_1);
        fn_8005ED8C(i, self->mTevKAlphaSel[i] != 0xFF ? (GXTevKAlphaSel)self->mTevKAlphaSel[i] : GX_TEV_KASEL_1);
    }
    for (int i = 0; i < 4; i++) {
        fn_8005ECBC(i, self->mTevKColor[i]);
    }
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EDE8(i, self->mTevStage[i].getRasSel(), self->mTevStage[i].getTexSel());
    }
    for (int i = 0; i < 4; i++) {
        fn_8005EE30(i, self->mTevSwapModeTable[i].getR(), self->mTevSwapModeTable[i].getG(),
                    self->mTevSwapModeTable[i].getB(), self->mTevSwapModeTable[i].getA());
    }
    for (u8 i = 0; i < self->mTevStageNum; i++) {
        fn_800B6074(&self->mIndTevStage[i], i);
    }
}

extern "C" void fn_800A9414(J2DTevBlock2* self, s32 texMapID, u32 index) {
    if (index < 2 && self->mTexture[index] != NULL && self->mTexture[index]->mTexInfo != NULL) {
        fn_80092984(self->mTexture[index], texMapID);
    }
}

#pragma cplusplus on
extern "C" J2DTevBlock4* fn_800A945C(J2DTevBlock4* self) {
    *(void**)self = lbl_80499F8C;
    *(void**)self = lbl_80499D58;
    fn_80066FFC(self->mTevOrder, (void*)fn_800A733C, 0, sizeof(J2DTevOrder), 4);
    fn_80066FFC(self->mTevColor, (void*)fn_800A7338, 0, sizeof(J2DGXColorS10), 4);
    fn_80066FFC(self->mTevStage, (void*)fn_800A6650, 0, sizeof(J2DTevStage), 4);
    fn_80066FFC(self->mTevKColor, (void*)fn_8009711C, 0, sizeof(J2DGXColor), 4);
    fn_80066FFC(self->mTevSwapModeTable, (void*)fn_800A732C, 0, sizeof(J2DTevSwapModeTable), 4);
    fn_80066FFC(self->mIndTevStage, (void*)fn_800A7298, 0, sizeof(J2DIndTevStage), 4);
    for (int i = 0; i < 4; i++) {
        self->mTexture[i] = 0;
    }
    self->mUndeleteFlag = 0;
    self->initialize();
    return self;
}
#pragma cplusplus reset

#pragma use_lmw_stmw on
extern "C" J2DTevBlock4* fn_800A9574(J2DTevBlock4* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499D58;
        for (int i = 0; i < 4; i++) {
            if (self->mUndeleteFlag & (1 << i)) {
                dtor_80092364(self->mTexture[i], 1);
            }
            dtor_80084580(self->mPalette[i]);
        }
        if (self->mUndeleteFlag & 0x80) {
            delete self->mFont;
        }
        if (self != NULL) {
            *(void**)self = lbl_80499F8C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" bool fn_800A9A00(J2DTevBlock4* self, u8 num) {
    for (u8 i = 0; i < num; i++) {
        if (i >= 4) {
            return false;
        }
        if (self->mTexture[i] == NULL) {
            self->mTexture[i] = new JUTTexture();
            if (self->mTexture[i] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << i;
        }
    }
    return true;
}

#pragma push
#pragma use_lmw_stmw on
extern "C" bool fn_800A9AE0(J2DTevBlock4* self, u32 index, const ResTIMG* img, JUTPalette* palette) {
    if (index >= 4 || img == NULL) {
        return false;
    }

    JUTTexture* texture;
    u8 textureNum;
    for (textureNum = 0; textureNum < 4; textureNum++) {
        if (self->mTexture[textureNum] == NULL || self->mTexture[textureNum]->mTexInfo == NULL) {
            break;
        }
    }
    if (textureNum < index) {
        return false;
    }
    if (textureNum == 4) {
        return false;
    }

    u8 tlutName = 0;
    if (img->indexTexture != 0 && palette == NULL) {
        JUTTexture* other;
        u8 usedTluts = 0;
        for (int i = 0; i < 3; i++) {
            other = self->mTexture[i];
            if (other != NULL && other->getTexInfo() != NULL && other->getTexInfo()->indexTexture != 0) {
                s32 base = 0;
                s32 otherTlut = other->mTlutName;
                if (otherTlut >= 0x10) {
                    base = 0x10;
                }
                u8 tlut = otherTlut - base;
                if (tlut < 4) {
                    usedTluts |= 1 << tlut;
                }
            }
        }
        for (u8 i = 0; i < 4; i++) {
            if ((usedTluts & (1 << i)) == 0) {
                tlutName = i;
                break;
            }
        }
    }

    texture = self->mTexture[textureNum];
    if (texture == NULL) {
        JUTTexture* newTexture = new JUTTexture(img, tlutName);
        if (newTexture == NULL) {
            return false;
        }
        if (palette != NULL) {
            fn_80092584(newTexture, img, palette);
        }
        for (u8 i = 3; i > index; i--) {
            self->mTexture[i] = self->mTexture[i - 1];
            self->mPalette[i] = self->mPalette[i - 1];
            self->mTexNo[i] = self->mTexNo[i - 1];
        }
        self->mTexture[index] = newTexture;
        self->shiftDeleteFlag(index, true);
        self->mUndeleteFlag |= 1 << index;
    } else {
        if (palette == NULL) {
            fn_800923D8(texture, img, tlutName);
        } else {
            fn_80092584(texture, img, palette);
        }
        u8 undeleteFlag[4];
        undeleteFlag[0] = self->mUndeleteFlag & 1;
        undeleteFlag[1] = (self->mUndeleteFlag >> 1) & 1;
        undeleteFlag[2] = (self->mUndeleteFlag >> 2) & 1;
        undeleteFlag[3] = (self->mUndeleteFlag >> 3) & 1;
        for (u8 i = textureNum; i > index; i--) {
            self->mTexture[i] = self->mTexture[i - 1];
            self->mPalette[i] = self->mPalette[i - 1];
            self->mTexNo[i] = self->mTexNo[i - 1];
            undeleteFlag[i] = undeleteFlag[i - 1];
        }
        self->mTexture[index] = texture;
        self->mUndeleteFlag &= 0x80;
        for (u8 i = 0; i < 4; i++) {
            if (undeleteFlag[i] != 0) {
                self->mUndeleteFlag |= 1 << i;
            }
        }
        self->mUndeleteFlag |= 1 << index;
    }
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}
#pragma pop

extern "C" bool fn_800A9E8C(J2DTevBlock4* self, u32 index, JUTTexture* texture) {
    if (index >= 4 || texture == NULL) {
        return false;
    }

    u8 textureNum;
    for (textureNum = 0; textureNum < 4; textureNum++) {
        if (self->mTexture[textureNum] == NULL || self->mTexture[textureNum]->mTexInfo == NULL) {
            break;
        }
    }
    if (textureNum < index) {
        return false;
    }
    if (textureNum == 4) {
        return false;
    }

    if (self->mTexture[3] != NULL && self->mTexture[3]->mTexInfo == NULL) {
        if (self->mUndeleteFlag & 0x08) {
            dtor_80092364(self->mTexture[3], 1);
        }
        self->mUndeleteFlag &= ~0x08;
    }
    for (u8 i = 3; i > index; i--) {
        self->mTexture[i] = self->mTexture[i - 1];
        self->mPalette[i] = self->mPalette[i - 1];
        self->mTexNo[i] = self->mTexNo[i - 1];
    }
    self->mTexture[index] = texture;
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    self->shiftDeleteFlag(index, true);
    self->mUndeleteFlag &= ~(1 << index);
    return true;
}

extern "C" bool fn_800AA024(J2DTevBlock4* self, u32 index, const ResTIMG* img) {
    if (index >= 4) {
        return false;
    }

    u8 tlutName = 0;
    if (img != NULL && img->indexTexture != 0) {
        u8 usedTluts = 0;
        for (u32 i = 0; i < 4; i++) {
            if (i != index && self->mTexture[i] != NULL) {
                const ResTIMG* otherImg = self->mTexture[i]->getTexInfo();
                if (otherImg != NULL && otherImg->indexTexture != 0) {
                    s32 base = 0;
                    s32 otherTlut = self->mTexture[i]->mTlutName;
                    if (otherTlut >= 0x10) {
                        base = 0x10;
                    }
                    u8 tlut = otherTlut - base;
                    if (tlut < 4) {
                        usedTluts |= 1 << tlut;
                    }
                }
            }
        }
        for (u8 i = 0; i < 4; i++) {
            if ((usedTluts & (1 << i)) == 0) {
                tlutName = i;
                break;
            }
        }
    }

    if (self->mTexture[index] == NULL) {
        if (img != NULL) {
            self->mTexture[index] = new JUTTexture(img, tlutName);
            if (self->mTexture[index] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << index;
        } else {
            self->mUndeleteFlag &= ~(1 << index);
        }
    } else if (self->mUndeleteFlag & (1 << index)) {
        if (img != NULL) {
            fn_800923D8(self->mTexture[index], img, tlutName);
        } else {
            dtor_80092364(self->mTexture[index], 1);
            self->mTexture[index] = 0;
            self->mUndeleteFlag &= ~(1 << index);
        }
    } else {
        self->mTexture[index] = 0;
        if (img != NULL) {
            self->mTexture[index] = new JUTTexture(img, 0);
            if (self->mTexture[index] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << index;
        }
    }
    dtor_80084580(self->mPalette[index]);
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}

extern "C" bool fn_800AA308(J2DTevBlock4* self, u32 index, JUTTexture* texture) {
    if (index >= 4) {
        return false;
    }
    if (self->mUndeleteFlag & (1 << index)) {
        dtor_80092364(self->mTexture[index], 1);
    }
    self->mTexture[index] = texture;
    self->mUndeleteFlag &= ~(1 << index);
    dtor_80084580(self->mPalette[index]);
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}

extern "C" bool fn_800AA3B0(J2DTevBlock4* self, u32 index) {
    if (index >= 4) {
        return false;
    }
    if (self->mUndeleteFlag & (1 << index)) {
        dtor_80092364(self->mTexture[index], 1);
    }
    dtor_80084580(self->mPalette[index]);
    for (u32 i = index; i < 3; i++) {
        self->mTexture[i] = self->mTexture[i + 1];
        self->mPalette[i] = self->mPalette[i + 1];
        self->mTexNo[i] = self->mTexNo[i + 1];
    }
    self->mTexture[3] = 0;
    self->mPalette[3] = 0;
    self->mTexNo[3] = 0xFFFF;
    self->shiftDeleteFlag(index, false);
    return true;
}

extern "C" bool fn_800AA5C0(J2DTevBlock4* self, ResFONT* resFont) {
    if (resFont == NULL) {
        return false;
    }
    JUTFont* font = (JUTFont*)fn_80084370(0x70);
    if (font != NULL) {
        font = fn_80090DF0(font, resFont, NULL);
    }
    if (font == NULL) {
        return false;
    }
    if (self->mUndeleteFlag & 0x80) {
        delete self->mFont;
    }
    self->mFont = font;
    self->mUndeleteFlag = (self->mUndeleteFlag & 0x7F) | 0x80;
    return true;
}

extern "C" bool fn_800AA67C(J2DTevBlock4* self, JUTFont* font) {
    if (font == NULL) {
        return false;
    }
    if (self->mUndeleteFlag & 0x80) {
        delete self->mFont;
    }
    self->mFont = font;
    self->mUndeleteFlag &= 0x7F;
    return true;
}

extern "C" bool fn_800AA6FC(J2DTevBlock4* self, u32 index, const ResTLUT* tlut) {
    if (index >= 4) {
        return false;
    }
    if (tlut != NULL) {
        if (self->mPalette[index] == NULL) {
            self->mPalette[index] = new JUTPalette(index, tlut);
            if (self->mPalette[index] == NULL) {
                return false;
            }
        } else {
            fn_8008EB34(self->mPalette[index], 0, tlut);
        }
        if (self->mTexture[index] != NULL) {
            fn_800926F0(self->mTexture[index], self->mPalette[index]);
        }
    } else {
        dtor_80084580(self->mPalette[index]);
        self->mPalette[index] = 0;
    }
    return true;
}

extern "C" void fn_800AA7CC(J2DTevBlock4* self, u8 index, bool insert) {
    u8 fontFlag = self->mUndeleteFlag & 0x80;
    self->mUndeleteFlag &= 0x7F;
    if (insert) {
        int high = self->mUndeleteFlag & ~((1 << index) - 1);
        int low = self->mUndeleteFlag & ((1 << index) - 1);
        self->mUndeleteFlag = low | (high << 1);
    } else {
        int high = self->mUndeleteFlag & ~((1 << (index + 1)) - 1);
        int low = self->mUndeleteFlag & ((1 << index) - 1);
        self->mUndeleteFlag = low | (high >> 1);
    }
    self->mUndeleteFlag |= fontFlag;
}

#pragma cplusplus on
extern "C" void fn_800AA854(J2DTevBlock4* self) {
    for (int i = 0; i < 4; i++) {
        self->loadTexture(i, i);
    }
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EF80(i, self->mTevOrder[i].mTexCoordID, self->mTevOrder[i].mTexMapID, self->mTevOrder[i].mColorChannelID);
    }
    for (int i = 0; i < 4; i++) {
        fn_8005EC40(i != 3 ? (GXTevRegID)(i + 1) : GX_TEVPREV, *(GXColorS10*)&self->mTevColor[i]);
    }
    fn_8005F11C(self->mTevStageNum);
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EA6C(i, self->mTevStage[i].getColorA(), self->mTevStage[i].getColorB(), self->mTevStage[i].getColorC(),
                    self->mTevStage[i].getColorD());
        fn_8005EAB0(i, self->mTevStage[i].getAlphaA(), self->mTevStage[i].getAlphaB(), self->mTevStage[i].getAlphaC(),
                    self->mTevStage[i].getAlphaD());
        fn_8005EAF4(i, self->mTevStage[i].getCOp(), self->mTevStage[i].getCBias(), self->mTevStage[i].getCScale(),
                    self->mTevStage[i].getCClamp(), self->mTevStage[i].getCReg());
        fn_8005EB5C(i, self->mTevStage[i].getAOp(), self->mTevStage[i].getABias(), self->mTevStage[i].getAScale(),
                    self->mTevStage[i].getAClamp(), self->mTevStage[i].getAReg());
        fn_8005ED30(i, self->mTevKColorSel[i] != 0xFF ? (GXTevKColorSel)self->mTevKColorSel[i] : GX_TEV_KCSEL_1);
        fn_8005ED8C(i, self->mTevKAlphaSel[i] != 0xFF ? (GXTevKAlphaSel)self->mTevKAlphaSel[i] : GX_TEV_KASEL_1);
    }
    for (int i = 0; i < 4; i++) {
        fn_8005ECBC(i, self->mTevKColor[i]);
    }
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EDE8(i, self->mTevStage[i].getRasSel(), self->mTevStage[i].getTexSel());
    }
    for (int i = 0; i < 4; i++) {
        fn_8005EE30(i, self->mTevSwapModeTable[i].getR(), self->mTevSwapModeTable[i].getG(),
                    self->mTevSwapModeTable[i].getB(), self->mTevSwapModeTable[i].getA());
    }
    for (u8 i = 0; i < self->mTevStageNum; i++) {
        fn_800B6074(&self->mIndTevStage[i], i);
    }
}
#pragma cplusplus reset

extern "C" void* lbl_80499C9C[]; /* J2DTevBlock8's vtable */
extern "C" void fn_800AAB3C(J2DTevBlock4* self, s32 texMapID, u32 index) {
    if (index < 4 && self->mTexture[index] != NULL && self->mTexture[index]->mTexInfo != NULL) {
        fn_80092984(self->mTexture[index], texMapID);
    }
}

#pragma cplusplus on
extern "C" J2DTevBlock8* fn_800AAB84(J2DTevBlock8* self) {
    *(void**)self = lbl_80499F8C;
    *(void**)self = lbl_80499C9C;
    fn_80066FFC(self->mTevOrder, (void*)fn_800A733C, 0, sizeof(J2DTevOrder), 8);
    fn_80066FFC(self->mTevColor, (void*)fn_800A7338, 0, sizeof(J2DGXColorS10), 4);
    fn_80066FFC(self->mTevStage, (void*)fn_800A6650, 0, sizeof(J2DTevStage), 8);
    fn_80066FFC(self->mTevKColor, (void*)fn_8009711C, 0, sizeof(J2DGXColor), 4);
    fn_80066FFC(self->mTevSwapModeTable, (void*)fn_800A732C, 0, sizeof(J2DTevSwapModeTable), 4);
    fn_80066FFC(self->mIndTevStage, (void*)fn_800A7298, 0, sizeof(J2DIndTevStage), 8);
    for (int i = 0; i < 8; i++) {
        self->mTexture[i] = 0;
    }
    self->mUndeleteFlag = 0;
    self->initialize();
    return self;
}
#pragma cplusplus reset

extern "C" J2DTevBlock8* fn_800AACAC(J2DTevBlock8* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499C9C;
        for (int i = 0; i < 8; i++) {
            if (self->mUndeleteFlag & (1 << i)) {
                dtor_80092364(self->mTexture[i], 1);
            }
            dtor_80084580(self->mPalette[i]);
        }
        if (self->field_0x121) {
            delete self->mFont;
        }
        if (self != NULL) {
            *(void**)self = lbl_80499F8C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" bool fn_800AB21C(J2DTevBlock8* self, u8 num) {
    for (u8 i = 0; i < num; i++) {
        if (i >= 8) {
            return false;
        }
        if (self->mTexture[i] == NULL) {
            self->mTexture[i] = new JUTTexture();
            if (self->mTexture[i] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << i;
        }
    }
    return true;
}

extern "C" bool fn_800AB6C4(J2DTevBlock8* self, u32 index, JUTTexture* texture) {
    if (index >= 8 || texture == NULL) {
        return false;
    }

    u8 textureNum;
    for (textureNum = 0; textureNum < 8; textureNum++) {
        if (self->mTexture[textureNum] == NULL || self->mTexture[textureNum]->mTexInfo == NULL) {
            break;
        }
    }
    if (textureNum < index) {
        return false;
    }
    if (textureNum == 8) {
        return false;
    }

    if (self->mTexture[7] != NULL && self->mTexture[7]->mTexInfo == NULL) {
        if (self->mUndeleteFlag & 0x80) {
            dtor_80092364(self->mTexture[7], 1);
        }
        self->mUndeleteFlag &= 0x7F;
    }
    for (u8 i = 7; i > index; i--) {
        self->mTexture[i] = self->mTexture[i - 1];
        self->mPalette[i] = self->mPalette[i - 1];
        self->mTexNo[i] = self->mTexNo[i - 1];
    }
    self->mTexture[index] = texture;
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    self->shiftDeleteFlag(index, true);
    self->mUndeleteFlag &= ~(1 << index);
    return true;
}

extern "C" bool fn_800AB85C(J2DTevBlock8* self, u32 index, const ResTIMG* img) {
    if (index >= 8) {
        return false;
    }

    u8 tlutName = 0;
    if (img != NULL && img->indexTexture != 0) {
        u8 usedTluts = 0;
        for (u32 i = 0; i < 8; i++) {
            if (i != index && self->mTexture[i] != NULL) {
                const ResTIMG* otherImg = self->mTexture[i]->getTexInfo();
                if (otherImg != NULL && otherImg->indexTexture != 0) {
                    s32 base = 0;
                    s32 otherTlut = self->mTexture[i]->mTlutName;
                    if (otherTlut >= 0x10) {
                        base = 0x10;
                    }
                    u8 tlut = otherTlut - base;
                    if (tlut < 8) {
                        usedTluts |= 1 << tlut;
                    }
                }
            }
        }
        for (u8 i = 0; i < 4; i++) {
            if ((usedTluts & (1 << i)) == 0) {
                tlutName = i;
                break;
            }
        }
    }

    if (self->mTexture[index] == NULL) {
        if (img != NULL) {
            self->mTexture[index] = new JUTTexture(img, tlutName);
            if (self->mTexture[index] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << index;
        } else {
            self->mUndeleteFlag &= ~(1 << index);
        }
    } else if (self->mUndeleteFlag & (1 << index)) {
        if (img != NULL) {
            fn_800923D8(self->mTexture[index], img, tlutName);
        } else {
            dtor_80092364(self->mTexture[index], 1);
            self->mTexture[index] = 0;
            self->mUndeleteFlag &= ~(1 << index);
        }
    } else {
        self->mTexture[index] = 0;
        if (img != NULL) {
            self->mTexture[index] = new JUTTexture(img, 0);
            if (self->mTexture[index] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << index;
        }
    }
    dtor_80084580(self->mPalette[index]);
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}

#pragma use_lmw_stmw on
extern "C" bool fn_800ABB40(J2DTevBlock8* self, u32 index, JUTTexture* texture) {
    if (index >= 8) {
        return false;
    }
    if (self->mUndeleteFlag & (1 << index)) {
        dtor_80092364(self->mTexture[index], 1);
    }
    self->mTexture[index] = texture;
    self->mUndeleteFlag &= ~(1 << index);
    dtor_80084580(self->mPalette[index]);
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}

extern "C" bool fn_800ABBE8(J2DTevBlock8* self, u32 index) {
    if (index >= 8) {
        return false;
    }
    if (self->mUndeleteFlag & (1 << index)) {
        dtor_80092364(self->mTexture[index], 1);
    }
    dtor_80084580(self->mPalette[index]);
    for (u32 i = index; i < 7; i++) {
        self->mTexture[i] = self->mTexture[i + 1];
        self->mPalette[i] = self->mPalette[i + 1];
        self->mTexNo[i] = self->mTexNo[i + 1];
    }
    self->mTexture[7] = 0;
    self->mPalette[7] = 0;
    self->mTexNo[7] = 0xFFFF;
    self->shiftDeleteFlag(index, false);
    return true;
}

#pragma use_lmw_stmw reset

extern "C" bool fn_800ABDF8(J2DTevBlock8* self, ResFONT* resFont) {
    if (resFont == NULL) {
        return false;
    }
    JUTFont* font = (JUTFont*)fn_80084370(0x70);
    if (font != NULL) {
        font = fn_80090DF0(font, resFont, NULL);
    }
    if (font == NULL) {
        return false;
    }
    if (self->field_0x121) {
        delete self->mFont;
    }
    self->mFont = font;
    self->field_0x121 = true;
    return true;
}

extern "C" bool fn_800ABEAC(J2DTevBlock8* self, JUTFont* font) {
    if (font == NULL) {
        return false;
    }
    if (self->field_0x121) {
        delete self->mFont;
    }
    self->mFont = font;
    self->field_0x121 = false;
    return true;
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" {
extern const u8 lbl_8053BB1C;                                /* j2dDefaultDither */
void fn_80092984(JUTTexture* self, s32 texMapID);            /* JUTTexture::load */
void fn_800B60C8(J2DIndTexMtx* self, u8 index);              /* J2DIndTexMtx::load */
void fn_800B60F8(J2DIndTexCoordScale* self, u8 indStage);    /* J2DIndTexCoordScale::load */
void fn_800B6128(J2DIndTexOrder* self, u8 indStage);         /* J2DIndTexOrder::load */
}

extern "C" void* lbl_80499BE0[]; /* J2DTevBlock16's vtable */

#pragma use_lmw_stmw on
/* J2DTevBlock8::setPalette(u32, const ResTLUT*) */
extern "C" bool fn_800ABF28(J2DTevBlock8* self, u32 index, const ResTLUT* tlut) {
    if (index >= 8) {
        return false;
    }
    if (tlut != NULL) {
        if (self->mPalette[index] == NULL) {
            self->mPalette[index] = new JUTPalette(index, tlut);
            if (self->mPalette[index] == NULL) {
                return false;
            }
        } else {
            fn_8008EB34(self->mPalette[index], 0, tlut);
        }
        if (self->mTexture[index] != NULL) {
            fn_800926F0(self->mTexture[index], self->mPalette[index]);
        }
    } else {
        dtor_80084580(self->mPalette[index]);
        self->mPalette[index] = 0;
    }
    return true;
}

/* J2DTevBlock8::shiftDeleteFlag(u8, bool) */
extern "C" void fn_800ABFF8(J2DTevBlock8* self, u8 index, bool insert) {
    if (insert) {
        int low = self->mUndeleteFlag & ((1 << index) - 1);
        int high = self->mUndeleteFlag & ~((1 << index) - 1);
        self->mUndeleteFlag = low | (high << 1);
    } else {
        int low = self->mUndeleteFlag & ((1 << index) - 1);
        int high = self->mUndeleteFlag & ~((1 << (index + 1)) - 1);
        self->mUndeleteFlag = low | (high >> 1);
    }
}

#pragma push
#pragma use_lmw_stmw reset
extern "C" void fn_800AC064(J2DTevBlock8* self) {
    for (int i = 0; i < 8; i++) {
        self->loadTexture(i, i);
    }
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EF80(i, self->mTevOrder[i].mTexCoordID, self->mTevOrder[i].mTexMapID, self->mTevOrder[i].mColorChannelID);
    }
    for (int i = 0; i < 4; i++) {
        fn_8005EC40(i != 3 ? (GXTevRegID)(i + 1) : GX_TEVPREV, *(GXColorS10*)&self->mTevColor[i]);
    }
    fn_8005F11C(self->mTevStageNum);
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EA6C(i, self->mTevStage[i].getColorA(), self->mTevStage[i].getColorB(), self->mTevStage[i].getColorC(),
                    self->mTevStage[i].getColorD());
        fn_8005EAB0(i, self->mTevStage[i].getAlphaA(), self->mTevStage[i].getAlphaB(), self->mTevStage[i].getAlphaC(),
                    self->mTevStage[i].getAlphaD());
        fn_8005EAF4(i, self->mTevStage[i].getCOp(), self->mTevStage[i].getCBias(), self->mTevStage[i].getCScale(),
                    self->mTevStage[i].getCClamp(), self->mTevStage[i].getCReg());
        fn_8005EB5C(i, self->mTevStage[i].getAOp(), self->mTevStage[i].getABias(), self->mTevStage[i].getAScale(),
                    self->mTevStage[i].getAClamp(), self->mTevStage[i].getAReg());
        fn_8005ED30(i, self->mTevKColorSel[i] != 0xFF ? (GXTevKColorSel)self->mTevKColorSel[i] : GX_TEV_KCSEL_1);
        fn_8005ED8C(i, self->mTevKAlphaSel[i] != 0xFF ? (GXTevKAlphaSel)self->mTevKAlphaSel[i] : GX_TEV_KASEL_1);
    }
    for (int i = 0; i < 4; i++) {
        fn_8005ECBC(i, self->mTevKColor[i]);
    }
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EDE8(i, self->mTevStage[i].getRasSel(), self->mTevStage[i].getTexSel());
    }
    for (int i = 0; i < 4; i++) {
        fn_8005EE30(i, self->mTevSwapModeTable[i].getR(), self->mTevSwapModeTable[i].getG(),
                    self->mTevSwapModeTable[i].getB(), self->mTevSwapModeTable[i].getA());
    }
    for (u8 i = 0; i < self->mTevStageNum; i++) {
        fn_800B6074(&self->mIndTevStage[i], i);
    }
}
#pragma pop

/* J2DTevBlock8::loadTexture(GXTexMapID, u32) */
extern "C" void fn_800AC34C(J2DTevBlock8* self, s32 texMapID, u32 index) {
    if (index < 8 && self->mTexture[index] != NULL && self->mTexture[index]->mTexInfo != NULL) {
        fn_80092984(self->mTexture[index], texMapID);
    }
}

extern "C" J2DTevBlock16* fn_800AC394(J2DTevBlock16* self) {
    *(void**)self = lbl_80499F8C;
    *(void**)self = lbl_80499BE0;
    fn_80066FFC(self->mTevOrder, (void*)fn_800A733C, 0, sizeof(J2DTevOrder), 16);
    fn_80066FFC(self->mTevColor, (void*)fn_800A7338, 0, sizeof(J2DGXColorS10), 4);
    fn_80066FFC(self->mTevStage, (void*)fn_800A6650, 0, sizeof(J2DTevStage), 16);
    fn_80066FFC(self->mTevKColor, (void*)fn_8009711C, 0, sizeof(J2DGXColor), 4);
    fn_80066FFC(self->mTevSwapModeTable, (void*)fn_800A732C, 0, sizeof(J2DTevSwapModeTable), 4);
    fn_80066FFC(self->mIndTevStage, (void*)fn_800A7298, 0, sizeof(J2DIndTevStage), 16);
    for (int i = 0; i < 8; i++) {
        self->mTexture[i] = 0;
    }
    self->mUndeleteFlag = 0;
    self->initialize();
    return self;
}

/* J2DTevBlock16::~J2DTevBlock16() */
extern "C" J2DTevBlock16* fn_800AC4BC(J2DTevBlock16* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499BE0;
        for (s32 i = 0; i < 8; i++) {
            if (self->mUndeleteFlag & (1 << i)) {
                dtor_80092364(self->mTexture[i], 1);
            }
            dtor_80084580(self->mPalette[i]);
        }
        if (self->field_0x1B1) {
            delete self->mFont;
        }
        if (self != NULL) {
            *(void**)self = lbl_80499F8C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* J2DTevBlock16::prepareTexture(u8) */
extern "C" bool fn_800ACADC(J2DTevBlock16* self, u8 num) {
    for (u8 i = 0; i < num; i++) {
        if (i >= 8) {
            return false;
        }
        if (self->mTexture[i] == NULL) {
            self->mTexture[i] = new JUTTexture();
            if (self->mTexture[i] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << i;
        }
    }
    return true;
}

extern "C" bool fn_800ACF84(J2DTevBlock16* self, u32 index, JUTTexture* texture) {
    if (index >= 8 || texture == NULL) {
        return false;
    }

    u8 textureNum;
    for (textureNum = 0; textureNum < 8; textureNum++) {
        if (self->mTexture[textureNum] == NULL || self->mTexture[textureNum]->mTexInfo == NULL) {
            break;
        }
    }
    if (textureNum < index) {
        return false;
    }
    if (textureNum == 8) {
        return false;
    }

    if (self->mTexture[7] != NULL && self->mTexture[7]->mTexInfo == NULL) {
        if (self->mUndeleteFlag & 0x80) {
            dtor_80092364(self->mTexture[7], 1);
        }
        self->mUndeleteFlag &= 0x7F;
    }
    for (u8 i = 7; i > index; i--) {
        self->mTexture[i] = self->mTexture[i - 1];
        self->mPalette[i] = self->mPalette[i - 1];
        self->mTexNo[i] = self->mTexNo[i - 1];
    }
    self->mTexture[index] = texture;
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    self->shiftDeleteFlag(index, true);
    self->mUndeleteFlag &= ~(1 << index);
    return true;
}

extern "C" bool fn_800AD11C(J2DTevBlock16* self, u32 index, const ResTIMG* img) {
    if (index >= 8) {
        return false;
    }

    u8 tlutName = 0;
    if (img != NULL && img->indexTexture != 0) {
        u8 usedTluts = 0;
        for (u32 i = 0; i < 8; i++) {
            if (i != index && self->mTexture[i] != NULL) {
                const ResTIMG* otherImg = self->mTexture[i]->getTexInfo();
                if (otherImg != NULL && otherImg->indexTexture != 0) {
                    s32 base = 0;
                    s32 otherTlut = self->mTexture[i]->mTlutName;
                    if (otherTlut >= 0x10) {
                        base = 0x10;
                    }
                    u8 tlut = otherTlut - base;
                    if (tlut < 8) {
                        usedTluts |= 1 << tlut;
                    }
                }
            }
        }
        /* only the first four are searched, though eight can be in use */
        for (u8 i = 0; i < 4; i++) {
            if ((usedTluts & (1 << i)) == 0) {
                tlutName = i;
                break;
            }
        }
    }

    if (self->mTexture[index] == NULL) {
        if (img != NULL) {
            self->mTexture[index] = new JUTTexture(img, tlutName);
            if (self->mTexture[index] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << index;
        } else {
            self->mUndeleteFlag &= ~(1 << index);
        }
    } else if (self->mUndeleteFlag & (1 << index)) {
        if (img != NULL) {
            fn_800923D8(self->mTexture[index], img, tlutName);
        } else {
            dtor_80092364(self->mTexture[index], 1);
            self->mTexture[index] = 0;
            self->mUndeleteFlag &= ~(1 << index);
        }
    } else {
        self->mTexture[index] = 0;
        if (img != NULL) {
            self->mTexture[index] = new JUTTexture(img, 0);
            if (self->mTexture[index] == NULL) {
                return false;
            }
            self->mUndeleteFlag |= 1 << index;
        }
    }
    dtor_80084580(self->mPalette[index]);
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}

extern "C" bool fn_800AD400(J2DTevBlock16* self, u32 index, JUTTexture* texture) {
    if (index >= 8) {
        return false;
    }
    if (self->mUndeleteFlag & (1 << index)) {
        dtor_80092364(self->mTexture[index], 1);
    }
    self->mTexture[index] = texture;
    self->mUndeleteFlag &= ~(1 << index);
    dtor_80084580(self->mPalette[index]);
    self->mPalette[index] = 0;
    self->mTexNo[index] = 0xFFFF;
    return true;
}

extern "C" bool fn_800AD4A8(J2DTevBlock16* self, u32 index) {
    if (index >= 8) {
        return false;
    }
    if (self->mUndeleteFlag & (1 << index)) {
        dtor_80092364(self->mTexture[index], 1);
    }
    dtor_80084580(self->mPalette[index]);
    for (u32 i = index; i < 7; i++) {
        self->mTexture[i] = self->mTexture[i + 1];
        self->mPalette[i] = self->mPalette[i + 1];
        self->mTexNo[i] = self->mTexNo[i + 1];
    }
    self->mTexture[7] = 0;
    self->mPalette[7] = 0;
    self->mTexNo[7] = 0xFFFF;
    self->shiftDeleteFlag(index, false);
    return true;
}

extern "C" bool fn_800AD6B8(J2DTevBlock16* self, ResFONT* resFont) {
    if (resFont == NULL) {
        return false;
    }
    JUTFont* font = (JUTFont*)fn_80084370(0x70);
    if (font != NULL) {
        font = fn_80090DF0(font, resFont, NULL);
    }
    if (font == NULL) {
        return false;
    }
    if (self->field_0x1B1) {
        delete self->mFont;
    }
    self->mFont = font;
    self->field_0x1B1 = true;
    return true;
}

extern "C" bool fn_800AD76C(J2DTevBlock16* self, JUTFont* font) {
    if (font == NULL) {
        return false;
    }
    if (self->field_0x1B1) {
        delete self->mFont;
    }
    self->mFont = font;
    self->field_0x1B1 = false;
    return true;
}

extern "C" bool fn_800AD7E8(J2DTevBlock16* self, u32 index, const ResTLUT* tlut) {
    if (index >= 8) {
        return false;
    }
    if (tlut != NULL) {
        if (self->mPalette[index] == NULL) {
            self->mPalette[index] = new JUTPalette(index, tlut);
            if (self->mPalette[index] == NULL) {
                return false;
            }
        } else {
            fn_8008EB34(self->mPalette[index], 0, tlut);
        }
        if (self->mTexture[index] != NULL) {
            fn_800926F0(self->mTexture[index], self->mPalette[index]);
        }
    } else {
        dtor_80084580(self->mPalette[index]);
        self->mPalette[index] = 0;
    }
    return true;
}

#pragma use_lmw_stmw reset

/* J2DTevBlock16::shiftDeleteFlag(u8, bool) */
extern "C" void fn_800AD8B8(J2DTevBlock16* self, u8 index, bool insert) {
    if (insert) {
        int low = self->mUndeleteFlag & ((1 << index) - 1);
        int high = self->mUndeleteFlag & ~((1 << index) - 1);
        self->mUndeleteFlag = low | (high << 1);
    } else {
        int low = self->mUndeleteFlag & ((1 << index) - 1);
        int high = self->mUndeleteFlag & ~((1 << (index + 1)) - 1);
        self->mUndeleteFlag = low | (high >> 1);
    }
}

extern "C" void fn_800AD924(J2DTevBlock16* self) {
    for (int i = 0; i < 8; i++) {
        self->loadTexture(i, i);
    }
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EF80(i, self->mTevOrder[i].mTexCoordID, self->mTevOrder[i].mTexMapID, self->mTevOrder[i].mColorChannelID);
    }
    for (int i = 0; i < 4; i++) {
        fn_8005EC40(i != 3 ? (GXTevRegID)(i + 1) : GX_TEVPREV, *(GXColorS10*)&self->mTevColor[i]);
    }
    fn_8005F11C(self->mTevStageNum);
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EA6C(i, self->mTevStage[i].getColorA(), self->mTevStage[i].getColorB(), self->mTevStage[i].getColorC(),
                    self->mTevStage[i].getColorD());
        fn_8005EAB0(i, self->mTevStage[i].getAlphaA(), self->mTevStage[i].getAlphaB(), self->mTevStage[i].getAlphaC(),
                    self->mTevStage[i].getAlphaD());
        fn_8005EAF4(i, self->mTevStage[i].getCOp(), self->mTevStage[i].getCBias(), self->mTevStage[i].getCScale(),
                    self->mTevStage[i].getCClamp(), self->mTevStage[i].getCReg());
        fn_8005EB5C(i, self->mTevStage[i].getAOp(), self->mTevStage[i].getABias(), self->mTevStage[i].getAScale(),
                    self->mTevStage[i].getAClamp(), self->mTevStage[i].getAReg());
        fn_8005ED30(i, self->mTevKColorSel[i] != 0xFF ? (GXTevKColorSel)self->mTevKColorSel[i] : GX_TEV_KCSEL_1);
        fn_8005ED8C(i, self->mTevKAlphaSel[i] != 0xFF ? (GXTevKAlphaSel)self->mTevKAlphaSel[i] : GX_TEV_KASEL_1);
    }
    for (int i = 0; i < 4; i++) {
        fn_8005ECBC(i, self->mTevKColor[i]);
    }
    for (int i = 0; i < self->mTevStageNum; i++) {
        fn_8005EDE8(i, self->mTevStage[i].getRasSel(), self->mTevStage[i].getTexSel());
    }
    for (int i = 0; i < 4; i++) {
        fn_8005EE30(i, self->mTevSwapModeTable[i].getR(), self->mTevSwapModeTable[i].getG(),
                    self->mTevSwapModeTable[i].getB(), self->mTevSwapModeTable[i].getA());
    }
    for (u8 i = 0; i < self->mTevStageNum; i++) {
        fn_800B6074(&self->mIndTevStage[i], i);
    }
}

/* J2DTevBlock16::loadTexture(GXTexMapID, u32) */
extern "C" void fn_800ADC0C(J2DTevBlock16* self, s32 texMapID, u32 index) {
    if (index < 8 && self->mTexture[index] != NULL && self->mTexture[index]->mTexInfo != NULL) {
        fn_80092984(self->mTexture[index], texMapID);
    }
}

extern "C" void fn_800ADC54(J2DIndBlockFull* self) {
    self->mIndTexStageNum = 0;
    for (int i = 0; i < 4; i++) {
        self->mIndTexOrder[i].J2DIndTexOrderInfo::operator=(lbl_8053BAFC);
    }
    for (int i = 0; i < 3; i++) {
        self->mIndTexMtx[i].J2DIndTexMtxInfo::operator=(lbl_80463234);
    }
    for (int i = 0; i < 4; i++) {
        self->mIndTexCoordScale[i].J2DIndTexCoordScaleInfo::operator=(lbl_8053BB08);
    }
}

/* J2DIndBlockFull::setGX */
extern "C" void fn_800ADD9C(J2DIndBlockFull* self) {
    fn_8005E8B8(self->mIndTexStageNum);
    for (u8 i = 0; i < self->mIndTexStageNum; i++) {
        fn_800B60C8(&self->mIndTexMtx[i], i);
    }
    for (u8 i = 0; i < self->mIndTexStageNum; i++) {
        fn_800B60F8(&self->mIndTexCoordScale[i], i);
    }
    for (u8 i = 0; i < self->mIndTexStageNum; i++) {
        fn_800B6128(&self->mIndTexOrder[i], i);
    }
}

/* J2DPEBlock::initialize */
#pragma auto_inline off /* J2DMaterial, a separate file, calls it */
/* J2DPEBlock::initialize() */
extern "C" void fn_800ADE68(J2DPEBlock* self) {
    self->mAlphaComp.mAlphaCmp = lbl_8053BB26;
    self->mAlphaComp.mRef0 = 0;
    self->mAlphaComp.mRef1 = 0;
    self->mBlend.setBlendInfo(lbl_8053BB18);
    self->mDither = lbl_8053BB1C;
}
#pragma auto_inline reset

#pragma auto_inline off /* J2DMaterial, a separate file, calls it */
/* J2DPEBlock::setGX */
extern "C" void fn_800ADEAC(J2DPEBlock* self) {
    fn_8005EEB0(J2DAlphaComp_getComp0(&self->mAlphaComp), J2DAlphaComp_getRef0(&self->mAlphaComp),
                J2DAlphaComp_getOp(&self->mAlphaComp), J2DAlphaComp_getComp1(&self->mAlphaComp),
                self->mAlphaComp.mRef1);
    J2DBlend_setGX(&self->mBlend);
    fn_8005F674(self->mDither);
}
#pragma auto_inline reset
#pragma cplusplus reset
u32 fn_800ADF0C(void) {
    return 'IBLF';
}

void fn_800ADF18(J2DIndBlockFull* self, u8 num) {
    self->mIndTexStageNum = num;
}

u8 fn_800ADF20(J2DIndBlockFull* self) {
    return self->mIndTexStageNum;
}

#pragma cplusplus on
extern "C" void fn_800ADF28(J2DIndBlockFull* __restrict self, u32 index, const J2DIndTexOrder* __restrict order) {
    self->mIndTexOrder[index].mTexCoordID = order->mTexCoordID;
    self->mIndTexOrder[index].mTexMapID = order->mTexMapID;
}

extern "C" J2DIndTexOrder* fn_800ADF44(J2DIndBlockFull* self, u32 index) {
    return &self->mIndTexOrder[index];
}

extern "C" void fn_800ADF58(J2DIndBlockFull* __restrict self, u32 index, const J2DIndTexMtx* __restrict mtx) {
    self->mIndTexMtx[index] = *mtx;
}

extern "C" J2DIndTexMtx* fn_800ADF9C(J2DIndBlockFull* self, u32 index) {
    return &self->mIndTexMtx[index];
}

extern "C" void fn_800ADFB0(J2DIndBlockFull* __restrict self, u32 index, const J2DIndTexCoordScale* __restrict scale) {
    self->mIndTexCoordScale[index] = *scale;
}

extern "C" J2DIndTexCoordScale* fn_800ADFCC(J2DIndBlockFull* self, u32 index) {
    return &self->mIndTexCoordScale[index];
}

extern "C" J2DIndBlockFull* fn_800ADFE0(J2DIndBlockFull* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_80499B70;
        fn_80066F84(self->mIndTexCoordScale, (void*)fn_800AE0B8, sizeof(J2DIndTexCoordScale), 4);
        fn_80066F84(self->mIndTexMtx, (void*)fn_800AE07C, sizeof(J2DIndTexMtx), 3);
        if (self != NULL) {
            self->vtable = lbl_80499BA8;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J2DIndTexMtx* fn_800AE07C(J2DIndTexMtx* self, s16 flag) {
    if (self != NULL) {
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J2DIndTexCoordScale* fn_800AE0B8(J2DIndTexCoordScale* self, s16 flag) {
    if (self != NULL) {
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus reset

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

extern u8 lbl_80499BA8[];
void* fn_800AE124(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499BA8;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

u32 fn_800AE16C(void) {
    return 'TV16';
}

s32 fn_800AE178(void) {
    return 0x10;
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

u16 fn_800AE1A8(J2DTevBlock16* self) {
    return self->mFontNo;
}

#pragma cplusplus on
extern "C" void fn_800AE1B0(J2DTevBlock16* __restrict self, u32 index, const J2DTevOrder* __restrict order) {
    self->mTevOrder[index].mTexCoordID = order->mTexCoordID;
    self->mTevOrder[index].mTexMapID = order->mTexMapID;
    self->mTevOrder[index].mColorChannelID = order->mColorChannelID;
}
#pragma cplusplus reset

J2DTevOrder* fn_800AE1D4(J2DTevBlock16* self, u32 index) {
    return &self->mTevOrder[index];
}

#pragma cplusplus on
extern "C" void fn_800AE1E8(J2DTevBlock16* __restrict self, u32 index, const J2DGXColorS10* __restrict color) {
    self->mTevColor[index].r = color->r;
    self->mTevColor[index].g = color->g;
    self->mTevColor[index].b = color->b;
    self->mTevColor[index].a = color->a;
}
#pragma cplusplus reset

J2DGXColorS10* fn_800AE214(J2DTevBlock16* self, u32 index) {
    return &self->mTevColor[index];
}

#pragma cplusplus on
extern "C" void fn_800AE228(J2DTevBlock16* __restrict self, u32 index, const J2DGXColor* __restrict color) {
    self->mTevKColor[index] = *color;
}
#pragma cplusplus reset

J2DGXColor* fn_800AE254(J2DTevBlock16* self, u32 index) {
    return &self->mTevKColor[index];
}

void fn_800AE268(J2DTevBlock16* self, u32 index, u8 sel) {
    self->mTevKColorSel[index] = sel;
}

u8 fn_800AE274(J2DTevBlock16* self, u32 index) {
    return self->mTevKColorSel[index];
}

void fn_800AE280(J2DTevBlock16* self, u32 index, u8 sel) {
    self->mTevKAlphaSel[index] = sel;
}

u8 fn_800AE28C(J2DTevBlock16* self, u32 index) {
    return self->mTevKAlphaSel[index];
}

void fn_800AE298(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x76) = arg1;
}

u8 fn_800AE2A0(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x76);
}

void fn_800AE2A8(J2DTevBlock16* __restrict self, u32 index, const J2DTevStage* __restrict stage) {
    self->mTevStage[index].mData[1] = stage->mData[1];
    self->mTevStage[index].mData[2] = stage->mData[2];
    self->mTevStage[index].mData[3] = stage->mData[3];
    self->mTevStage[index].mData[5] = stage->mData[5];
    self->mTevStage[index].mData[6] = stage->mData[6];
    self->mTevStage[index].mData[7] = stage->mData[7];
}

J2DTevStage* fn_800AE2E4(J2DTevBlock16* self, u32 index) {
    return &self->mTevStage[index];
}

void fn_800AE2F8(J2DTevBlock16* __restrict self, u32 index, const J2DTevSwapModeInfo* __restrict info) {
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x0C) | (info->mTexSel << 2);
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x03) | info->mRasSel;
}

void fn_800AE330(J2DTevBlock16* self, u32 index, const J2DTevSwapModeTable* table) {
    self->mTevSwapModeTable[index].mIndex = table->mIndex;
}

J2DTevSwapModeTable* fn_800AE340(J2DTevBlock16* self, u32 index) {
    return &self->mTevSwapModeTable[index];
}

#pragma cplusplus on
extern "C" void fn_800AE350(J2DTevBlock16* self, u32 index, J2DIndTevStage stage) {
    self->mIndTevStage[index] = stage;
}
#pragma cplusplus reset
J2DIndTevStage* fn_800AE364(J2DTevBlock16* self, u32 index) {
    return &self->mIndTevStage[index];
}

#pragma cplusplus on
extern "C" bool fn_800AE378(J2DTevBlock16* self, u32 index, const ResTIMG* img) {
    return self->insertTexture(index, img, 0);
}
#pragma cplusplus reset

JUTTexture* fn_800AE3A8(J2DTevBlock16* self, u32 index) {
    if (index >= 8) {
        return NULL;
    }
    return self->mTexture[index];
}

JUTPalette* fn_800AE3C8(J2DTevBlock16* self, u32 index) {
    if (index >= 8) {
        return NULL;
    }
    return self->mPalette[index];
}

s32 fn_800AE3E8(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x1AC);
}

void fn_800AE3F0(J2DTevBlock16* self, u8 flag) {
    self->mUndeleteFlag &= flag;
}

void fn_800AE400(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x1B1) = 0;
}

s32 fn_800AE40C(void) {
    return 0x54564238;
}

s32 fn_800AE418(void) {
    return 8;
}

void fn_800AE420(J2DTevBlock16* self, u32 index, u16 texNo) {
    self->mTexNo[index] = texNo;
}

u16 fn_800AE430(J2DTevBlock16* self, u32 index) {
    return self->mTexNo[index];
}

void fn_800AE440(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0x14) = arg1;
}

u16 fn_800AE448(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 0x14);
}

#pragma cplusplus on
extern "C" void fn_800AE450(J2DTevBlock8* __restrict self, u32 index, const J2DTevOrder* __restrict order) {
    self->mTevOrder[index].mTexCoordID = order->mTexCoordID;
    self->mTevOrder[index].mTexMapID = order->mTexMapID;
    self->mTevOrder[index].mColorChannelID = order->mColorChannelID;
}
#pragma cplusplus reset

J2DTevOrder* fn_800AE474(J2DTevBlock8* self, u32 index) {
    return &self->mTevOrder[index];
}

#pragma cplusplus on
extern "C" void fn_800AE488(J2DTevBlock8* __restrict self, u32 index, const J2DGXColorS10* __restrict color) {
    self->mTevColor[index].r = color->r;
    self->mTevColor[index].g = color->g;
    self->mTevColor[index].b = color->b;
    self->mTevColor[index].a = color->a;
}
#pragma cplusplus reset

J2DGXColorS10* fn_800AE4B4(J2DTevBlock8* self, u32 index) {
    return &self->mTevColor[index];
}

#pragma cplusplus on
extern "C" void fn_800AE4C8(J2DTevBlock8* __restrict self, u32 index, const J2DGXColor* __restrict color) {
    self->mTevKColor[index] = *color;
}
#pragma cplusplus reset

J2DGXColor* fn_800AE4F4(J2DTevBlock8* self, u32 index) {
    return &self->mTevKColor[index];
}

void fn_800AE508(J2DTevBlock8* self, u32 index, u8 sel) {
    self->mTevKColorSel[index] = sel;
}

u8 fn_800AE514(J2DTevBlock8* self, u32 index) {
    return self->mTevKColorSel[index];
}

void fn_800AE520(J2DTevBlock8* self, u32 index, u8 sel) {
    self->mTevKAlphaSel[index] = sel;
}

u8 fn_800AE52C(J2DTevBlock8* self, u32 index) {
    return self->mTevKAlphaSel[index];
}

void fn_800AE538(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x56) = arg1;
}

u8 fn_800AE540(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x56);
}

void fn_800AE548(J2DTevBlock8* __restrict self, u32 index, const J2DTevStage* __restrict stage) {
    self->mTevStage[index].mData[1] = stage->mData[1];
    self->mTevStage[index].mData[2] = stage->mData[2];
    self->mTevStage[index].mData[3] = stage->mData[3];
    self->mTevStage[index].mData[5] = stage->mData[5];
    self->mTevStage[index].mData[6] = stage->mData[6];
    self->mTevStage[index].mData[7] = stage->mData[7];
}

J2DTevStage* fn_800AE584(J2DTevBlock8* self, u32 index) {
    return &self->mTevStage[index];
}

void fn_800AE598(J2DTevBlock8* __restrict self, u32 index, const J2DTevSwapModeInfo* __restrict info) {
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x0C) | (info->mTexSel << 2);
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x03) | info->mRasSel;
}

void fn_800AE5D0(J2DTevBlock8* self, u32 index, const J2DTevSwapModeTable* table) {
    self->mTevSwapModeTable[index].mIndex = table->mIndex;
}

J2DTevSwapModeTable* fn_800AE5E0(J2DTevBlock8* self, u32 index) {
    return &self->mTevSwapModeTable[index];
}

#pragma cplusplus on
extern "C" void fn_800AE5F0(J2DTevBlock8* self, u32 index, J2DIndTevStage stage) {
    self->mIndTevStage[index] = stage;
}
#pragma cplusplus reset

J2DIndTevStage* fn_800AE604(J2DTevBlock8* self, u32 index) {
    return &self->mIndTevStage[index];
}

#pragma cplusplus on
extern "C" bool fn_800AE618(J2DTevBlock8* self, u32 index, const ResTIMG* img) {
    return self->insertTexture(index, img, 0);
}
#pragma cplusplus reset

JUTTexture* fn_800AE648(J2DTevBlock8* self, u32 index) {
    if (index >= 8) {
        return NULL;
    }
    return self->mTexture[index];
}

JUTPalette* fn_800AE668(J2DTevBlock8* self, u32 index) {
    if (index >= 8) {
        return NULL;
    }
    return self->mPalette[index];
}

s32 fn_800AE688(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x11C);
}

void fn_800AE690(J2DTevBlock8* self, u8 flag) {
    self->mUndeleteFlag &= flag;
}

void fn_800AE6A0(J2DTevBlock8* self) {
    self->field_0x121 = 0;
}

u32 fn_800AE6AC(void) {
    return 'TVB4';
}

s32 fn_800AE6B8(void) {
    return 4;
}

void fn_800AE6C0(J2DTevBlock16* self, u32 index, u16 texNo) {
    self->mTexNo[index] = texNo;
}

u16 fn_800AE6D0(J2DTevBlock16* self, u32 index) {
    return self->mTexNo[index];
}

void fn_800AE6E0(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0xC) = arg1;
}

u16 fn_800AE6E8(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 0xC);
}

#pragma cplusplus on
extern "C" void fn_800AE6F0(J2DTevBlock4* __restrict self, u32 index, const J2DTevOrder* __restrict order) {
    self->mTevOrder[index].mTexCoordID = order->mTexCoordID;
    self->mTevOrder[index].mTexMapID = order->mTexMapID;
    self->mTevOrder[index].mColorChannelID = order->mColorChannelID;
}
#pragma cplusplus reset

J2DTevOrder* fn_800AE714(J2DTevBlock4* self, u32 index) {
    return &self->mTevOrder[index];
}

#pragma cplusplus on
extern "C" void fn_800AE728(J2DTevBlock4* __restrict self, u32 index, const J2DGXColorS10* __restrict color) {
    self->mTevColor[index].r = color->r;
    self->mTevColor[index].g = color->g;
    self->mTevColor[index].b = color->b;
    self->mTevColor[index].a = color->a;
}
#pragma cplusplus reset

J2DGXColorS10* fn_800AE754(J2DTevBlock4* self, u32 index) {
    return &self->mTevColor[index];
}

#pragma cplusplus on
extern "C" void fn_800AE768(J2DTevBlock4* __restrict self, u32 index, const J2DGXColor* __restrict color) {
    self->mTevKColor[index] = *color;
}
#pragma cplusplus reset

J2DGXColor* fn_800AE794(J2DTevBlock4* self, u32 index) {
    return &self->mTevKColor[index];
}

void fn_800AE7A8(J2DTevBlock4* self, u32 index, u8 sel) {
    self->mTevKColorSel[index] = sel;
}

u8 fn_800AE7B4(J2DTevBlock4* self, u32 index) {
    return self->mTevKColorSel[index];
}

void fn_800AE7C0(J2DTevBlock4* self, u32 index, u8 sel) {
    self->mTevKAlphaSel[index] = sel;
}

u8 fn_800AE7CC(J2DTevBlock4* self, u32 index) {
    return self->mTevKAlphaSel[index];
}

void fn_800AE7D8(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x3E) = arg1;
}

u8 fn_800AE7E0(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x3E);
}

void fn_800AE7E8(J2DTevBlock4* __restrict self, u32 index, const J2DTevStage* __restrict stage) {
    self->mTevStage[index].mData[1] = stage->mData[1];
    self->mTevStage[index].mData[2] = stage->mData[2];
    self->mTevStage[index].mData[3] = stage->mData[3];
    self->mTevStage[index].mData[5] = stage->mData[5];
    self->mTevStage[index].mData[6] = stage->mData[6];
    self->mTevStage[index].mData[7] = stage->mData[7];
}

J2DTevStage* fn_800AE824(J2DTevBlock4* self, u32 index) {
    return &self->mTevStage[index];
}

void fn_800AE838(J2DTevBlock4* __restrict self, u32 index, const J2DTevSwapModeInfo* __restrict info) {
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x0C) | (info->mTexSel << 2);
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x03) | info->mRasSel;
}

void fn_800AE870(J2DTevBlock4* self, u32 index, const J2DTevSwapModeTable* table) {
    self->mTevSwapModeTable[index].mIndex = table->mIndex;
}

J2DTevSwapModeTable* fn_800AE880(J2DTevBlock4* self, u32 index) {
    return &self->mTevSwapModeTable[index];
}

#pragma cplusplus on
extern "C" void fn_800AE890(J2DTevBlock4* self, u32 index, J2DIndTevStage stage) {
    self->mIndTevStage[index] = stage;
}
#pragma cplusplus reset

J2DIndTevStage* fn_800AE8A4(J2DTevBlock4* self, u32 index) {
    return &self->mIndTevStage[index];
}

#pragma cplusplus on
extern "C" bool fn_800AE8B8(J2DTevBlock4* self, u32 index, const ResTIMG* img) {
    return self->insertTexture(index, img, 0);
}
#pragma cplusplus reset

JUTTexture* fn_800AE8E8(J2DTevBlock4* self, u32 index) {
    if (index >= 4) {
        return NULL;
    }
    return self->mTexture[index];
}

JUTPalette* fn_800AE908(J2DTevBlock4* self, u32 index) {
    if (index >= 4) {
        return NULL;
    }
    return self->mPalette[index];
}

s32 fn_800AE928(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xAC);
}

void fn_800AE930(J2DTevBlock4* self, u8 flag) {
    self->mUndeleteFlag &= flag;
}

void fn_800AE940(J2DTevBlock4* self) {
    self->mUndeleteFlag &= 0x7F;
}

u32 fn_800AE950(void) {
    return 'TVB2';
}

s32 fn_800AE95C(void) {
    return 2;
}

void fn_800AE964(J2DTevBlock16* self, u32 index, u16 texNo) {
    self->mTexNo[index] = texNo;
}

u16 fn_800AE974(J2DTevBlock16* self, u32 index) {
    return self->mTexNo[index];
}

void fn_800AE984(J2DTevBlock2* self, u16 fontNo) {
    self->mFontNo = fontNo;
}

u16 fn_800AE98C(J2DTevBlock2* self) {
    return self->mFontNo;
}

#pragma cplusplus on
extern "C" void fn_800AE994(J2DTevBlock2* __restrict self, u32 index, const J2DTevOrder* __restrict order) {
    self->mTevOrder[index].mTexCoordID = order->mTexCoordID;
    self->mTevOrder[index].mTexMapID = order->mTexMapID;
    self->mTevOrder[index].mColorChannelID = order->mColorChannelID;
}
#pragma cplusplus reset

J2DTevOrder* fn_800AE9B8(J2DTevBlock2* self, u32 index) {
    return &self->mTevOrder[index];
}

#pragma cplusplus on
extern "C" void fn_800AE9CC(J2DTevBlock2* __restrict self, u32 index, const J2DGXColorS10* __restrict color) {
    self->mTevColor[index].r = color->r;
    self->mTevColor[index].g = color->g;
    self->mTevColor[index].b = color->b;
    self->mTevColor[index].a = color->a;
}
#pragma cplusplus reset

J2DGXColorS10* fn_800AE9F8(J2DTevBlock2* self, u32 index) {
    return &self->mTevColor[index];
}

#pragma cplusplus on
extern "C" void fn_800AEA0C(J2DTevBlock2* __restrict self, u32 index, const J2DGXColor* __restrict color) {
    self->mTevKColor[index] = *color;
}
#pragma cplusplus reset

J2DGXColor* fn_800AEA38(J2DTevBlock2* self, u32 index) {
    return &self->mTevKColor[index];
}

void fn_800AEA4C(J2DTevBlock2* self, u32 index, u8 sel) {
    self->mTevKColorSel[index] = sel;
}

u8 fn_800AEA58(J2DTevBlock2* self, u32 index) {
    return self->mTevKColorSel[index];
}

void fn_800AEA64(J2DTevBlock2* self, u32 index, u8 sel) {
    self->mTevKAlphaSel[index] = sel;
}

u8 fn_800AEA70(J2DTevBlock2* self, u32 index) {
    return self->mTevKAlphaSel[index];
}

void fn_800AEA7C(J2DTevBlock2* self, u8 num) {
    self->mTevStageNum = num;
}

u8 fn_800AEA84(J2DTevBlock2* self) {
    return self->mTevStageNum;
}

void fn_800AEA8C(J2DTevBlock2* __restrict self, u32 index, const J2DTevStage* __restrict stage) {
    self->mTevStage[index].mData[1] = stage->mData[1];
    self->mTevStage[index].mData[2] = stage->mData[2];
    self->mTevStage[index].mData[3] = stage->mData[3];
    self->mTevStage[index].mData[5] = stage->mData[5];
    self->mTevStage[index].mData[6] = stage->mData[6];
    self->mTevStage[index].mData[7] = stage->mData[7];
}

J2DTevStage* fn_800AEAC8(J2DTevBlock2* self, u32 index) {
    return &self->mTevStage[index];
}

void fn_800AEADC(J2DTevBlock2* __restrict self, u32 index, const J2DTevSwapModeInfo* __restrict info) {
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x0C) | (info->mTexSel << 2);
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x03) | info->mRasSel;
}

void fn_800AEB14(J2DTevBlock2* self, u32 index, const J2DTevSwapModeTable* table) {
    self->mTevSwapModeTable[index].mIndex = table->mIndex;
}

J2DTevSwapModeTable* fn_800AEB24(J2DTevBlock2* self, u32 index) {
    return &self->mTevSwapModeTable[index];
}

#pragma cplusplus on
extern "C" void fn_800AEB34(J2DTevBlock2* self, u32 index, J2DIndTevStage stage) {
    self->mIndTevStage[index] = stage;
}
#pragma cplusplus reset

J2DIndTevStage* fn_800AEB48(J2DTevBlock2* self, u32 index) {
    return &self->mIndTevStage[index];
}

#pragma cplusplus on
extern "C" bool fn_800AEB5C(J2DTevBlock2* self, u32 index, const ResTIMG* img) {
    return self->insertTexture(index, img, 0);
}
#pragma cplusplus reset

JUTTexture* fn_800AEB8C(J2DTevBlock2* self, u32 index) {
    if (index >= 2) {
        return NULL;
    }
    return self->mTexture[index];
}

JUTPalette* fn_800AEBAC(J2DTevBlock2* self, u32 index) {
    if (index >= 2) {
        return NULL;
    }
    return self->mPalette[index];
}

JUTFont* fn_800AEBCC(J2DTevBlock2* self) {
    return self->mFont;
}

void fn_800AEBD4(J2DTevBlock2* self, u8 flag) {
    self->mUndeleteFlag &= flag;
}

void fn_800AEBE4(J2DTevBlock2* self) {
    self->mUndeleteFlag &= 0x7F;
}

u32 fn_800AEBF4(void) {
    return 'TVB1';
}

s32 fn_800AEC00(void) {
    return 1;
}

void fn_800AEC08(J2DTevBlock16* self, u32 index, u16 texNo) {
    self->mTexNo[index] = texNo;
}

u16 fn_800AEC18(J2DTevBlock16* self, u32 index) {
    return self->mTexNo[index];
}

void fn_800AEC28(J2DTevBlock1* self, u16 fontNo) {
    self->mFontNo = fontNo;
}

u16 fn_800AEC30(J2DTevBlock1* self) {
    return self->mFontNo;
}

#pragma cplusplus on
extern "C" void fn_800AEC38(J2DTevBlock1* __restrict self, u32 index, const J2DTevOrder* __restrict order) {
    self->mTevOrder[index].mTexCoordID = order->mTexCoordID;
    self->mTevOrder[index].mTexMapID = order->mTexMapID;
    self->mTevOrder[index].mColorChannelID = order->mColorChannelID;
}
#pragma cplusplus reset

J2DTevOrder* fn_800AEC5C(J2DTevBlock1* self, u32 index) {
    return &self->mTevOrder[index];
}

#pragma cplusplus on
extern "C" void fn_800AEC70(J2DTevBlock1* __restrict self, u32 index, const J2DGXColorS10* __restrict color) {
    self->mTevColor[index].r = color->r;
    self->mTevColor[index].g = color->g;
    self->mTevColor[index].b = color->b;
    self->mTevColor[index].a = color->a;
}
#pragma cplusplus reset

J2DGXColorS10* fn_800AEC9C(J2DTevBlock1* self, u32 index) {
    return &self->mTevColor[index];
}

#pragma cplusplus on
extern "C" void fn_800AECB0(J2DTevBlock1* __restrict self, u32 index, const J2DGXColor* __restrict color) {
    self->mTevKColor[index] = *color;
}
#pragma cplusplus reset

J2DGXColor* fn_800AECDC(J2DTevBlock1* self, u32 index) {
    return &self->mTevKColor[index];
}

void fn_800AECF0(J2DTevBlock1* self, u32 index, u8 sel) {
    self->mTevKColorSel[index] = sel;
}

u8 fn_800AECFC(J2DTevBlock1* self, u32 index) {
    return self->mTevKColorSel[index];
}

void fn_800AED08(J2DTevBlock1* self, u32 index, u8 sel) {
    self->mTevKAlphaSel[index] = sel;
}

u8 fn_800AED14(J2DTevBlock1* self, u32 index) {
    return self->mTevKAlphaSel[index];
}

void fn_800AED20(void) {

}

s32 fn_800AED24(void) {
    return 1;
}

void fn_800AED2C(J2DTevBlock1* __restrict self, u32 index, const J2DTevStage* __restrict stage) {
    self->mTevStage[index].mData[1] = stage->mData[1];
    self->mTevStage[index].mData[2] = stage->mData[2];
    self->mTevStage[index].mData[3] = stage->mData[3];
    self->mTevStage[index].mData[5] = stage->mData[5];
    self->mTevStage[index].mData[6] = stage->mData[6];
    self->mTevStage[index].mData[7] = stage->mData[7];
}

J2DTevStage* fn_800AED68(J2DTevBlock1* self, u32 index) {
    return &self->mTevStage[index];
}

void fn_800AED7C(J2DTevBlock1* __restrict self, u32 index, const J2DTevSwapModeInfo* __restrict info) {
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x0C) | (info->mTexSel << 2);
    self->mTevStage[index].mData[7] = (self->mTevStage[index].mData[7] & ~0x03) | info->mRasSel;
}

void fn_800AEDB4(J2DTevBlock1* self, u32 index, const J2DTevSwapModeTable* table) {
    self->mTevSwapModeTable[index].mIndex = table->mIndex;
}

J2DTevSwapModeTable* fn_800AEDC4(J2DTevBlock1* self, u32 index) {
    return &self->mTevSwapModeTable[index];
}

#pragma cplusplus on
extern "C" void fn_800AEDD4(J2DTevBlock1* self, u32 index, J2DIndTevStage stage) {
    self->mIndTevStage[index] = stage;
}
#pragma cplusplus reset

J2DIndTevStage* fn_800AEDE8(J2DTevBlock1* self, u32 index) {
    return &self->mIndTevStage[index];
}

#pragma cplusplus on
extern "C" bool fn_800AEDFC(J2DTevBlock1* self, u32 index, const ResTIMG* img) {
    return ((J2DTevBlock*)self)->insertTexture(index, img, 0);
}
#pragma cplusplus reset

JUTTexture* fn_800AEE2C(J2DTevBlock1* self, u32 index) {
    if (index >= 1) {
        return NULL;
    }
    return self->mTexture[index];
}

JUTPalette* fn_800AEE4C(J2DTevBlock1* self, u32 index) {
    if (index >= 1) {
        return NULL;
    }
    return self->mPalette[index];
}

JUTFont* fn_800AEE6C(J2DTevBlock1* self) {
    return self->mFont;
}

void fn_800AEE74(J2DTevBlock1* self, u8 flag) {
    self->mUndeleteFlag &= flag;
}

void fn_800AEE84(J2DTevBlock1* self) {
    self->mUndeleteFlag &= 0x7F;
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

#pragma cplusplus on
extern "C" J2DMaterial* fn_800AEF1C(J2DMaterial* self) {
    *(void**)self = lbl_8049A090;

    ((J2DColorBlock*)&self->mMatColor)->vtable = lbl_8049A09C;
    fn_80066FFC(((J2DColorBlock*)&self->mMatColor)->mMatColor, (void*)fn_8009711C, 0, sizeof(JUTColor), 2);
    fn_80066FFC(((J2DColorBlock*)&self->mMatColor)->mColorChan, (void*)fn_800AF0A4, 0, sizeof(J2DColorChan), 4);
    fn_800A6B98((J2DColorBlock*)&self->mMatColor);

    ((J2DTexGenBlock*)&self->mTexGenNum)->vtable = lbl_8049A048;
    fn_80066FFC(((J2DTexGenBlock*)&self->mTexGenNum)->mTexCoord, (void*)fn_800AF03C, 0, sizeof(J2DTexCoord), 8);
    fn_800A6D38((J2DTexGenBlock*)&self->mTexGenNum);

    J2DPEBlock* peBlock = (J2DPEBlock*)&self->unk_0x78;
    peBlock->mAlphaComp.mAlphaCmp = lbl_8053BB26;
    peBlock->mAlphaComp.mRef0 = 0;
    peBlock->mAlphaComp.mRef1 = 0;
    peBlock->mBlend.setBlendInfo(lbl_8053BB18);
    fn_800ADE68(peBlock);

    self->unk_0x04 = 0;
    self->mIndex = 0xFFFF;
    self->mTevBlock = 0;
    self->mIndBlock = 0;
    self->mAnmPointer = 0;
    self->mMaterialMode = 1;
    self->mVisible = true;
    return self;
}
#pragma cplusplus reset

#pragma cplusplus on
/* J2DTexCoord::J2DTexCoord() */
extern "C" J2DTexCoord* fn_800AF03C(J2DTexCoord* self) {
    J2DTexCoord_setTexCoordInfo(self, &lbl_804631F0[0]);
    return self;
}

/* J2DColorBlock::~J2DColorBlock() */
extern "C" J2DColorBlock* fn_800AF05C(J2DColorBlock* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049A09C;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* J2DColorChan::J2DColorChan() */
extern "C" J2DColorChan* fn_800AF0A4(J2DColorChan* self) {
    self->setColorChanInfo(lbl_8053BB20);
    return self;
}

/* J2DMaterial::~J2DMaterial() */
extern "C" J2DMaterial* fn_800AF0B4(J2DMaterial* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_8049A090;
        delete self->mTevBlock;
        delete self->mIndBlock;
        dtor_80084580(self->mAnmPointer);
        fn_800A6EDC((J2DTexGenBlock*)&self->mTexGenNum, -1);
        if (&self->mMatColor != NULL) {
            ((J2DColorBlock*)&self->mMatColor)->vtable = lbl_8049A09C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma auto_inline off /* J2DPictureEx and J2DTextBoxEx, separate files, call it */
extern "C" void fn_800AF174(J2DMaterial* self) {
    if (self->mVisible) {
        fn_800A6C44((J2DColorBlock*)&self->mMatColor);
        fn_800A6E28((J2DTexGenBlock*)&self->mTexGenNum);
        if (self->mTevBlock != NULL) {
            self->mTevBlock->unk_0x0C();
        }
        if (self->mIndBlock != NULL) {
            self->mIndBlock->unk_0x0C();
        }
        fn_800ADEAC((J2DPEBlock*)&self->unk_0x78);
    }
}

#pragma cplusplus on
extern "C" void* fn_800843BC(u32 size, int alignment); /* operator new(u32, int) */

#pragma dont_inline on /* the J2DTevBlock constructors are in a separate file */
/* J2DMaterial::createTevBlock(int, bool) */
extern "C" J2DTevBlock* fn_800AF1F8(s32 stageNum, bool noAlign) {
    if (noAlign) {
        if (stageNum <= 1) {
            J2DTevBlock1* block = (J2DTevBlock1*)fn_80084370(sizeof(J2DTevBlock1));
            if (block != NULL) {
                block = fn_800A718C(block);
            }
            return (J2DTevBlock*)block;
        } else if (stageNum == 2) {
            J2DTevBlock2* block = (J2DTevBlock2*)fn_80084370(sizeof(J2DTevBlock2));
            if (block != NULL) {
                block = fn_800A80B4(block);
            }
            return block;
        } else if (stageNum <= 4) {
            J2DTevBlock4* block = (J2DTevBlock4*)fn_80084370(sizeof(J2DTevBlock4));
            if (block != NULL) {
                block = fn_800A945C(block);
            }
            return block;
        } else if (stageNum <= 8) {
            J2DTevBlock8* block = (J2DTevBlock8*)fn_80084370(sizeof(J2DTevBlock8));
            if (block != NULL) {
                block = fn_800AAB84(block);
            }
            return block;
        } else {
            J2DTevBlock16* block = (J2DTevBlock16*)fn_80084370(sizeof(J2DTevBlock16));
            if (block != NULL) {
                block = fn_800AC394(block);
            }
            return block;
        }
    } else {
        if (stageNum <= 1) {
            J2DTevBlock1* block = (J2DTevBlock1*)fn_800843BC(sizeof(J2DTevBlock1), -4);
            if (block != NULL) {
                block = fn_800A718C(block);
            }
            return (J2DTevBlock*)block;
        } else if (stageNum == 2) {
            J2DTevBlock2* block = (J2DTevBlock2*)fn_800843BC(sizeof(J2DTevBlock2), -4);
            if (block != NULL) {
                block = fn_800A80B4(block);
            }
            return block;
        } else if (stageNum <= 4) {
            J2DTevBlock4* block = (J2DTevBlock4*)fn_800843BC(sizeof(J2DTevBlock4), -4);
            if (block != NULL) {
                block = fn_800A945C(block);
            }
            return block;
        } else if (stageNum <= 8) {
            J2DTevBlock8* block = (J2DTevBlock8*)fn_800843BC(sizeof(J2DTevBlock8), -4);
            if (block != NULL) {
                block = fn_800AAB84(block);
            }
            return block;
        } else {
            J2DTevBlock16* block = (J2DTevBlock16*)fn_800843BC(sizeof(J2DTevBlock16), -4);
            if (block != NULL) {
                block = fn_800AC394(block);
            }
            return block;
        }
    }
}
#pragma dont_inline reset
#pragma cplusplus reset

#pragma auto_inline reset

extern "C" void fn_800AF584(J2DIndTexCoordScaleInfo* self); /* J2DIndTexCoordScale::J2DIndTexCoordScale() */
extern "C" void fn_800AF59C(J2DIndTexMtxInfo* self);        /* J2DIndTexMtx::J2DIndTexMtx() */
extern "C" void fn_800AF5DC(J2DIndTexOrderInfo* self);      /* J2DIndTexOrder::J2DIndTexOrder() */

void* operator new(u32 size);                /* fn_80084370 */
void* operator new(u32 size, int alignment); /* fn_800843BC */

/* J2DIndBlockFull and J2DIndBlockNull as classes, for J2DMaterial::createIndBlock */
class J2DIndBlockFullObj : public J2DIndBlock {
public:
    J2DIndBlockFullObj() {
        fn_80066FFC(mIndTexOrder, (void*)fn_800AF5DC, 0, sizeof(J2DIndTexOrderInfo), 4);
        fn_80066FFC(mIndTexMtx, (void*)fn_800AF59C, (void*)fn_800AE07C, sizeof(J2DIndTexMtxInfo), 3);
        fn_80066FFC(mIndTexCoordScale, (void*)fn_800AF584, (void*)fn_800AE0B8, sizeof(J2DIndTexCoordScaleInfo), 4);
        unk_0x08();
    }

    /* 0x08 */ virtual void unk_0x08();
    /* 0x34 */ virtual ~J2DIndBlockFullObj();

    /* 0x04 */ u8 mIndTexStageNum;
    /* 0x05 */ J2DIndTexOrderInfo mIndTexOrder[4];
    /* 0x10 */ J2DIndTexMtxInfo mIndTexMtx[3];
    /* 0x64 */ J2DIndTexCoordScaleInfo mIndTexCoordScale[4];
}; // size 0x6C

class J2DIndBlockNullObj : public J2DIndBlock {
public:
    /* 0x08 */ virtual void unk_0x08();
    /* 0x34 */ virtual ~J2DIndBlockNullObj();
}; // size 0x4

/* J2DMaterial::createIndBlock(int, bool) */
extern "C" J2DIndBlock* fn_800AF3AC(s32 type, bool noAlign) {
    if (noAlign) {
        if (type != 0) {
            return new J2DIndBlockFullObj;
        }
        return new J2DIndBlockNullObj;
    } else {
        if (type != 0) {
            return new (-4) J2DIndBlockFullObj;
        }
        return new (-4) J2DIndBlockNullObj;
    }
}

extern "C" void fn_800AF584(J2DIndTexCoordScaleInfo* self) {
    *self = lbl_8053BB08;
}

#pragma cplusplus on
extern "C" void fn_800AF59C(J2DIndTexMtxInfo* self) {
    *self = lbl_80463234;
}

extern "C" const J2DIndTexOrderInfo lbl_8053BAFC; /* j2dDefaultIndTexOrderInfo */
extern "C" void fn_800AF5DC(J2DIndTexOrderInfo* self) {
    *self = lbl_8053BAFC;
}

#pragma cplusplus on
#pragma auto_inline off /* J2DPictureEx and J2DTextBoxEx, separate files, call it */
extern "C" void fn_800AF5F4(J2DMaterial* self, J2DAnmColor* anm) {
    if (anm != NULL || self->mAnmPointer != NULL) {
        if (self->mAnmPointer == NULL) {
            self->mAnmPointer = new J2DMaterialAnmPointer();
        }
        self->mAnmPointer->mAnmColor = anm;
        self->mAnmPointer->mColorIndex = 0xFFFF;
        if (anm != NULL) {
            u16 materialNum = anm->mUpdateMaterialNum;
            u16 index = self->mIndex;
            for (u16 i = 0; i < materialNum; i++) {
                if (index == anm->mUpdateMaterialID[i]) {
                    self->mAnmPointer->mColorIndex = i;
                    return;
                }
            }
        }
    }
}

#pragma cplusplus on
#pragma auto_inline off /* J2DPictureEx and J2DTextBoxEx, separate files, call it */
extern "C" void fn_800AF738(J2DMaterial* self, J2DAnmTextureSRTKey* anm) {
    if (anm != NULL || self->mAnmPointer != NULL) {
        if (self->mAnmPointer == NULL) {
            self->mAnmPointer = new J2DMaterialAnmPointer();
        }
        self->mAnmPointer->mAnmTextureSRTKey = anm;
        for (s32 i = 0; i < 8; i++) {
            self->mAnmPointer->mTextureSRTIndex[i] = 0xFFFF;
        }
        if (anm != NULL) {
            u16 materialNum = anm->getUpdateMaterialNum();
            u16 index = self->mIndex;
            for (u16 i = 0; i < materialNum; i++) {
                if (index == anm->getUpdateMaterialID(i)) {
                    u8 texMtxID = anm->getUpdateTexMtxID(i);
                    self->mAnmPointer->mTextureSRTIndex[texMtxID] = i;
                }
            }
        }
    }
}

#pragma cplusplus on
#pragma auto_inline off /* J2DPictureEx and J2DTextBoxEx, separate files, call it */
extern "C" void fn_800AF8DC(J2DMaterial* self, J2DAnmTexPattern* anm) {
    if (anm != NULL || self->mAnmPointer != NULL) {
        if (self->mAnmPointer == NULL) {
            self->mAnmPointer = new J2DMaterialAnmPointer();
        }
        self->mAnmPointer->mAnmTexPattern = anm;
        for (s32 i = 0; i < 8; i++) {
            self->mAnmPointer->mTexPatternIndex[i] = 0xFFFF;
        }
        if (anm != NULL) {
            u16 materialNum = anm->mUpdateMaterialNum;
            u16 index = self->mIndex;
            J2DAnmTexPatternFullTable* table = anm->mAnmTable;
            for (u16 i = 0; i < materialNum; i++) {
                if (index == anm->mUpdateMaterialID[i]) {
                    self->mAnmPointer->mTexPatternIndex[table[i].mTexNo] = i;
                }
            }
        }
    }
}

#pragma cplusplus on
#pragma auto_inline off /* J2DPictureEx and J2DTextBoxEx, separate files, call it */
extern "C" void fn_800AFA70(J2DMaterial* self, J2DAnmTevRegKey* anm) {
    if (anm != NULL || self->mAnmPointer != NULL) {
        if (self->mAnmPointer == NULL) {
            self->mAnmPointer = new J2DMaterialAnmPointer();
        }
        self->mAnmPointer->mAnmTevRegKey = anm;
        for (s32 i = 0; i < 4; i++) {
            self->mAnmPointer->mCRegIndex[i] = 0xFFFF;
        }
        if (anm != NULL) {
            u16 materialNum = anm->mCRegUpdateMaterialNum;
            u16 index = self->mIndex;
            for (u16 i = 0; i < materialNum; i++) {
                if (index == anm->mCRegUpdateMaterialID[i]) {
                    self->mAnmPointer->mCRegIndex[anm->mAnmCRegKeyTable[i].mRegID] = i;
                }
            }
        }
        for (s32 i = 0; i < 4; i++) {
            self->mAnmPointer->mKRegIndex[i] = 0xFFFF;
        }
        if (anm != NULL) {
            u16 materialNum = anm->mKRegUpdateMaterialNum;
            u16 index = self->mIndex;
            for (u16 i = 0; i < materialNum; i++) {
                if (index == anm->mKRegUpdateMaterialID[i]) {
                    self->mAnmPointer->mKRegIndex[anm->mAnmKRegKeyTable[i].mRegID] = i;
                }
            }
        }
    }
}
#pragma auto_inline reset
#pragma cplusplus reset

#pragma auto_inline reset
#pragma cplusplus reset

#pragma auto_inline reset
#pragma cplusplus reset

#pragma auto_inline reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

void fn_800B00DC(void) {

}

void fn_800B00E0(void) {

}

u32 fn_800B00E4(void) {
    return 'IBLN';
}

extern u8 lbl_8049A058[];
HandlerTable* fn_800B00F0(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049A058;
        if (self != NULL) {
            self->vtable = lbl_80499BA8;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void* fn_800A64CC(const void* base, u32 offset);
u16* fn_800A64FC(const void* base, u32 offset);
void* fn_800B1804(const void* base, u32 offset);
void* fn_800B181C(const void* base, u32 offset);
void* fn_800B1834(const void* base, u32 offset);
void* fn_800B184C(const void* base, u32 offset);
void* fn_800B1864(const void* base, u32 offset);
void* fn_800B187C(const void* base, u32 offset);
void* fn_800B1894(const void* base, u32 offset);
void* fn_800B18AC(const void* base, u32 offset);
void* fn_800B18C4(const void* base, u32 offset);
void* fn_800B18DC(const void* base, u32 offset);
void* fn_800B18F4(const void* base, u32 offset);
void* fn_800B190C(const void* base, u32 offset);
void* fn_800B1924(const void* base, u32 offset);
void* fn_800B193C(const void* base, u32 offset);
J2DMaterialFactory* fn_800B014C(J2DMaterialFactory* __restrict self, const J2DMaterialBlock* __restrict block) {
    self->mMaterialNum = block->mMaterialNum;
    self->mpMaterialInitData = fn_800B193C(block, block->mMaterialInitDataOffset);
    self->mpMaterialID = fn_800A64FC(block, block->mMaterialIDOffset);
    if (block->mIndInitDataOffset != 0 && block->mIndInitDataOffset - block->mNameTableOffset > 4) {
        self->mpIndInitData = fn_800B1924(block, block->mIndInitDataOffset);
    } else {
        self->mpIndInitData = NULL;
    }
    self->mpCullMode = fn_800B190C(block, block->mCullModeOffset);
    self->mpMatColor = fn_800B18F4(block, block->mMatColorOffset);
    self->mpColorChanNum = fn_800A64CC(block, block->mColorChanNumOffset);
    self->mpColorChanInfo = fn_800B18DC(block, block->mColorChanInfoOffset);
    self->mpTexGenNum = fn_800A64CC(block, block->mTexGenNumOffset);
    self->mpTexCoordInfo = fn_800B18C4(block, block->mTexCoordInfoOffset);
    self->mpTexMtxInfo = fn_800B18AC(block, block->mTexMtxInfoOffset);
    self->mpTexNo = fn_800A64FC(block, block->mTexNoOffset);
    self->mpFontNo = fn_800A64FC(block, block->mFontNoOffset);
    self->mpTevOrderInfo = fn_800B1894(block, block->mTevOrderInfoOffset);
    self->mpTevColor = fn_800B187C(block, block->mTevColorOffset);
    self->mpTevKColor = fn_800B18F4(block, block->mTevKColorOffset);
    self->mpTevStageNum = fn_800A64CC(block, block->mTevStageNumOffset);
    self->mpTevStageInfo = fn_800B1864(block, block->mTevStageInfoOffset);
    self->mpTevSwapModeInfo = fn_800B184C(block, block->mTevSwapModeInfoOffset);
    self->mpTevSwapModeTableInfo = fn_800B1834(block, block->mTevSwapModeTableInfoOffset);
    self->mpAlphaCompInfo = fn_800B181C(block, block->mAlphaCompInfoOffset);
    self->mpBlendInfo = fn_800B1804(block, block->mBlendInfoOffset);
    self->mpDither = fn_800A64CC(block, block->mDitherOffset);
    return self;
}

#pragma cplusplus on
extern "C" JUTColor fn_800B0CD8(J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DGXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    JUTColor defaultColor(white);
    u16* materialID = factory->mpMaterialID;
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[materialID[idx]];

    if (initData->mMatColorIdx[no] != 0xFFFF) {
        return JUTColor(factory->mpMatColor[initData->mMatColorIdx[no]]);
    }
    return defaultColor;
}

extern "C" u8 fn_800B0D74(J2DMaterialFactory* factory, s32 idx) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mColorChanNumIdx != 0xFF) {
        return factory->mpColorChanNum[initData->mColorChanNumIdx];
    }
    return 0;
}

extern "C" void fn_800B0DAC(J2DColorChan* colorChan, J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mColorChanIdx[no] != 0xFFFF) {
        colorChan->setColorChanInfo(factory->mpColorChanInfo[initData->mColorChanIdx[no]]);
    } else {
        colorChan->setColorChanInfo(lbl_8053BB20);
    }
}

extern "C" u8 fn_800B0E00(J2DMaterialFactory* factory, s32 idx) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTexGenNumIdx != 0xFF) {
        return factory->mpTexGenNum[initData->mTexGenNumIdx];
    }
    return 0;
}

extern "C" void fn_800B0E38(J2DTexCoord* texCoord, J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTexCoordIdx[no] != 0xFFFF) {
        J2DTexCoord_setTexCoordInfo(texCoord, &factory->mpTexCoordInfo[initData->mTexCoordIdx[no]]);
    } else {
        J2DTexCoord_setTexCoordInfo(texCoord, &lbl_804631F0[0]);
    }
}

extern "C" J2DTexMtx* fn_800B0EAC(J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DTexMtx* texMtx = 0;
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTexMtxIdx[no] != 0xFFFF) {
        texMtx = new J2DTexMtx(factory->mpTexMtxInfo[initData->mTexMtxIdx[no]]);
        fn_800B5CFC(texMtx);
    }
    return texMtx;
}

extern "C" u8 fn_800B0F98(J2DMaterialFactory* factory, s32 idx) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mCullModeIdx != 0xFF) {
        return factory->mpCullMode[initData->mCullModeIdx];
    }
    return 0xFF;
}

extern "C" u16 fn_800B0FD8(J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTexNoIdx[no] != 0xFFFF) {
        return factory->mpTexNo[initData->mTexNoIdx[no]];
    }
    return 0xFFFF;
}

extern "C" u16 fn_800B1020(J2DMaterialFactory* factory, s32 idx) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mFontNoIdx != 0xFFFF) {
        return factory->mpFontNo[initData->mFontNoIdx];
    }
    return 0xFFFF;
}

extern "C" void fn_800B1060(J2DTevOrder* order, J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevOrderIdx[no] != 0xFFFF) {
        const J2DTevOrder* info = &factory->mpTevOrderInfo[initData->mTevOrderIdx[no]];
        order->mTexCoordID = info->mTexCoordID;
        order->mTexMapID = info->mTexMapID;
        order->mColorChannelID = info->mColorChannelID;
    } else {
        const J2DTevOrder* info = &lbl_8053BAF8;
        order->mTexCoordID = info->mTexCoordID;
        order->mTexMapID = info->mTexMapID;
        order->mColorChannelID = info->mColorChannelID;
    }
}

extern "C" J2DGXColorS10 fn_800B10D4(J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];
    J2DGXColorS10 defaultColor = (GXColorS10){0, 0, 0, 0};

    if (initData->mTevColorIdx[no] != 0xFFFF) {
        return J2DGXColorS10(factory->mpTevColor[initData->mTevColorIdx[no]]);
    }
    return defaultColor;
}

extern "C" JUTColor fn_800B116C(J2DMaterialFactory* factory, s32 idx, s32 no) {
    JUTColor defaultColor((J2DGXColor){0xFF, 0xFF, 0xFF, 0xFF});
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevKColorIdx[no] != 0xFFFF) {
        return JUTColor(factory->mpTevKColor[initData->mTevKColorIdx[no]]);
    }
    return defaultColor;
}

extern "C" u8 fn_800B1208(J2DMaterialFactory* factory, s32 idx) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevStageNumIdx != 0xFF) {
        return factory->mpTevStageNum[initData->mTevStageNumIdx];
    }
    return 0xFF;
}

/* J2DMaterialFactory::newTevStage */
extern "C" void fn_800B1240(J2DTevStage* stage, J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevStageIdx[no] != 0xFFFF) {
        fn_800B12A0(stage, &factory->mpTevStageInfo[initData->mTevStageIdx[no]]);
    } else {
        fn_800A6650(stage);
    }
}

extern "C" J2DTevStage* fn_800B12A0(J2DTevStage* self, const J2DTevStageInfo* info) {
    fn_800A66B8(self, info);
    J2DTevStage_setTevSwapModeInfo(self, &lbl_8053BB10);
    return self;
}

extern "C" void fn_800B1300(J2DTevSwapModeTable* table, J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mTevSwapModeTableIdx[no] != 0xFFFF) {
        J2DTevSwapModeTable_setTevSwapModeTableInfo(
            table, &factory->mpTevSwapModeTableInfo[initData->mTevSwapModeTableIdx[no]]);
    } else {
        J2DTevSwapModeTable_setTevSwapModeTableInfo(table, &lbl_8053BB14);
    }
}

extern "C" u8 fn_800B139C(J2DMaterialFactory* factory, s32 idx) {
    if (factory->mpIndInitData != 0 && factory->mpIndInitData[idx].mEnabled == 1) {
        return factory->mpIndInitData[idx].mIndTexStageNum;
    }
    return 0;
}

extern "C" J2DIndTexOrder fn_800B13CC(J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DIndTexOrder defaultOrder;

    if (factory->mpIndInitData != 0 && factory->mpIndInitData[idx].mEnabled == 1) {
        return J2DIndTexOrder(factory->mpIndInitData[idx].mIndTexOrder[no]);
    }
    return defaultOrder;
}

extern "C" J2DIndTexMtx fn_800B1434(J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DIndTexMtx defaultMtx;

    if (factory->mpIndInitData != 0 && factory->mpIndInitData[idx].mEnabled == 1) {
        return J2DIndTexMtx(factory->mpIndInitData[idx].mIndTexMtx[no]);
    }
    return defaultMtx;
}

extern "C" J2DIndTevStage fn_800B1520(const J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DIndTevStage defaultStage;

    if (factory->mpIndInitData != 0 && factory->mpIndInitData[idx].mEnabled == 1) {
        J2DIndTevStage stage(factory->mpIndInitData[idx].mIndTevStage[no]);
        return stage;
    }
    return defaultStage;
}

extern "C" J2DIndTexCoordScale fn_800B166C(J2DMaterialFactory* factory, s32 idx, s32 no) {
    J2DIndTexCoordScale defaultScale;

    if (factory->mpIndInitData != 0 && factory->mpIndInitData[idx].mEnabled == 1) {
        return J2DIndTexCoordScale(factory->mpIndInitData[idx].mIndTexCoordScale[no]);
    }
    return defaultScale;
}

extern "C" J2DAlphaComp fn_800B16D4(J2DMaterialFactory* factory, s32 idx) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mAlphaCompIdx != 0xFFFF) {
        return J2DAlphaComp(factory->mpAlphaCompInfo[initData->mAlphaCompIdx]);
    }
    return J2DAlphaComp();
}

extern "C" J2DBlend fn_800B1750(J2DMaterialFactory* factory, s32 idx) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mBlendIdx != 0xFFFF) {
        return J2DBlend(factory->mpBlendInfo[initData->mBlendIdx]);
    }
    return J2DBlend();
}

/* J2DMaterialFactory::newDither */
extern "C" u8 fn_800B17CC(J2DMaterialFactory* factory, s32 idx) {
    J2DMaterialInitData* initData = &factory->mpMaterialInitData[factory->mpMaterialID[idx]];

    if (initData->mDitherIdx != 0xFF) {
        return factory->mpDither[initData->mDitherIdx];
    }
    return 0;
}

/* JSUConvertOffsetToPtr instances */
extern "C" void* fn_800B1804(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B181C(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B1834(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B184C(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B1864(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B187C(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B1894(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B18AC(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B18C4(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B18DC(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B18F4(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B190C(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B1924(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

extern "C" void* fn_800B193C(const void* base, u32 offset) {
    if (offset == 0) {
        return 0;
    }
    return (u8*)base + offset;
}

#ifndef J2DPICTUREEX_STREAM_DECLS
struct JSURandomInputStream : public JSUInputStream {
    /* 0x18 */ virtual s32 getLength() const;
    /* 0x1C */ virtual s32 getPosition() const;
    /* 0x20 */ virtual s32 seekPos(s32 offset, s32 whence);
};

/* The header of a block in a screen resource */
struct J2DScrnBlockHeader {
    /* 0x0 */ u32 mTag;
    /* 0x4 */ s32 mSize;
}; // size 0x8

/* A J2DPictureEx's data in a screen resource, after its pane block */
struct J2DPictureExInfo {
    /* 0x00 */ u16 unk_0x00;
    /* 0x02 */ u16 mAnmVisibilityIndex;
    /* 0x04 */ u16 mMaterialIndex;
    /* 0x06 */ u16 unk_0x06;
    /* 0x08 */ u16 mVtxColorIndex[4];
    /* 0x10 */ TVec2S16 mTexCoord[4];
    /* 0x20 */ u32 mCornerColor[4];
}; // size 0x30

extern "C" {
void fn_80097064(J2DPictureEx* self); /* J2DPicture::J2DPicture() */
void fn_80097128(void);               /* JGeometry::TVec2<s16>::TVec2 */
s32 fn_80086CC0(JSURandomInputStream* self, void* buffer, s32 length); /* JSURandomInputStream::peek */
s32 fn_80086D7C(JSURandomInputStream* self, s32 offset, s32 whence);   /* JSURandomInputStream::seek */
/* J2DPane::makePaneExStream */
void fn_80096684(struct J2DPane* self, struct J2DPane* parent, JSURandomInputStream* stream);
}
#endif

extern "C" bool fn_800B1954(J2DPictureEx* self, const ResTIMG* img, f32 blend) {
    return self->append(img, 0, blend);
}

extern "C" bool fn_800B1984(J2DPictureEx* self, const char* name, f32 blend) {
    return self->append(name, 0, blend);
}

extern "C" void fn_800B19B4(J2DPictureEx* self, const ResTIMG* img, JUTPalette* palette) {
    if (self->mMaterial->mTexGenNum == 0 && self->append(img, 1.0f) && palette != 0 &&
        self->mMaterial->mTevBlock->getPalette(0) == 0) {
        self->mMaterial->mTevBlock->setPalette(0, palette);
    }
}

extern "C" J2DPictureEx* fn_800B1A60(J2DPictureEx* self, struct J2DPane* parent, JSURandomInputStream* stream, u32 flags,
                                     J2DMaterial* materials) {
    fn_80097064(self);
    *(void***)self = lbl_8049A0A8;
    self->unk_0x19C = 0;
    self->mAnmVtxColor = 0;

    s32 position = stream->getPosition();
    J2DScrnBlockHeader header;
    fn_80086AF8(stream, &header, sizeof(header));
    self->mKind = header.mTag;

    s32 panePosition = stream->getPosition();
    J2DScrnBlockHeader paneHeader;
    fn_80086CC0(stream, &paneHeader, sizeof(paneHeader));
    fn_80096684((struct J2DPane*)self, parent, stream);
    fn_80086D7C(stream, panePosition + paneHeader.mSize, 0);

    J2DPictureExInfo info;
    fn_80066FFC(info.mTexCoord, (void*)fn_80097128, 0, sizeof(TVec2S16), 4);
    fn_80086AF8(stream, &info, sizeof(info));
    self->mAnmVisibilityIndex = info.mAnmVisibilityIndex;
    self->mMaterialIndex = info.mMaterialIndex;
    for (int i = 0; i < 4; i++) {
        self->vtxColorIndex(i) = info.mVtxColorIndex[i];
        self->texCoord(i) = info.mTexCoord[i];
        self->cornerColor(i) = JUTColor(info.mCornerColor[i]);
    }
    fn_80086D7C(stream, position + header.mSize, 0);

    self->mMaterial = 0;
    if (self->mMaterialIndex != 0xFFFF) {
        self->mMaterial = &materials[self->mMaterialIndex];
        materials[self->mMaterialIndex].unk_0x04 = (struct J2DPane*)self;
    }
    self->unk_0x198 = 0;
    self->mAlpha = 0xFF;
    self->unkVirtual_0x58();
    for (int i = 0; i < 4; i++) {
        self->mBlendColorRatio[i] = 1.0f;
        self->mBlendAlphaRatio[i] = 1.0f;
    }
    for (int i = 0; i < 4; i++) {
        self->mBlendColorRatioEx[i] = 1.0f;
        self->mBlendAlphaRatioEx[i] = 1.0f;
    }
    return self;
}
extern "C" J2DPictureEx* fn_800B1CFC(J2DPictureEx* self, s16 flag) {
    if (self != 0) {
        *(void***)self = lbl_8049A0A8;
        if (self->unk_0x198) {
            delete self->mMaterial;
        }
        dtor_8009828C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" bool fn_800B1D8C(J2DPictureEx* self, u8 textureNum) {
    if (!self->mMaterial->mTevBlock->prepareTexture(textureNum)) {
        return false;
    }
    for (u8 i = 0; i < textureNum; i++) {
        J2DTexMtx texMtx(lbl_80463210);
        fn_800A6F6C((J2DTexGenBlock*)&self->mMaterial->mTexGenNum, i, texMtx);
    }
    return true;
}

extern "C" void fn_800B1E84(J2DPictureEx* self, f32 x, f32 y, Mtx* mtx) {
    if (self->mMaterial != 0) {
        fn_800AF174(self->mMaterial);
        fn_8005AD7C();
        fn_8005A464(9, 1);  /* GX_VA_POS, GX_DIRECT */
        fn_8005A464(11, 1); /* GX_VA_CLR0, GX_DIRECT */
        fn_8005A464(13, 1); /* GX_VA_TEX0, GX_DIRECT */
        self->drawFullSet(x, y, self->mBounds.getWidth(), self->mBounds.getHeight(), mtx);
    }
}

#ifndef J2D_DECLS_AT_TOP
/* the GX write gather pipe */
typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    s16 s16;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor1u32(const u32 color) {
    GXWGFifo.u32 = color;
}

static inline void GXTexCoord2s16(const s16 s, const s16 t) {
    GXWGFifo.s16 = s;
    GXWGFifo.s16 = t;
}
#endif

extern "C" {
void fn_800468F8(const Mtx a, const Mtx b, Mtx ab);                /* PSMTXConcat */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac); /* GXSetVtxAttrFmt */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                    /* GXBegin */
}

extern "C" void fn_800B1F50(J2DPictureEx* self, Mtx* mtx) {
    self->drawTexCoord(self->mBounds.i.x, self->mBounds.i.y, self->mTexCoord[0].x, self->mTexCoord[0].y,
                       self->mTexCoord[1].x, self->mTexCoord[1].y, self->mTexCoord[2].x, self->mTexCoord[2].y,
                       self->mTexCoord[3].x, self->mTexCoord[3].y, mtx);
}

extern "C" void fn_800B1FAC(J2DPictureEx* self, f32 x, f32 y, f32 width, f32 height, s16 s0, s16 t0, s16 s1, s16 t1,
                            s16 s2, s16 t2, s16 s3, s16 t3, Mtx* mtx) {
    f32 x1 = x + width;
    f32 y1 = y + height;
    Mtx drawMtx;

    fn_800468F8(*mtx, self->mGlobalMtx, drawMtx);
    if (self->mMaterial == 0 || self->mMaterial->mVisible) {
        fn_8005FDF4(drawMtx, 0);

        JUTColor color0 = *(JUTColor*)&self->mCornerColor[0];
        JUTColor color1 = *(JUTColor*)&self->mCornerColor[1];
        JUTColor color2 = *(JUTColor*)&self->mCornerColor[2];
        JUTColor color3 = *(JUTColor*)&self->mCornerColor[3];
        if (self->mMaterial != 0) {
            if (((J2DColorBlock*)&self->mMaterial->mMatColor)->mColorChan[1].getMatSrc() == 1) {
                if (self->mMaterial->getMaterialAlphaCalc() == 1) {
                    color0.a = color0.a * self->mColorAlpha / 0xFF;
                    color1.a = color1.a * self->mColorAlpha / 0xFF;
                    color2.a = color2.a * self->mColorAlpha / 0xFF;
                    color3.a = color3.a * self->mColorAlpha / 0xFF;
                }
            } else if (self->mInfluencedAlpha) {
                fn_8005D2D8(2, JUTColor(self->mColorAlpha)); /* GX_ALPHA0 */
            }
        }

        f32 z = 0.0f;
        fn_8005ADB4(0, 9, 1, 4, 0);   /* GX_VA_POS, GX_POS_XYZ, GX_F32 */
        fn_8005ADB4(0, 13, 1, 3, 8);  /* GX_VA_TEX0, GX_TEX_ST, GX_S16 */
        fn_8005C24C(0x80, 0, 4);      /* GX_QUADS */
        GXPosition3f32(x, y, z);
        GXColor1u32(color0.toUInt32());
        GXTexCoord2s16(s0, t0);
        GXPosition3f32(x1, y, z);
        GXColor1u32(color1.toUInt32());
        GXTexCoord2s16(s1, t1);
        GXPosition3f32(x1, y1, z);
        GXColor1u32(color3.toUInt32());
        GXTexCoord2s16(s3, t3);
        GXPosition3f32(x, y1, z);
        GXColor1u32(color2.toUInt32());
        GXTexCoord2s16(s2, t2);
        fn_8005ADB4(0, 13, 1, 2, 15); /* GX_VA_TEX0, GX_TEX_ST, GX_U16 */
        fn_8005ADB4(0, 9, 1, 3, 0);   /* GX_VA_POS, GX_POS_XYZ, GX_S16 */
    }
}

extern "C" bool fn_800B2260(J2DPictureEx* self, const ResTIMG* img, JUTPalette* palette, f32 blend) {
    if (self->mMaterial == 0) {
        return false;
    }
    return self->insert(img, palette, self->mMaterial->mTexGenNum, blend);
}

extern "C" bool fn_800B22A8(J2DPictureEx* self, const char* name, JUTPalette* palette, f32 blend) {
    if (self->mMaterial == 0) {
        return false;
    }
    return self->insert(name, palette, self->mMaterial->mTexGenNum, blend);
}

extern "C" void* fn_8009DB08(const char* name);
extern "C" void fn_800B407C(J2DPictureEx* self, u8 textureNum);
/* J2DPictureEx::insertCommon */
extern "C" void fn_800B2508(J2DPictureEx* self, u8 index, f32 blend);
/* J2DPictureEx::isInsert */
extern "C" bool fn_800B283C(const J2DPictureEx* self, u8 index);
/* J2DPictureEx::isRemove */
extern "C" bool fn_800B2C0C(J2DPictureEx* self, u8 index);
/* J2DPictureEx::setTevOrder */
extern "C" void fn_800B38C4(J2DPictureEx* self, u8 textureNum, u8 stageNum, bool hasBlackWhite);
/* J2DPictureEx::setTevStage */
extern "C" void fn_800B3AC0(J2DPictureEx* self, u8 textureNum, u8 stageNum, bool hasBlackWhite);
#ifndef J2D_DECLS_AT_TOP
/* The preset TEV stage settings a J2DPictureEx can use (index into lbl_80463188's tables) */
typedef enum J2DPictureExStage {
    J2DPICTUREEX_STAGE_TEXTURE,               // texture * vertex color
    J2DPICTUREEX_STAGE_INTENSITY,             // the same, for a texture without alpha
    J2DPICTUREEX_STAGE_BLEND_FIRST,           // texture * blend ratio
    J2DPICTUREEX_STAGE_BLEND_NEXT,            // the same, added to the previous stage
    J2DPICTUREEX_STAGE_MODULATE,              // previous stage * vertex color
    J2DPICTUREEX_STAGE_BLACK_WHITE_TEXTURE,   // black to white by the texture
    J2DPICTUREEX_STAGE_BLACK_WHITE_INTENSITY, // the same, for a texture without alpha
    J2DPICTUREEX_STAGE_BLACK_WHITE_BLEND      // black to white by the previous stage
} J2DPictureExStage;

/* TEV inputs and operation of one J2DPictureExStage */
typedef struct J2DPictureExStageArgs {
    /* 0x0 */ u8 a, b, c, d;
} J2DPictureExStageArgs; // size 0x4

typedef struct J2DPictureExStageOp {
    /* 0x0 */ u8 op, bias, scale, clamp, reg;
} J2DPictureExStageOp; // size 0x5
#endif
/* J2DPictureEx::setStage(J2DTevStage*, stage_enum) */
extern "C" void fn_800B3D7C(J2DPictureEx* self, J2DTevStage* stage, J2DPictureExStage type);
/* J2DPictureEx::setTevKColorSel */
extern "C" void fn_800B4520(J2DPictureEx* self, u8 stageNum);
/* J2DPictureEx::setTevKAlphaSel */
extern "C" void fn_800B45D0(J2DPictureEx* self, u8 stageNum);
/* J2DPictureEx::shiftSetBlendRatio */
extern "C" void fn_800B4680(J2DPictureEx* self, u8 index, f32 blend, bool isColor, bool insert);

/* J2DPictureEx::append(JUTTexture*, f32) */
extern "C" bool fn_800B22F0(J2DPictureEx* self, JUTTexture* texture, f32 blend) {
    if (self->mMaterial == 0) {
        return false;
    }
    return self->insert(texture, self->mMaterial->mTexGenNum, blend);
}

/* J2DPictureEx::insert(const ResTIMG*, JUTPalette*, u8, f32) */
extern "C" bool fn_800B2338(J2DPictureEx* self, const ResTIMG* img, JUTPalette* palette, u8 index, f32 blend) {
    if (img == 0) {
        return false;
    }
    if (!fn_800B283C(self, index)) {
        return false;
    }
    fn_800B2508(self, index, blend);
    self->mMaterial->mTevBlock->insertTexture(index, img, palette);
    return true;
}

/* J2DPictureEx::insert(const char*, JUTPalette*, u8, f32) */
extern "C" bool fn_800B23EC(J2DPictureEx* self, const char* name, JUTPalette* palette, u8 index, f32 blend) {
    return self->insert((const ResTIMG*)fn_8009DB08(name), palette, index, blend);
}

/* J2DPictureEx::insert(JUTTexture*, u8, f32) */
extern "C" bool fn_800B2464(J2DPictureEx* self, JUTTexture* texture, u8 index, f32 blend) {
    if (texture == 0) {
        return false;
    }
    if (!fn_800B283C(self, index)) {
        return false;
    }
    fn_800B2508(self, index, blend);
    self->mMaterial->mTevBlock->insertTexture(index, texture);
    return true;
}

s32 fn_800B283C(void *arg0, u8 arg1) {
    s32 temp_r0;
    u8 temp_r3_2;
    void **temp_r3;
    void **temp_r3_3;
    void *temp_r5;

    temp_r5 = M2C_FIELD(arg0, void **, 0x168);
    if (temp_r5 == NULL) {
        return 0;
    }
    temp_r3 = M2C_FIELD(temp_r5, void ***, 0x70);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r0 = M2C_FIELD(temp_r5, s32 *, 0x28);
    if (((u8) temp_r0 >= 8U) || (arg1 >= 8U) || (arg1 > (u8) temp_r0)) {
        return 0;
    }
    temp_r3_2 = M2C_FIELD(*temp_r3, u8 (**)(), 0x18)();
    if ((temp_r3_2 <= 2U) && ((u8) temp_r0 != 0)) {
        return 0;
    }
    temp_r3_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x168), void ***, 0x70);
    if ((temp_r3_2 == M2C_FIELD(*temp_r3_3, u8 (**)(void **), 0x58)(temp_r3_3)) && ((u8) temp_r0 != 0)) {
        return 0;
    }
    return 1;
}

extern "C" bool fn_800B2934(J2DPictureEx* self, u8 index) {
    if (!fn_800B2C0C(self, index)) {
        return false;
    }
    s32 texGenNum = (u8)self->mMaterial->mTexGenNum;
    u8 stageNum = self->mMaterial->mTevBlock->getTevStageNum();
    bool hasBlackWhite = stageNum != texGenNum + 1;
    fn_800B4680(self, index, 0.0f, true, false);
    fn_800B4680(self, index, 0.0f, false, false);
    self->mMaterial->mTexGenNum = (u8)(texGenNum - 1);
    self->mMaterial->mTevBlock->removeTexture(index);
    if ((u8)(texGenNum - 1) != 1) {
        stageNum = (u8)(texGenNum - 1) + (hasBlackWhite ? 2 : 1);
    } else {
        stageNum = hasBlackWhite ? 2 : 1;
    }
    self->mMaterial->mTevBlock->setTevStageNum(stageNum);
    fn_800B38C4(self, texGenNum - 1, stageNum, hasBlackWhite);
    fn_800B3AC0(self, texGenNum - 1, stageNum, hasBlackWhite);
    fn_800B407C(self, texGenNum - 1);
    fn_800B4520(self, texGenNum - 1);
    fn_800B45D0(self, texGenNum - 1);
    return true;
}

extern "C" bool fn_800B2AE0(J2DPictureEx* self) {
    if (self->mMaterial == 0) {
        return false;
    }
    if (self->mMaterial->mTevBlock == 0) {
        return false;
    }
    u8 texGenNum = self->mMaterial->mTexGenNum;
    return self->remove(texGenNum - 1);
}

extern "C" bool fn_800B2B44(J2DPictureEx* self, JUTTexture* texture) {
    if (self->mMaterial == 0) {
        return false;
    }
    if (self->mMaterial->mTevBlock == 0) {
        return false;
    }
    u8 texGenNum = self->mMaterial->mTexGenNum;
    u8 i;
    for (i = 0; i < texGenNum; i++) {
        if (self->mMaterial->mTevBlock->getTexture(i) == texture) {
            break;
        }
    }
    return self->remove(i);
}

extern "C" bool fn_800B2C0C(J2DPictureEx* self, u8 index) {
    if (self->mMaterial == 0) {
        return false;
    }
    if (self->mMaterial->mTevBlock == 0) {
        return false;
    }
    u8 texGenNum = self->mMaterial->mTexGenNum;
    if (texGenNum <= index || texGenNum == 1) {
        return false;
    }
    return true;
}

#pragma cplusplus on
extern "C" void fn_800B2C60(J2DPictureEx* self, f32 x, f32 y, u8 index, bool mirrorX, bool mirrorY, bool rotate90) {
    J2DMaterial* material = self->mMaterial;
    if (material != NULL && material->mTevBlock != NULL && self->mVisible && index < material->mTexGenNum) {
        JUTTexture* texture = material->mTevBlock->getTexture(index);
        if (texture != NULL) {
            self->draw(x, y, texture->getWidth(), texture->getHeight(), mirrorX, mirrorY, rotate90);
        }
    }
}

extern "C" void fn_800B332C(J2DPictureEx* self, f32 x, f32 y, f32 width, f32 height, f32 s, f32 t) {
    if (self->mMaterial != NULL && self->mMaterial->mTevBlock != NULL && self->mVisible) {
        JUTTexture* texture = self->mMaterial->mTevBlock->getTexture(0);
        if (texture != NULL) {
            self->drawOut(TBox2(x, y, x + width, y + height),
                          TBox2(s, t, s + texture->getWidth(), t + texture->getHeight()));
        }
    }
}

#pragma cplusplus reset

extern "C" void fn_800B387C(J2DPictureEx* self, s32 texMapID, u8 index) {
    if (self->mMaterial != 0 && self->mMaterial->mTevBlock != 0) {
        self->mMaterial->mTevBlock->loadTexture(texMapID, index);
    }
}

extern "C" void fn_800B38C4(J2DPictureEx* self, u8 textureNum, u8 stageNum, bool hasBlackWhite) {
    /* high byte: texture coordinate and map, low byte: color channel */
    u16 tevOrder[10];

    if (textureNum == 1) {
        if (!hasBlackWhite) {
            tevOrder[0] = 0x0004;
        } else {
            tevOrder[0] = 0x00FF;
            tevOrder[1] = 0xFF04;
        }
    } else {
        for (u8 i = 0; i < textureNum; i++) {
            tevOrder[i] = (i << 8) | 0xFF;
        }
        if (!hasBlackWhite) {
            tevOrder[textureNum] = 0xFF04;
        } else {
            tevOrder[textureNum] = 0xFFFF;
            tevOrder[textureNum + 1] = 0xFF04;
        }
    }
    for (u8 i = 0; i < stageNum; i++) {
        J2DTevOrder order;
        order.mTexCoordID = tevOrder[i] >> 8;
        order.mTexMapID = tevOrder[i] >> 8;
        order.mColorChannelID = tevOrder[i];
        self->mMaterial->mTevBlock->setTevOrder(i, order);
    }
}

extern "C" void fn_800B3AC0(J2DPictureEx* self, u8 textureNum, u8 stageNum, bool hasBlackWhite) {
    J2DTevStage* stage;

    if (textureNum == 1) {
        stage = self->mMaterial->getTevBlock()->getTevStage(0);
        JUTTexture* texture = self->mMaterial->getTevBlock()->getTexture(0);
        bool isOpaqueIntensity = false;
        if (texture != NULL && texture->getTexInfo() != NULL &&
            (texture->getFormat() == 0 || texture->getFormat() == 1) && texture->getTransparency() == 0) {
            isOpaqueIntensity = true;
        }

        if (!hasBlackWhite) {
            fn_800B3D7C(self, stage, isOpaqueIntensity ? J2DPICTUREEX_STAGE_INTENSITY : J2DPICTUREEX_STAGE_TEXTURE);
        } else {
            fn_800B3D7C(self, stage,
                        isOpaqueIntensity ? J2DPICTUREEX_STAGE_BLACK_WHITE_INTENSITY
                                          : J2DPICTUREEX_STAGE_BLACK_WHITE_TEXTURE);
            stage = self->mMaterial->getTevBlock()->getTevStage(1);
            fn_800B3D7C(self, stage, J2DPICTUREEX_STAGE_MODULATE);
        }
    } else if (!hasBlackWhite) {
        stage = self->mMaterial->getTevBlock()->getTevStage(0);
        fn_800B3D7C(self, stage, J2DPICTUREEX_STAGE_BLEND_FIRST);
        for (u8 i = 1; i < textureNum; i++) {
            stage = self->mMaterial->getTevBlock()->getTevStage(i);
            fn_800B3D7C(self, stage, J2DPICTUREEX_STAGE_BLEND_NEXT);
        }
        stage = self->mMaterial->getTevBlock()->getTevStage(textureNum);
        fn_800B3D7C(self, stage, J2DPICTUREEX_STAGE_MODULATE);
    } else {
        stage = self->mMaterial->getTevBlock()->getTevStage(0);
        fn_800B3D7C(self, stage, J2DPICTUREEX_STAGE_BLEND_FIRST);
        for (u8 i = 1; i < textureNum; i++) {
            stage = self->mMaterial->getTevBlock()->getTevStage(i);
            fn_800B3D7C(self, stage, J2DPICTUREEX_STAGE_BLEND_NEXT);
        }
        stage = self->mMaterial->getTevBlock()->getTevStage(textureNum);
        fn_800B3D7C(self, stage, J2DPICTUREEX_STAGE_BLACK_WHITE_BLEND);
        stage = self->mMaterial->getTevBlock()->getTevStage((u8)(textureNum + 1));
        fn_800B3D7C(self, stage, J2DPICTUREEX_STAGE_MODULATE);
    }
}

extern "C" void fn_800B3D7C(J2DPictureEx* self, J2DTevStage* stage, J2DPictureExStage type) {
    J2DPictureExStageArgs colorArgs[8] = {
        {15, 8, 10, 15}, {15, 8, 10, 15}, {15, 8, 14, 15}, {15, 8, 14, 0},
        {15, 10, 0, 15}, {2, 4, 8, 15},   {2, 4, 8, 15},   {2, 4, 0, 15},
    };
    J2DPictureExStageArgs alphaArgs[8] = {
        {7, 4, 5, 7}, {5, 7, 7, 7}, {7, 4, 6, 7}, {7, 4, 6, 0},
        {7, 5, 0, 7}, {1, 2, 4, 7}, {7, 7, 7, 2}, {1, 2, 0, 7},
    };
    J2DPictureExStageOp ops[8] = {
        {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 0, 0},
    };

    stage->setTevColorAB(colorArgs[type].a, colorArgs[type].b);
    stage->setTevColorCD(colorArgs[type].c, colorArgs[type].d);
    stage->setTevColorOp(ops[type].op, ops[type].bias, ops[type].scale, ops[type].clamp, ops[type].reg);
    stage->setAlphaABCD(alphaArgs[type].a, alphaArgs[type].b, alphaArgs[type].c, alphaArgs[type].d);
    stage->setTevAlphaOp(ops[type].op, ops[type].bias, ops[type].scale, ops[type].clamp, ops[type].reg);
}

extern "C" void fn_800B4520(J2DPictureEx* self, u8 stageNum) {
    for (u8 i = 0; i < stageNum; i++) {
        if (i < 4) {
            self->mMaterial->mTevBlock->setTevKColorSel(i, 0x1F - i * 4);
        } else {
            self->mMaterial->mTevBlock->setTevKColorSel(i, 0x1E - (i - 4) * 4);
        }
    }
}

extern "C" void fn_800B45D0(J2DPictureEx* self, u8 stageNum) {
    for (u8 i = 0; i < stageNum; i++) {
        if (i < 4) {
            self->mMaterial->mTevBlock->setTevKAlphaSel(i, 0x1D - i * 4);
        } else {
            self->mMaterial->mTevBlock->setTevKAlphaSel(i, 0x1C - (i - 4) * 4);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_800B4680(J2DPictureEx* self, u8 index, f32 blend, bool isColor, bool insert) {
    f32* ratio = isColor ? self->mBlendColorRatio : self->mBlendAlphaRatio;
    f32* ratioEx = isColor ? self->mBlendColorRatioEx : self->mBlendAlphaRatioEx;

    if (insert) {
        for (int i = 7; i > index; i--) {
            if (i > 4) {
                ratioEx[i - 4] = ratioEx[i - 5];
            } else if (i == 4) {
                ratioEx[0] = ratio[3];
            } else {
                ratio[i] = ratio[i - 1];
            }
        }
        if (index >= 4) {
            ratioEx[index - 4] = blend;
        } else {
            ratio[index] = blend;
        }
    } else {
        for (int i = index + 1; i < 8; i++) {
            if (i > 4) {
                ratioEx[i - 5] = ratioEx[i - 4];
            } else if (i == 4) {
                ratio[3] = ratioEx[0];
            } else {
                ratio[i - 1] = ratio[i];
            }
        }
    }
}
#pragma cplusplus reset

/* J2DPictureEx::setBlendColorRatio */
extern "C" void fn_800B4798(J2DPictureEx* self, f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 ratio4, f32 ratio5,
                            f32 ratio6, f32 ratio7) {
    if (self->mMaterial != 0) {
        self->mBlendColorRatio[0] = ratio0;
        self->mBlendColorRatio[1] = ratio1;
        self->mBlendColorRatio[2] = ratio2;
        self->mBlendColorRatio[3] = ratio3;
        self->mBlendColorRatioEx[0] = ratio4;
        self->mBlendColorRatioEx[1] = ratio5;
        self->mBlendColorRatioEx[2] = ratio6;
        self->mBlendColorRatioEx[3] = ratio7;
        fn_800B407C(self, self->mMaterial->mTexGenNum);
    }
}

/* J2DPictureEx::setBlendAlphaRatio */
extern "C" void fn_800B47F0(J2DPictureEx* self, f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 ratio4, f32 ratio5,
                            f32 ratio6, f32 ratio7) {
    if (self->mMaterial != 0) {
        self->mBlendAlphaRatio[0] = ratio0;
        self->mBlendAlphaRatio[1] = ratio1;
        self->mBlendAlphaRatio[2] = ratio2;
        self->mBlendAlphaRatio[3] = ratio3;
        self->mBlendAlphaRatioEx[0] = ratio4;
        self->mBlendAlphaRatioEx[1] = ratio5;
        self->mBlendAlphaRatioEx[2] = ratio6;
        self->mBlendAlphaRatioEx[3] = ratio7;
        fn_800B407C(self, self->mMaterial->mTexGenNum);
    }
}

extern "C" const ResTIMG* fn_800B4848(J2DPictureEx* self, const ResTIMG* img, u8 index) {
    if (self->mMaterial == 0 || img == 0) {
        return 0;
    }

    u32 texGenNum = self->mMaterial->getTexGenNum();
    if (index > texGenNum) {
        return 0;
    }

    u8 stageNum = self->mMaterial->getTevBlock()->getMaxStage();
    if (index >= (stageNum <= 8 ? stageNum : (u8)8)) {
        return 0;
    }

    if (index < texGenNum) {
        const ResTIMG* oldImg = self->getTexture(index)->getTexInfo();
        u8 tlutName = 0;

        if (img->indexTexture != 0) {
            tlutName = self->getUsableTlut(index);
        }
        fn_800923D8(self->getTexture(index), img, tlutName);
        return oldImg;
    }
    self->append(img, 1.0f);
    return 0;
}

/* J2DPictureEx::changeTexture(const char*, u8) */
extern "C" const ResTIMG* fn_800B4988(J2DPictureEx* self, const char* name, u8 index) {
    return self->changeTexture((const ResTIMG*)fn_8009DB08(name), index);
}

extern "C" void fn_800925B8(JUTTexture* self, const ResTIMG* img, JUTPalette* palette, s32 tlutName); /* JUTTexture::storeTIMG */
extern "C" s32 fn_8009A69C(J2DPictureEx* self, const ResTIMG* img, u8 index);
extern "C" const ResTIMG* fn_800B49E0(J2DPictureEx* self, const ResTIMG* img, u8 index, JUTPalette* palette) {
    if (self->mMaterial == 0 || img == 0) {
        return 0;
    }

    u32 texGenNum = self->mMaterial->getTexGenNum();
    if (index > texGenNum) {
        return 0;
    }

    u8 stageNum = self->mMaterial->getTevBlock()->getMaxStage();
    if (index >= (stageNum <= 8 ? stageNum : (u8)8)) {
        return 0;
    }

    if (index < texGenNum) {
        const ResTIMG* oldImg = self->getTexture(index)->getTexInfo();
        s32 tlutName = 0;

        if (img->indexTexture != 0) {
            u8 tlutID = self->getUsableTlut(index);
            tlutName = fn_8009A69C(self, img, tlutID);
        }
        fn_800925B8(self->getTexture(index), img, palette, tlutName);
        return oldImg;
    }
    self->append(img, palette, 1.0f);
    return 0;
}

/* J2DPictureEx::changeTexture(const char*, u8, JUTPalette*) */
extern "C" const ResTIMG* fn_800B4B40(J2DPictureEx* self, const char* name, u8 index, JUTPalette* palette) {
    return self->changeTexture((const ResTIMG*)fn_8009DB08(name), index, palette);
}

extern "C" JUTTexture* fn_800B4BA8(const J2DPictureEx* self, u8 index) {
    if (self->mMaterial == 0) {
        return 0;
    }
    if (self->mMaterial->mTevBlock == 0) {
        return 0;
    }
    return self->mMaterial->mTevBlock->getTexture(index);
}

extern "C" u8 fn_800B4C00(const J2DPictureEx* self) {
    if (self->mMaterial == 0) {
        return 0;
    }
    return self->mMaterial->mTexGenNum;
}

/* J2DPictureEx::getBlackWhite */
extern "C" bool fn_800B5184(const J2DPictureEx* self, JUTColor* black, JUTColor* white);

/* J2DPictureEx::setBlack */
extern "C" bool fn_800B4C20(J2DPictureEx* self, JUTColor black) {
    JUTColor oldBlack;
    JUTColor white;

    if (!fn_800B5184(self, &oldBlack, &white)) {
        return false;
    }
    return self->setBlackWhite(black, white);
}

/* J2DPictureEx::setWhite */
extern "C" bool fn_800B4CA8(J2DPictureEx* self, JUTColor white) {
    JUTColor black;
    JUTColor oldWhite;

    if (!fn_800B5184(self, &black, &oldWhite)) {
        return false;
    }
    return self->setBlackWhite(black, white);
}

#pragma cplusplus on
#pragma auto_inline off
extern "C" bool fn_800B5184(const J2DPictureEx* self, JUTColor* black, JUTColor* white) {
    if (self->mMaterial == 0) {
        return false;
    }
    if (self->mMaterial->getTevBlock() == 0) {
        return false;
    }

    u8 texGenNum = self->mMaterial->getTexGenNum();
    u8 tevStageNum = self->mMaterial->getTevBlock()->getTevStageNum();
    bool isBlackWhite;
    if (texGenNum == 1) {
        isBlackWhite = tevStageNum != 1;
    } else {
        isBlackWhite = tevStageNum != texGenNum + 1;
    }

    *black = JUTColor(0);
    *white = JUTColor(0xFFFFFFFF);
    if (isBlackWhite) {
        J2DGXColorS10 color0 = *self->mMaterial->getTevBlock()->getTevColor(0);
        J2DGXColorS10 color1 = *self->mMaterial->getTevBlock()->getTevColor(1);

        *black = JUTColor(color0.r, color0.g, color0.b, color0.a);
        *white = JUTColor(color1.r, color1.g, color1.b, color1.a);
    }
    return true;
}
#pragma auto_inline reset
#pragma cplusplus reset

/* J2DPictureEx::isSetBlackWhite */
extern "C" bool fn_800B5348(const J2DPictureEx* self, JUTColor black, JUTColor white) {
    if (black.toUInt32() == 0 && white.toUInt32() == 0xFFFFFFFF) {
        return true;
    }
    u8 texGenNum = self->mMaterial->mTexGenNum;
    u8 tevStageNum = self->mMaterial->mTevBlock->getTevStageNum();
    u8 maxStage = self->mMaterial->mTevBlock->getMaxStage();
    if (maxStage == 16) {
        return true;
    }
    if (maxStage == 1) {
        return false;
    }
    u8 stageNum = texGenNum == 1 ? 2 : texGenNum + 2;
    return stageNum <= maxStage;
}

/* J2DPictureEx::getBlack */
extern "C" JUTColor fn_800B5424(const J2DPictureEx* self) {
    JUTColor black;
    JUTColor white;

    if (!fn_800B5184(self, &black, &white)) {
        return JUTColor(0);
    }
    return black;
}

/* J2DPictureEx::getWhite */
extern "C" JUTColor fn_800B5484(const J2DPictureEx* self) {
    JUTColor black;
    JUTColor white;

    if (!fn_800B5184(self, &black, &white)) {
        return JUTColor(0xFFFFFFFF);
    }
    return white;
}

/* J2DPictureEx::setAlpha */
extern "C" void fn_800B54E4(J2DPictureEx* self, u8 alpha) {
    self->mAlpha = alpha;
    if (self->mMaterial != 0) {
        J2DGXColor* color = &self->mMaterial->mMatColor;
        if (color != 0) {
            color->a = alpha;
        }
    }
}

/* J2DPane::setCullBack(GXCullMode) */
extern "C" void fn_80096578(struct J2DPane* self, GXCullMode cullMode);

/* J2DPictureEx::setCullBack(GXCullMode) */
extern "C" void fn_800B5504(J2DPictureEx* self, GXCullMode cullMode) {
    self->mCullMode = cullMode;
    if (self->mMaterial != 0) {
        self->mMaterial->mCullMode = cullMode;
    }
    fn_80096578((J2DPane*)self, cullMode);
}

extern "C" void fn_800B5538(J2DPictureEx* self) {
    if (self->mMaterial != 0) {
        self->mAlpha = self->mMaterial->mMatColor.a;
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_800B5550(J2DPictureEx* self, const ResTIMG* img) {
    if (self->mMaterial != 0 && self->mMaterial->mTevBlock != 0) {
        for (u32 i = 0; i < 8; i++) {
            JUTTexture* texture = self->mMaterial->mTevBlock->getTexture(i);
            if (texture != 0 && texture->mTexInfo == img) {
                return true;
            }
        }
    }
    return fn_80096328(self, img);
}
#pragma cplusplus reset

void fn_800B55F8(J2DPictureEx* self, J2DAnmColor* anm) {
    if (self->mMaterial != NULL) {
        fn_800AF5F4(self->mMaterial, anm);
    }
}

#pragma cplusplus on
typedef struct J2DAnmTevRegKey J2DAnmTevRegKey;

/* J2DMaterial::setAnimation(J2DAnmTextureSRTKey*) */
extern "C" void fn_800AF738(J2DMaterial* self, J2DAnmTextureSRTKey* anm);
/* J2DMaterial::setAnimation(J2DAnmTexPattern*) */
extern "C" void fn_800AF8DC(J2DMaterial* self, J2DAnmTexPattern* anm);
/* J2DMaterial::setAnimation(J2DAnmTevRegKey*) */
extern "C" void fn_800AFA70(J2DMaterial* self, J2DAnmTevRegKey* anm);

typedef struct J2DAnmTransform J2DAnmTransform;
/* J2DAnmVisibilityFull::getVisibility */
extern "C" void fn_800B95C0(const J2DAnmVisibilityFull* self, u16 index, u8* visible);
/* J2DPane::animationPane */
extern "C" const J2DAnmTransform* fn_80096E40(J2DTextBoxEx* self, const J2DAnmTransform* transform);

/* J2DPictureEx::setAnimation(J2DAnmTextureSRTKey*) */
extern "C" void fn_800B5624(J2DPictureEx* self, J2DAnmTextureSRTKey* anm) {
    if (self->mMaterial != 0) {
        fn_800AF738(self->mMaterial, anm);
    }
}

/* J2DPictureEx::setAnimation(J2DAnmTexPattern*) */
extern "C" void fn_800B5650(J2DPictureEx* self, J2DAnmTexPattern* anm) {
    if (self->mMaterial != 0) {
        fn_800AF8DC(self->mMaterial, anm);
    }
}

/* J2DPictureEx::setAnimation(J2DAnmTevRegKey*) */
extern "C" void fn_800B567C(J2DPictureEx* self, J2DAnmTevRegKey* anm) {
    if (self->mMaterial != 0) {
        fn_800AFA70(self->mMaterial, anm);
    }
}
#pragma cplusplus reset

/* J2DPictureEx::setAnimation(J2DAnmVisibilityFull*) */
void fn_800B56A8(J2DPictureEx* self, J2DAnmVisibilityFull* anm) {
    self->unk_0x19C = anm;
}

#pragma cplusplus on
extern "C" void fn_800B56B0(J2DPictureEx* self, const J2DAnmVtxColor* anm) {
    self->mAnmVtxColor = anm;
    self->mAnmVtxColorFlag = 0;
    if (anm != 0) {
        u32 tableNum = anm->getAnmTableNum(0);
        for (u8 i = 0; i < 4; i++) {
            if (self->mVtxColorIndex[i] != 0xFFFF) {
                for (u16 j = 0; j < tableNum; j++) {
                    J2DAnmVtxColorIndexData* data = &anm->mVtxColorIndexData[0][j];
                    u16* indices = &anm->mVtxColorIndexPointer[0][data->mOffset];
                    for (u16 k = 0; k < data->mNum; k++) {
                        if (self->mVtxColorIndex[i] == indices[k]) {
                            self->mAnmVtxColor = anm;
                            self->mAnmVtxColorFlag |= 1 << i;
                            goto next;
                        }
                    }
                }
            }
        next:;
        }
    }
    if (self->mAnmVtxColorFlag == 0) {
        self->mAnmVtxColor = 0;
    }
}

#pragma cplusplus on
extern "C" const J2DAnmTransform* fn_800B5790(J2DPictureEx* self, const J2DAnmTransform* transform) {
    if (self->unk_0x19C != 0 && self->mAnmVisibilityIndex != 0xFFFF) {
        u8 visible;
        fn_800B95C0(self->unk_0x19C, self->mAnmVisibilityIndex, &visible);
        if (visible) {
            self->mVisible = true;
        } else {
            self->mVisible = false;
        }
    }
    if (self->mAnmVtxColor != 0) {
        u32 tableNum = self->mAnmVtxColor->getAnmTableNum(0);
        for (u8 i = 0; i < 4; i++) {
            if (self->mAnmVtxColorFlag & (1 << i)) {
                for (u16 j = 0; j < tableNum; j++) {
                    J2DAnmVtxColorIndexData* data = &self->mAnmVtxColor->mVtxColorIndexData[0][j];
                    u16* indices = &self->mAnmVtxColor->mVtxColorIndexPointer[0][data->mOffset];
                    for (u16 k = 0; k < data->mNum; k++) {
                        if (self->mVtxColorIndex[i] == indices[k]) {
                            self->mAnmVtxColor->getColor(0, j, &self->mCornerColor[i]);
                            goto next;
                        }
                    }
                }
            }
        next:;
        }
    }
    return fn_80096E40((J2DTextBoxEx*)self, transform);
}
#pragma cplusplus reset

#pragma use_lmw_stmw on
extern "C" u8 fn_800B58F4(J2DPictureEx* self, u8 index) {
    u32 texGenNum = self->mMaterial->mTexGenNum;
    u8 usedTluts = 0;

    for (u8 i = 0; i < texGenNum; i++) {
        JUTTexture* texture = self->mMaterial->mTevBlock->getTexture(i);
        if (i != index && texture != 0) {
            const ResTIMG* img = texture->mTexInfo;
            if (img != 0 && img->indexTexture != 0) {
                s32 base = 0;
                s32 tlutName = texture->mTlutName;
                if (tlutName >= 0x10) {
                    base = 0x10;
                }
                u8 tlut = tlutName - base;
                if (tlut < 8) {
                    usedTluts |= 1 << tlut;
                }
            }
        }
    }
    for (u8 i = 0; i < 8; i++) {
        if ((usedTluts & (1 << i)) == 0) {
            return i;
        }
    }
    return 0;
}
#pragma use_lmw_stmw reset

extern "C" J2DMaterial* fn_800B59F8(J2DPictureEx* self) {
    return self->mMaterial;
}

extern "C" bool fn_800B5AC0(J2DPictureEx* self, const ResTIMG* img, f32 blend) {
    return self->insert(img, 0, blend);
}

extern "C" bool fn_800B5AF0(J2DPictureEx* self, const char* name, u8 index, f32 blend) {
    return self->insert(name, 0, index, blend);
}

extern "C" bool fn_800B5B24(J2DPictureEx* self, const ResTIMG* img, u8 index, f32 blend) {
    return self->insert(img, 0, index, blend);
}

extern "C" void fn_800B5B58(J2DPictureEx* self, f32 x, f32 y, bool mirrorX, bool mirrorY, bool rotate90) {
    self->draw(x, y, 0, mirrorX, mirrorY, rotate90);
}

/* J2DPicture::prepend(JUTTexture*, f32) */
extern "C" bool fn_800B5A00(J2DPictureEx* self, JUTTexture* texture, f32 blend) {
    return self->insert(texture, 0, blend);
}

/* J2DPicture::prepend(const char*, JUTPalette*, f32) */
extern "C" bool fn_800B5A30(J2DPictureEx* self, const char* name, JUTPalette* palette, f32 blend) {
    return self->insert(name, palette, 0, blend);
}

/* J2DPicture::prepend(const char*, f32) */
extern "C" bool fn_800B5A60(J2DPictureEx* self, const char* name, f32 blend) {
    return self->insert(name, 0, blend);
}

/* J2DPicture::prepend(const ResTIMG*, JUTPalette*, f32) */
extern "C" bool fn_800B5A90(J2DPictureEx* self, const ResTIMG* img, JUTPalette* palette, f32 blend) {
    return self->insert(img, palette, 0, blend);
}

/* J2DPane::setAnimation(J2DAnmTransform*) */
extern "C" void fn_80096B7C(struct J2DPane* self, struct J2DAnmTransform* anm);
/* J2DPane::setAnimation(J2DAnmBase*) */
extern "C" void fn_80096A94(struct J2DPane* self, J2DAnmBase* anm);

/* J2DPicture::drawOut */
extern "C" void fn_800B5B98(J2DPictureEx* self, f32 x, f32 y, f32 width, f32 height, f32 texX, f32 texY, f32 texWidth, f32 texHeight) {
    self->drawOut(TBox2(x, y, x + width, y + height), TBox2(texX, texY, texX + texWidth, texY + texHeight));
}

/* J2DPicture::load(index) */
extern "C" void fn_800B5BFC(J2DPictureEx* self, u8 index) {
    self->load(index, index);
}

/* J2DPane::setCullBack(bool) */
extern "C" void fn_800B5C30(J2DPictureEx* self, u8 cullBack) {
    GXCullMode mode = GX_CULL_NONE;
    if (cullBack) {
        mode = GX_CULL_BACK;
    }
    self->setCullBack(mode);
}

/* J2DPictureEx::isUsed(const ResFONT*) */
extern "C" bool fn_800B5C6C(J2DPictureEx* self, const ResFONT* font) {
    return fn_800963B0((J2DTextBoxEx*)self, font);
}

/* J2DPictureEx::setAnimation(J2DAnmTransform*) */
extern "C" void fn_800B5C8C(J2DPictureEx* self, struct J2DAnmTransform* anm) {
    fn_80096B7C((J2DPane*)self, anm);
}

/* J2DPictureEx::setAnimation(J2DAnmBase*) */
extern "C" void fn_800B5CAC(J2DPictureEx* self, J2DAnmBase* anm) {
    fn_80096A94((J2DPane*)self, anm);
}

extern "C" void fn_800B5CCC(J2DTexMtx* self, u32 index) {
    fn_8005FEC8(self->mTexMtx, index * 3 + 0x1E, self->mTexMtxType);
}

extern "C" void fn_800B5CFC(J2DTexMtx* self) {
    if (self->mTexMtxDCC == 0) {
        fn_800B5D64(self, &self->mTexSRT, self->mCenter, self->mTexMtx);
    } else if (self->mTexMtxDCC == 1) {
        fn_800B5EF4(self, &self->mTexSRT, self->mTexMtx);
    }
}

extern "C" void fn_800B5D64(J2DTexMtx* self, const J2DTextureSRTInfo* info, J2DVec center, f32 mtx[3][4]) {
    f32 angle = 3.1415927f * info->mRotationDeg / 180.0f;

    mtx[0][0] = info->mScaleX * cosf(angle);
    mtx[0][1] = -info->mScaleX * sinf(angle);
    mtx[0][2] = 0.0f;
    mtx[0][3] = -info->mScaleX * cosf(angle) * center.x + info->mScaleX * sinf(angle) * center.y + center.x + info->mTranslationX;

    mtx[1][0] = info->mScaleY * sinf(angle);
    mtx[1][1] = info->mScaleY * cosf(angle);
    mtx[1][2] = 0.0f;
    mtx[1][3] = -info->mScaleY * sinf(angle) * center.x - info->mScaleY * cosf(angle) * center.y + center.y + info->mTranslationY;

    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = 1.0f;
    mtx[2][3] = 0.0f;
}

/* J2DTexMtx::getTextureMtxMaya */
extern "C" void fn_800B5EF4(J2DTexMtx* self, const J2DTextureSRTInfo* info, f32 mtx[3][4]) {
    f32 angle = 3.1415927f * info->mRotationDeg / 180.0f;

    mtx[0][0] = info->mScaleX * cosf(angle);
    mtx[0][1] = info->mScaleY * sinf(angle);
    mtx[0][2] = 0.0f;
    mtx[0][3] = (info->mTranslationX - 0.5f) * cosf(angle) -
                (info->mTranslationY - 0.5f + info->mScaleY) * sinf(angle) + 0.5f;

    mtx[1][0] = -info->mScaleX * sinf(angle);
    mtx[1][1] = info->mScaleY * cosf(angle);
    mtx[1][2] = 0.0f;
    mtx[1][3] = -(info->mTranslationX - 0.5f) * sinf(angle) -
                (info->mTranslationY - 0.5f + info->mScaleY) * cosf(angle) + 0.5f;

    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = 1.0f;
    mtx[2][3] = 0.0f;
}

extern "C" void fn_800B6074(J2DIndTevStage* self, u8 tevStage) {
    fn_8005E4A4(tevStage, self->getIndStage(), self->getIndFormat(), self->getBiasSel(), self->getMtxSel(),
                self->getWrapS(), self->getWrapT(), self->getPrev(), self->getLod(), self->getAlphaSel());
}

extern "C" void fn_800B60C8(J2DIndTexMtx* self, u8 index) {
    fn_8005E510(index + 1, self->mMtx, self->mScaleExp);
}

extern "C" void fn_800B60F8(J2DIndTexCoordScale* self, u8 indStage) {
    fn_8005E688(indStage, self->mScaleS, self->mScaleT);
}

extern "C" void fn_8005E7CC(s32 indStage, s32 texCoord, s32 texMap);
extern "C" void fn_800B6128(J2DIndTexOrder* self, u8 indStage) {
    fn_8005E7CC(indStage, self->mTexCoordID, self->mTexMapID);
}

#pragma cplusplus on
extern "C" J2DTextBoxEx* fn_800B6488(J2DTextBoxEx* self, s16 flag) {
    if (self != 0) {
        *(void***)self = lbl_8049A1F8;
        if (self->unk_0x140) {
            delete self->mMaterial;
        }
        dtor_8009EC54(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" void fn_800B6518(J2DTextBoxEx* self, f32 x, f32 y, Mtx* mtx) {
    JUTFont* font = 0;
    if (self->mMaterial != 0 && self->mMaterial->mTevBlock != 0) {
        font = self->mMaterial->mTevBlock->getFont();
    }

    J2DPrint print;
    Mtx drawMtx;

    fn_8009AB8C(&print, font, (int)self->mCharSpacing, (int)self->mLineSpacing, *(JUTColor*)&self->mCharColor,
                *(JUTColor*)&self->mGradientColor, *(JUTColor*)&self->mBlack, *(JUTColor*)&self->mWhite);
    print.setFontSize((int)self->mFontSizeX, (int)self->mFontSizeY);
    if (self->mMaterial != 0) {
        fn_800AF174(self->mMaterial);
        fn_800468F8(*mtx, self->mGlobalMtx, drawMtx);
        fn_8005FDF4(drawMtx, 0);
        fn_8005AD7C();
        fn_8005A464(9, 1);  /* GX_VA_POS, GX_DIRECT */
        fn_8005A464(11, 1); /* GX_VA_CLR0, GX_DIRECT */
        fn_8005A464(13, 1); /* GX_VA_TEX0, GX_DIRECT */
        fn_8009AF54(&print, x + self->mBounds.i.x, y + self->mBounds.i.y);
        if (self->mMaterial->mVisible && self->mStringPtr != 0) {
            u8 alpha = 0xFF;
            if (((J2DColorBlock*)&self->mMaterial->mMatColor)->mColorChan[1].getMatSrc() == 1) {
                if (self->mMaterial->getMaterialAlphaCalc() == 1) {
                    alpha = self->mColorAlpha;
                }
            } else if (self->mInfluencedAlpha) {
                fn_8005D2D8(2, JUTColor(self->mColorAlpha)); /* GX_ALPHA0 */
            }
            fn_8009B090(&print, self->mStringPtr, (int)(0.0001f + (self->mBounds.f.x - self->mBounds.i.x)),
                        (int)(self->mBounds.f.y - self->mBounds.i.y), (self->mBinding >> 2) & 3, self->mBinding & 3,
                        self->unk_0x10C[0], self->unk_0x10C[1], alpha);
        }
    }
    fn_8009AC20(&print, -1);
}

extern "C" void fn_800B6818(J2DTextBoxEx* self, f32 x, f32 y) {
    if (self->mVisible) {
        JUTFont* font = 0;
        if (self->mMaterial != 0 && self->mMaterial->mTevBlock != 0) {
            font = self->mMaterial->mTevBlock->getFont();
        }

        J2DPrint print;
        Mtx mtx;

        fn_8009AB8C(&print, font, self->mCharSpacing, self->mLineSpacing, *(JUTColor*)&self->mCharColor,
                    *(JUTColor*)&self->mGradientColor, *(JUTColor*)&self->mBlack, *(JUTColor*)&self->mWhite);
        print.setFontSize(self->mFontSizeX, self->mFontSizeY);
        self->mColorAlpha = self->mAlpha;
        if (self->mMaterial != 0) {
            fn_800AF174(self->mMaterial);
            self->makeMatrix(x, y, 0.0f, 0.0f);
            fn_8005FDF4(self->mPositionMtx, 0);
            fn_8005FE94(0); /* GX_PNMTX0 */
            if (!self->mMaterial->mVisible) {
                fn_8009AC20(&print, -1);
                return;
            }
            fn_8005AD7C();
            fn_8005A464(9, 1);  /* GX_VA_POS, GX_DIRECT */
            fn_8005A464(11, 1); /* GX_VA_CLR0, GX_DIRECT */
            fn_8005A464(13, 1); /* GX_VA_TEX0, GX_DIRECT */
            if (self->mStringPtr != 0) {
                u8 alpha = 0xFF;
                if (self->mMaterial->getMaterialAlphaCalc() == 1) {
                    alpha = self->mColorAlpha;
                }
                fn_8009AF70(&print, 0.0f, 0.0f, alpha, "%s", self->mStringPtr);
            }
            for (int i = 0; i < 4; i++) {
                fn_8005EE30(i, 0, 1, 2, 3);
            }
            fn_8005E8B8(0);
            for (int i = 0; i < 16; i++) {
                fn_8005E8DC(i);
            }
            fn_80046898(mtx);
            fn_8005FDF4(mtx, 0);
        }
        fn_8009AC20(&print, -1);
    }
}

extern "C" void fn_800B6A58(J2DTextBoxEx* self, f32 x, f32 y, f32 width, int hBinding) {
    if (self->mVisible) {
        JUTFont* font = 0;
        if (self->mMaterial != 0 && self->mMaterial->mTevBlock != 0) {
            font = self->mMaterial->mTevBlock->getFont();
        }

        J2DPrint print;
        Mtx mtx;

        fn_8009AB8C(&print, font, self->mCharSpacing, self->mLineSpacing, *(JUTColor*)&self->mCharColor,
                    *(JUTColor*)&self->mGradientColor, *(JUTColor*)&self->mBlack, *(JUTColor*)&self->mWhite);
        print.setFontSize(self->mFontSizeX, self->mFontSizeY);
        self->mColorAlpha = self->mAlpha;
        if (self->mMaterial != 0) {
            fn_800AF174(self->mMaterial);
            self->makeMatrix(x, y, 0.0f, 0.0f);
            fn_8005FDF4(self->mPositionMtx, 0);
            fn_8005FE94(0); /* GX_PNMTX0 */
            if (!self->mMaterial->mVisible) {
                fn_8009AC20(&print, -1);
                return;
            }
            fn_8005AD7C();
            fn_8005A464(9, 1);  /* GX_VA_POS, GX_DIRECT */
            fn_8005A464(11, 1); /* GX_VA_CLR0, GX_DIRECT */
            fn_8005A464(13, 1); /* GX_VA_TEX0, GX_DIRECT */
            if (self->mStringPtr != 0) {
                u8 alpha = 0xFF;
                if (self->mMaterial->getMaterialAlphaCalc() == 1) {
                    alpha = self->mColorAlpha;
                }
                fn_8009B090(&print, self->mStringPtr, width, 0.0f, hBinding, 2, 0.0f, -self->mFontSizeY, alpha);
            }
            for (int i = 0; i < 4; i++) {
                fn_8005EE30(i, 0, 1, 2, 3);
            }
            fn_8005E8B8(0);
            for (int i = 0; i < 16; i++) {
                fn_8005E8DC(i);
            }
            fn_80046898(mtx);
            fn_8005FDF4(mtx, 0);
        }
        fn_8009AC20(&print, -1);
    }
}

extern "C" void fn_800B6CC4(J2DTextBoxEx* self, JUTFont* font) {
    if (font != 0 && self->mMaterial != 0 && self->mMaterial->mTevBlock != 0) {
        self->mMaterial->mTevBlock->setFont(font);
    }
}

extern "C" JUTFont* fn_800B6D10(const J2DTextBoxEx* self) {
    if (self->mMaterial != 0 && self->mMaterial->mTevBlock != 0) {
        return self->mMaterial->mTevBlock->getFont();
    }
    return 0;
}

#pragma auto_inline off
extern "C" void fn_800B6D5C(J2DTextBoxEx* self, bool twoStages) {
    J2DTevStage* stage = self->mMaterial->mTevBlock->getTevStage(0);

    if (!twoStages) {
        fn_800B6E00(self, stage, J2DTEXTBOXEX_STAGE_0);
    } else {
        fn_800B6E00(self, stage, J2DTEXTBOXEX_STAGE_1);
        fn_800B6E00(self, self->mMaterial->mTevBlock->getTevStage(1), J2DTEXTBOXEX_STAGE_2);
    }
}

extern "C" void fn_800B6E00(J2DTextBoxEx* self, J2DTevStage* stage, J2DTextBoxExStage type) {
    J2DTevStageArgs colorArgs = {{{15, 8, 10, 15}, {2, 4, 8, 15}, {15, 10, 0, 15}}};
    J2DTevStageArgs alphaArgs = {{{7, 4, 5, 7}, {1, 2, 4, 7}, {7, 5, 0, 7}}};
    J2DTevStageOps colorOps = {{{0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}}};
    J2DTevStageOps alphaOps = {{{0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}}};

    stage->setTevColorAB(colorArgs.mStage[type].a, colorArgs.mStage[type].b);
    stage->setTevColorCD(colorArgs.mStage[type].c, colorArgs.mStage[type].d);
    stage->setTevColorOp(colorOps.mStage[type].op, colorOps.mStage[type].bias, colorOps.mStage[type].scale,
                         colorOps.mStage[type].clamp, colorOps.mStage[type].reg);
    stage->setAlphaABCD(alphaArgs.mStage[type].a, alphaArgs.mStage[type].b, alphaArgs.mStage[type].c,
                        alphaArgs.mStage[type].d);
    stage->setTevAlphaOp(alphaOps.mStage[type].op, alphaOps.mStage[type].bias, alphaOps.mStage[type].scale,
                         alphaOps.mStage[type].clamp, alphaOps.mStage[type].reg);
}

#pragma auto_inline reset

#pragma cplusplus on
extern "C" bool fn_800B70B0(J2DTextBoxEx* self, JUTColor black) {
    JUTColor oldBlack;
    JUTColor white;

    if (!fn_800B73E4(self, &oldBlack, &white)) {
        return false;
    }
    return self->setBlackWhite(black, white);
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
#pragma cplusplus on
/* J2DTextBoxEx::getBlackWhite */
extern "C" bool fn_800B73E4(const J2DTextBoxEx* self, JUTColor* black, JUTColor* white);

#ifndef J2D_DECLS_AT_TOP
/* J2DTextBoxEx::setTevOrder */
static inline void J2DTextBoxEx_setTevOrder(J2DTextBoxEx* self, bool twoStages) {
    /* high byte: texture coordinate and map, low byte: color channel */
    u16 tevOrder[2];

    if (!twoStages) {
        tevOrder[0] = 0x0004;
        tevOrder[1] = 0xFFFF;
    } else {
        tevOrder[0] = 0x00FF;
        tevOrder[1] = 0xFF04;
    }
    for (u8 i = 0; i < 2; i++) {
        if (self->mMaterial->getTevBlock()->getMaxStage() > i) {
            s32 orderInfo = tevOrder[i];
            u8 texID = orderInfo >> 8;
            J2DTevOrder order;
            order.mTexCoordID = texID;
            order.mTexMapID = texID;
            order.mColorChannelID = orderInfo;
            self->mMaterial->getTevBlock()->setTevOrder(i, order);
        }
    }
}
#endif

/* J2DTextBoxEx::setWhite */
extern "C" bool fn_800B7138(J2DTextBoxEx* self, JUTColor white) {
    JUTColor black;
    JUTColor oldWhite;

    if (!fn_800B73E4(self, &black, &oldWhite)) {
        return false;
    }
    return self->setBlackWhite(black, white);
}

extern "C" bool fn_800B7578(const J2DTextBoxEx* self, JUTColor black, JUTColor white);
extern "C" bool fn_800B71C0(J2DTextBoxEx* self, JUTColor black, JUTColor white) {
    if (self->mMaterial == NULL) {
        return false;
    }
    if (self->mMaterial->getTevBlock() == NULL) {
        return false;
    }
    if (!fn_800B7578(self, black, white)) {
        return false;
    }

    bool hasBlackWhite = false;
    if (black.toUInt32() != 0 || white.toUInt32() != 0xFFFFFFFF) {
        hasBlackWhite = true;
    }
    self->mMaterial->getTevBlock()->setTevStageNum(hasBlackWhite ? 2 : 1);
    J2DTextBoxEx_setTevOrder(self, hasBlackWhite);
    fn_800B6D5C(self, hasBlackWhite);

    if (hasBlackWhite) {
        J2DGXColorS10 color0;
        color0.r = black.r;
        color0.g = black.g;
        color0.b = black.b;
        color0.a = black.a;
        self->mMaterial->getTevBlock()->setTevColor(0, color0);
        J2DGXColorS10 color1;
        color1.r = white.r;
        color1.g = white.g;
        color1.b = white.b;
        color1.a = white.a;
        self->mMaterial->getTevBlock()->setTevColor(1, color1);
    }
    return true;
}

#pragma cplusplus on
#pragma auto_inline off
extern "C" bool fn_800B73E4(const J2DTextBoxEx* self, JUTColor* black, JUTColor* white) {
    if (self->mMaterial == NULL) {
        return false;
    }
    if (self->mMaterial->getTevBlock() == NULL) {
        return false;
    }

    bool isBlackWhite = self->mMaterial->getTevBlock()->getTevStageNum() != 1;

    *black = JUTColor(0);
    *white = JUTColor(0xFFFFFFFF);
    if (isBlackWhite) {
        J2DGXColorS10 color0 = *self->mMaterial->getTevBlock()->getTevColor(0);
        J2DGXColorS10 color1 = *self->mMaterial->getTevBlock()->getTevColor(1);

        *black = JUTColor(color0.r, color0.g, color0.b, color0.a);
        *white = JUTColor(color1.r, color1.g, color1.b, color1.a);
    }
    return true;
}
#pragma auto_inline reset
#pragma cplusplus reset

/* J2DTextBoxEx::isSetBlackWhite */
extern "C" bool fn_800B7578(const J2DTextBoxEx* self, JUTColor black, JUTColor white) {
    if (*(u32*)&black == 0 && *(u32*)&white == 0xFFFFFFFF) {
        return true;
    }
    u8 tevStageNum = self->mMaterial->mTevBlock->getTevStageNum();
    if (self->mMaterial->mTevBlock->getMaxStage() == 1) {
        return false;
    }
    return true;
}

/* J2DTextBoxEx::getBlack */
extern "C" JUTColor fn_800B760C(const J2DTextBoxEx* self) {
    JUTColor black;
    JUTColor white;

    if (!fn_800B73E4(self, &black, &white)) {
        return JUTColor(0);
    }
    return black;
}

/* J2DTextBoxEx::getWhite */
extern "C" JUTColor fn_800B766C(const J2DTextBoxEx* self) {
    JUTColor black;
    JUTColor white;

    if (!fn_800B73E4(self, &black, &white)) {
        return JUTColor(0xFFFFFFFF);
    }
    return white;
}
#pragma cplusplus reset

/* J2DTextBoxEx::setAlpha(u8) */
void fn_800B76CC(J2DTextBoxEx* self, u8 alpha) {
    self->mAlpha = alpha;
    if (self->mMaterial != NULL) {
        J2DGXColor* color = &self->mMaterial->mMatColor;
        if (color != NULL) {
            color->a = alpha;
        }
    }
}

/* J2DPane::setCullMode(GXCullMode) */
void fn_80096578(struct J2DPane* self, GXCullMode cullMode);

/* J2DTextBoxEx::setCullMode(GXCullMode) */
void fn_800B76EC(J2DTextBoxEx* self, GXCullMode cullMode) {
    self->mCullMode = cullMode;
    if (self->mMaterial != NULL) {
        self->mMaterial->mCullMode = cullMode;
    }
    fn_80096578((struct J2DPane*)self, cullMode);
}

void fn_800B7720(J2DTextBoxEx* self) {
    if (self->mMaterial != NULL) {
        self->mAlpha = self->mMaterial->mMatColor.a;
    }
}

#pragma cplusplus on
extern "C" bool fn_800B7738(J2DTextBoxEx* self, const ResFONT* font) {
    if (self->getFont() && self->getFont()->getResFont() == font) {
        return true;
    }
    return fn_800963B0(self, font);
}
#pragma cplusplus reset

void fn_800B77C4(J2DTextBoxEx* self, J2DAnmColor* anm) {
    if (self->mMaterial != NULL) {
        fn_800AF5F4(self->mMaterial, anm);
    }
}

/* J2DMaterial::setAnimation(J2DAnmTextureSRTKey*) */
void fn_800AF738(J2DMaterial* self, J2DAnmTextureSRTKey* anm);
/* J2DMaterial::setAnimation(J2DAnmTexPattern*) */
void fn_800AF8DC(J2DMaterial* self, J2DAnmTexPattern* anm);

/* J2DTextBoxEx::setAnimation(J2DAnmTextureSRTKey*) */
void fn_800B77F0(J2DTextBoxEx* self, J2DAnmTextureSRTKey* anm) {
    if (self->mMaterial != NULL) {
        fn_800AF738(self->mMaterial, anm);
    }
}

/* J2DTextBoxEx::setAnimation(J2DAnmTexPattern*) */
void fn_800B781C(J2DTextBoxEx* self, J2DAnmTexPattern* anm) {
    if (self->mMaterial != NULL) {
        fn_800AF8DC(self->mMaterial, anm);
    }
}

#pragma cplusplus on
typedef struct J2DAnmTevRegKey J2DAnmTevRegKey;
typedef struct J2DAnmTransform J2DAnmTransform;

/* J2DMaterial::setAnimation(J2DAnmTevRegKey*) */
extern "C" void fn_800AFA70(J2DMaterial* self, J2DAnmTevRegKey* anm);
/* J2DAnmVisibilityFull::getVisibility */
extern "C" void fn_800B95C0(const J2DAnmVisibilityFull* self, u16 index, u8* visible);
/* J2DPane::animationPane */
extern "C" const J2DAnmTransform* fn_80096E40(J2DTextBoxEx* self, const J2DAnmTransform* transform);

/* J2DTextBoxEx::setAnimation(J2DAnmTevRegKey*) */
extern "C" void fn_800B7848(J2DTextBoxEx* self, J2DAnmTevRegKey* anm) {
    if (self->mMaterial != 0) {
        fn_800AFA70(self->mMaterial, anm);
    }
}
#pragma cplusplus reset

void fn_800B7874(J2DTextBoxEx* self, J2DAnmVisibilityFull* anm) {
    self->mAnmVisibility = anm;
}

#pragma cplusplus on
/* J2DTextBoxEx::animationPane */
extern "C" const J2DAnmTransform* fn_800B787C(J2DTextBoxEx* self, const J2DAnmTransform* transform) {
    if (self->mAnmVisibility != 0 && self->mAnmVisibilityIndex != 0xFFFF) {
        u8 visible;
        fn_800B95C0(self->mAnmVisibility, self->mAnmVisibilityIndex, &visible);
        if (visible) {
            self->mVisible = true;
        } else {
            self->mVisible = false;
        }
    }
    return fn_80096E40(self, transform);
}
#pragma cplusplus reset

s32 fn_800B78FC(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x138);
}

#pragma cplusplus on
/* J2DPane::setCullBack(bool) */
extern "C" void fn_800B7904(J2DTextBoxEx* self, u8 cullBack) {
    GXCullMode mode = GX_CULL_NONE;
    if (cullBack) {
        mode = GX_CULL_BACK;
    }
    self->setCullBack(mode);
}

/* J2DTextBoxEx::isUsed(const ResTIMG*) */
extern "C" bool fn_800B7940(J2DTextBoxEx* self, const ResTIMG* img) {
    return fn_80096328((J2DPictureEx*)self, img);
}
#pragma cplusplus reset

void fn_800B7960(void) {

}

#pragma cplusplus on
/* J2DPane::setAnimation(J2DAnmTransform*) */
extern "C" void fn_80096B7C(struct J2DPane* self, struct J2DAnmTransform* anm);
/* J2DPane::setAnimation(J2DAnmBase*) */
extern "C" void fn_80096A94(struct J2DPane* self, J2DAnmBase* anm);

/* J2DTextBoxEx::setAnimation(J2DAnmTransform*) */
extern "C" void fn_800B7964(J2DTextBoxEx* self, J2DAnmTransform* anm) {
    fn_80096B7C((J2DPane*)self, anm);
}

/* J2DTextBoxEx::setAnimation(J2DAnmBase*) */
extern "C" void fn_800B7984(J2DTextBoxEx* self, J2DAnmBase* anm) {
    fn_80096A94((J2DPane*)self, anm);
}

extern "C" void fn_800B8330(J2DAnmColor* self, J2DScreen* screen) {
    if (screen != NULL && screen->mNameTable != NULL) {
        u16 i;

        for (i = 0; i < self->mUpdateMaterialNum; i++) {
            s32 index = fn_8008E9F4(screen->mNameTable, fn_8008EA8C(&self->mUpdateMaterialName, i));
            if (index != -1) {
                self->mUpdateMaterialID[i] = index;
            } else {
                self->mUpdateMaterialID[i] = 0xFFFF;
            }
        }
    }
}

extern "C" void fn_800B83DC(const J2DAnmColorFull* self, u16 index, J2DGXColor* color) {
    J2DAnmColorFullTable* info = &self->mAnmTable[index];
    u16 maxFrame;

    maxFrame = info->mRMaxFrame;
    if (J2DAnmBase_getFrame(&self->base.base) < 0.0f) {
        color->r = self->mRValues[info->mROffset];
    } else if (J2DAnmBase_getFrame(&self->base.base) >= maxFrame) {
        color->r = self->mRValues[info->mROffset + (maxFrame - 1)];
    } else {
        color->r = self->mRValues[info->mROffset + (s32)J2DAnmBase_getFrame(&self->base.base)];
    }

    maxFrame = info->mGMaxFrame;
    if (J2DAnmBase_getFrame(&self->base.base) < 0.0f) {
        color->g = self->mGValues[info->mGOffset];
    } else if (J2DAnmBase_getFrame(&self->base.base) >= maxFrame) {
        color->g = self->mGValues[info->mGOffset + (maxFrame - 1)];
    } else {
        color->g = self->mGValues[info->mGOffset + (s32)J2DAnmBase_getFrame(&self->base.base)];
    }

    maxFrame = info->mBMaxFrame;
    if (J2DAnmBase_getFrame(&self->base.base) < 0.0f) {
        color->b = self->mBValues[info->mBOffset];
    } else if (J2DAnmBase_getFrame(&self->base.base) >= maxFrame) {
        color->b = self->mBValues[info->mBOffset + (maxFrame - 1)];
    } else {
        color->b = self->mBValues[info->mBOffset + (s32)J2DAnmBase_getFrame(&self->base.base)];
    }

    maxFrame = info->mAMaxFrame;
    if (J2DAnmBase_getFrame(&self->base.base) < 0.0f) {
        color->a = self->mAValues[info->mAOffset];
    } else if (J2DAnmBase_getFrame(&self->base.base) >= maxFrame) {
        color->a = self->mAValues[info->mAOffset + (maxFrame - 1)];
    } else {
        color->a = self->mAValues[info->mAOffset + (s32)J2DAnmBase_getFrame(&self->base.base)];
    }
}

extern "C" void fn_800B8614(const J2DAnmColorKey* self, u16 index, J2DGXColor* color) {
    J2DAnmColorKeyTable* info = &self->mAnmTable[index];
    f32 value;

    switch (info->mRInfo.mMaxFrame) {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = self->mRValues[info->mRInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mRInfo, &self->mRValues[info->mRInfo.mOffset], J2DAnmBase_getFrame(&self->base.base));
        if (value < 0.0f) {
            color->r = 0;
        } else if (value > 255.0f) {
            color->r = 255;
        } else {
            color->r = (u8)value;
        }
        break;
    }

    switch (info->mGInfo.mMaxFrame) {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = self->mGValues[info->mGInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mGInfo, &self->mGValues[info->mGInfo.mOffset], J2DAnmBase_getFrame(&self->base.base));
        if (value < 0.0f) {
            color->g = 0;
        } else if (value > 255.0f) {
            color->g = 255;
        } else {
            color->g = (u8)value;
        }
        break;
    }

    switch (info->mBInfo.mMaxFrame) {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = self->mBValues[info->mBInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mBInfo, &self->mBValues[info->mBInfo.mOffset], J2DAnmBase_getFrame(&self->base.base));
        if (value < 0.0f) {
            color->b = 0;
        } else if (value > 255.0f) {
            color->b = 255;
        } else {
            color->b = (u8)value;
        }
        break;
    }

    switch (info->mAInfo.mMaxFrame) {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = self->mAValues[info->mAInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mAInfo, &self->mAValues[info->mAInfo.mOffset], J2DAnmBase_getFrame(&self->base.base));
        if (value < 0.0f) {
            color->a = 0;
        } else if (value > 255.0f) {
            color->a = 255;
        } else {
            color->a = (u8)value;
        }
        break;
    }
}

extern "C" void fn_800B88E0(const J2DAnmVtxColorFull* self, u8 tableNo, u16 index, J2DGXColor* color) {
    J2DAnmColorFullTable* info = &self->mAnmTable[tableNo][index];
    u16 maxFrame;

    maxFrame = info->mRMaxFrame;
    if (self->base.mFrame < 0.0f) {
        color->r = self->mRValues[info->mROffset];
    } else if (self->base.mFrame >= maxFrame) {
        color->r = self->mRValues[info->mROffset + (maxFrame - 1)];
    } else {
        color->r = self->mRValues[info->mROffset + (s32)self->base.mFrame];
    }

    maxFrame = info->mGMaxFrame;
    if (self->base.mFrame < 0.0f) {
        color->g = self->mGValues[info->mGOffset];
    } else if (self->base.mFrame >= maxFrame) {
        color->g = self->mGValues[info->mGOffset + (maxFrame - 1)];
    } else {
        color->g = self->mGValues[info->mGOffset + (s32)self->base.mFrame];
    }

    maxFrame = info->mBMaxFrame;
    if (self->base.mFrame < 0.0f) {
        color->b = self->mBValues[info->mBOffset];
    } else if (self->base.mFrame >= maxFrame) {
        color->b = self->mBValues[info->mBOffset + (maxFrame - 1)];
    } else {
        color->b = self->mBValues[info->mBOffset + (s32)self->base.mFrame];
    }

    maxFrame = info->mAMaxFrame;
    if (self->base.mFrame < 0.0f) {
        color->a = self->mAValues[info->mAOffset];
    } else if (self->base.mFrame >= maxFrame) {
        color->a = self->mAValues[info->mAOffset + (maxFrame - 1)];
    } else {
        color->a = self->mAValues[info->mAOffset + (s32)self->base.mFrame];
    }
}

extern "C" void fn_800B8B20(const J2DAnmVtxColorKey* self, u8 tableNo, u16 index, J2DGXColor* color) {
    J2DAnmColorKeyTable* info = &self->mAnmTable[tableNo][index];
    f32 value;

    switch (info->mRInfo.mMaxFrame) {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = self->mRValues[info->mRInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mRInfo, &self->mRValues[info->mRInfo.mOffset], self->base.mFrame);
        if (value <= 0.0f) {
            color->r = 0;
        } else if (value <= 255.0f) {
            color->r = (u8)value;
        } else {
            color->r = 255;
        }
        break;
    }

    switch (info->mGInfo.mMaxFrame) {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = self->mGValues[info->mGInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mGInfo, &self->mGValues[info->mGInfo.mOffset], self->base.mFrame);
        if (value <= 0.0f) {
            color->g = 0;
        } else if (value <= 255.0f) {
            color->g = (u8)value;
        } else {
            color->g = 255;
        }
        break;
    }

    switch (info->mBInfo.mMaxFrame) {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = self->mBValues[info->mBInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mBInfo, &self->mBValues[info->mBInfo.mOffset], self->base.mFrame);
        if (value <= 0.0f) {
            color->b = 0;
        } else if (value <= 255.0f) {
            color->b = (u8)value;
        } else {
            color->b = 255;
        }
        break;
    }

    switch (info->mAInfo.mMaxFrame) {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = self->mAValues[info->mAInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mAInfo, &self->mAValues[info->mAInfo.mOffset], self->base.mFrame);
        if (value <= 0.0f) {
            color->a = 0;
        } else if (value <= 255.0f) {
            color->a = (u8)value;
        } else {
            color->a = 255;
        }
        break;
    }
}

#pragma use_lmw_stmw on
extern "C" void fn_800B8E14(const J2DAnmTextureSRTKey* self, f32 frame, u16 index, J3DTextureSRTInfo* info) {
    u16 track = index * 3;
    J3DAnmTransformKeyTable* xTable = &self->mAnmTable[track];
    J3DAnmTransformKeyTable* yTable = &self->mAnmTable[track + 1];
    J3DAnmTransformKeyTable* zTable = &self->mAnmTable[track + 2];

    switch (xTable->mScaleInfo.mMaxFrame) {
    case 0:
        info->mScaleX = 1.0f;
        break;
    case 1:
        info->mScaleX = self->mScaleData[xTable->mScaleInfo.mOffset];
        break;
    default:
        info->mScaleX = fn_800BA3C8(&xTable->mScaleInfo, &self->mScaleData[xTable->mScaleInfo.mOffset], frame);
        break;
    }

    switch (yTable->mScaleInfo.mMaxFrame) {
    case 0:
        info->mScaleY = 1.0f;
        break;
    case 1:
        info->mScaleY = self->mScaleData[yTable->mScaleInfo.mOffset];
        break;
    default:
        info->mScaleY = fn_800BA3C8(&yTable->mScaleInfo, &self->mScaleData[yTable->mScaleInfo.mOffset], frame);
        break;
    }

    switch (zTable->mRotationInfo.mMaxFrame) {
    case 0:
        info->mRotation = 0;
        break;
    case 1:
        info->mRotation = self->mRotationData[zTable->mRotationInfo.mOffset] << self->mDecShift;
        break;
    default:
        info->mRotation =
            (s32)fn_800BA194(&zTable->mRotationInfo, &self->mRotationData[zTable->mRotationInfo.mOffset], frame)
            << self->mDecShift;
        break;
    }

    switch (xTable->mTranslateInfo.mMaxFrame) {
    case 0:
        info->mTranslationX = 0.0f;
        break;
    case 1:
        info->mTranslationX = self->mTranslateData[xTable->mTranslateInfo.mOffset];
        break;
    default:
        info->mTranslationX =
            fn_800BA3C8(&xTable->mTranslateInfo, &self->mTranslateData[xTable->mTranslateInfo.mOffset], frame);
        break;
    }

    switch (yTable->mTranslateInfo.mMaxFrame) {
    case 0:
        info->mTranslationY = 0.0f;
        break;
    case 1:
        info->mTranslationY = self->mTranslateData[yTable->mTranslateInfo.mOffset];
        break;
    default:
        info->mTranslationY =
            fn_800BA3C8(&yTable->mTranslateInfo, &self->mTranslateData[yTable->mTranslateInfo.mOffset], frame);
        break;
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_800B907C(J2DAnmTextureSRTKey* self, J2DScreen* screen) {
    if (screen != NULL && screen->mNameTable != NULL) {
        u16 i;
        for (i = 0; i < (u16)(self->mTrackNum / 3); i++) {
            s32 index = fn_8008E9F4(screen->mNameTable, fn_8008EA8C(&self->mUpdateMaterialName, i));
            if (index != -1) {
                self->mUpdateMaterialID[i] = index;
            } else {
                self->mUpdateMaterialID[i] = 0xFFFF;
            }
        }
    }
}

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma dont_inline on /* J2DResReference and J2DDataManage are separate files */
extern "C" void fn_800B9148(J2DAnmTexPattern* self, J2DScreen* screen) {
    if (screen != NULL && screen->mNameTable != NULL && screen->mTexRes != NULL) {
        u32 count;
        u16 i;

        for (i = 0; i < self->mUpdateMaterialNum; i++) {
            s32 index = fn_8008E9F4(screen->mNameTable, fn_8008EA8C(&self->mUpdateMaterialName, i));
            if (index != -1) {
                self->mUpdateMaterialID[i] = index;
            } else {
                self->mUpdateMaterialID[i] = 0xFFFF;
            }
        }

        fn_80066F08(self->mTIMGPtrArray, (void*)fn_800B932C);
        /* new J2DAnmTexPatternTIMGPointer[count] */
        count = screen->mTexRes->mCount;
        self->mTIMGPtrArray = (J2DAnmTexPatternTIMGPointer*)fn_800671B0(
            fn_80084478(count * sizeof(J2DAnmTexPatternTIMGPointer) + 0x10), (void*)fn_800B931C,
            (void*)fn_800B932C, sizeof(J2DAnmTexPatternTIMGPointer), count);

        if (self->mTIMGPtrArray != NULL) {
            JUTResReference resRef;
            resRef.mType = 0;

            for (u16 i = 0; i < screen->mTexRes->mCount; i++) {
                const void* data = fn_800A6A00(screen->mTexRes, i);
                ResTIMG* img = 0;
                if (data != NULL) {
                    img = (ResTIMG*)fn_80092154(&resRef, data, 'TIMG', 0);
                    if (img == NULL && lbl_8053A9B0 != NULL) {
                        J2DDataManage* dataManage = lbl_8053A9B0;
                        img = (ResTIMG*)fn_800A68D4(dataManage, fn_800A6A34(screen->mTexRes, i));
                    }
                }
                self->mTIMGPtrArray[i].mRes = img;
                if (img != NULL && img->indexTexture) {
                    /* new JUTPalette(GX_TLUT0, ...) */
                    JUTPalette* palette = (JUTPalette*)fn_80084370(sizeof(JUTPalette));
                    if (palette != NULL) {
                        fn_8008EBCC(palette, 0, img->colorFormat, img->alphaEnabled, img->numColors,
                                    (u8*)img + img->paletteOffset);
                    }
                    self->mTIMGPtrArray[i].mPalette = palette;
                }
            }
        }
    }
}
#pragma dont_inline reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

void fn_800B931C(UnkStruct_8002C54C* self) {
    self->unk_0x0 = 0;
    self->unk_0x4 = 0;
}

J2DAnmTexPatternTIMGPointer* fn_800B932C(J2DAnmTexPatternTIMGPointer* self, s16 flag) {
    if (self != NULL) {
        dtor_80084580(self->mPalette);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800B9380(const J2DAnmTexPattern* self, u16 idx, u16* texNo) {
    u16 maxFrame = self->mAnmTable[idx].mMaxFrame;

    if (self->base.mFrame < 0.0f) {
        *texNo = self->mValues[self->mAnmTable[idx].mOffset];
    } else if (self->base.mFrame >= maxFrame) {
        *texNo = self->mValues[self->mAnmTable[idx].mOffset + (maxFrame - 1)];
    } else {
        *texNo = self->mValues[self->mAnmTable[idx].mOffset + (s32)self->base.mFrame];
    }
}

const ResTIMG* fn_800B9434(const J2DAnmTexPattern* self, u16 idx) {
    u16 texNo;

    if (self->mTIMGPtrArray == NULL) {
        return NULL;
    }
    fn_800B9380(self, idx, &texNo);
    return self->mTIMGPtrArray[texNo].mRes;
}

JUTPalette* fn_800B94F8(const J2DAnmTexPattern* self, u16 idx) {
    u16 texNo;

    if (self->mTIMGPtrArray == NULL) {
        return NULL;
    }
    fn_800B9380(self, idx, &texNo);
    return self->mTIMGPtrArray[texNo].mPalette;
}

void fn_800B95C0(const J2DAnmVisibilityFull* self, u16 index, u8* visible) {
    u16 maxFrame = self->mAnmTable[index].mMaxFrame;

    if (self->base.mFrame < 0.0f) {
        *visible = self->mValues[self->mAnmTable[index].mOffset];
    } else if (self->base.mFrame >= maxFrame) {
        *visible = self->mValues[self->mAnmTable[index].mOffset + (maxFrame - 1)];
    } else {
        *visible = self->mValues[self->mAnmTable[index].mOffset + (s32)self->base.mFrame];
    }
}

void fn_800B9668(const J2DAnmTevRegKey* self, u16 index, GXColorS10* color) {
    J2DAnmTevRegKeyTable* info = &self->mAnmCRegKeyTable[index];
    f32 value;

    switch (info->mRInfo.mMaxFrame) {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = self->mCRValues[info->mRInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mRInfo, &self->mCRValues[info->mRInfo.mOffset], self->base.mFrame);
        if (value < -1024.0f) {
            color->r = -1024;
        } else if (value > 1023.0f) {
            color->r = 1023;
        } else {
            color->r = (s16)value;
        }
        break;
    }

    switch (info->mGInfo.mMaxFrame) {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = self->mCGValues[info->mGInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mGInfo, &self->mCGValues[info->mGInfo.mOffset], self->base.mFrame);
        if (value < -1024.0f) {
            color->g = -1024;
        } else if (value > 1023.0f) {
            color->g = 1023;
        } else {
            color->g = (s16)value;
        }
        break;
    }

    switch (info->mBInfo.mMaxFrame) {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = self->mCBValues[info->mBInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mBInfo, &self->mCBValues[info->mBInfo.mOffset], self->base.mFrame);
        if (value < -1024.0f) {
            color->b = -1024;
        } else if (value > 1023.0f) {
            color->b = 1023;
        } else {
            color->b = (s16)value;
        }
        break;
    }

    switch (info->mAInfo.mMaxFrame) {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = self->mCAValues[info->mAInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mAInfo, &self->mCAValues[info->mAInfo.mOffset], self->base.mFrame);
        if (value < -1024.0f) {
            color->a = -1024;
        } else if (value > 1023.0f) {
            color->a = 1023;
        } else {
            color->a = (s16)value;
        }
        break;
    }
}

void fn_800B9934(const J2DAnmTevRegKey* self, u16 index, J2DGXColor* color) {
    J2DAnmTevRegKeyTable* info = &self->mAnmKRegKeyTable[index];
    f32 value;

    switch (info->mRInfo.mMaxFrame) {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = self->mKRValues[info->mRInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mRInfo, &self->mKRValues[info->mRInfo.mOffset], J2DAnmBase_getFrame(&self->base));
        if (value < 0.0f) {
            color->r = 0;
        } else if (value > 255.0f) {
            color->r = 255;
        } else {
            color->r = (u8)value;
        }
        break;
    }

    switch (info->mGInfo.mMaxFrame) {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = self->mKGValues[info->mGInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mGInfo, &self->mKGValues[info->mGInfo.mOffset], J2DAnmBase_getFrame(&self->base));
        if (value < 0.0f) {
            color->g = 0;
        } else if (value > 255.0f) {
            color->g = 255;
        } else {
            color->g = (u8)value;
        }
        break;
    }

    switch (info->mBInfo.mMaxFrame) {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = self->mKBValues[info->mBInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mBInfo, &self->mKBValues[info->mBInfo.mOffset], J2DAnmBase_getFrame(&self->base));
        if (value < 0.0f) {
            color->b = 0;
        } else if (value > 255.0f) {
            color->b = 255;
        } else {
            color->b = (u8)value;
        }
        break;
    }

    switch (info->mAInfo.mMaxFrame) {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = self->mKAValues[info->mAInfo.mOffset];
        break;
    default:
        value = fn_800BA194(&info->mAInfo, &self->mKAValues[info->mAInfo.mOffset], J2DAnmBase_getFrame(&self->base));
        if (value < 0.0f) {
            color->a = 0;
        } else if (value > 255.0f) {
            color->a = 255;
        } else {
            color->a = (u8)value;
        }
        break;
    }
}

void fn_800B9C00(J2DAnmTevRegKey* self, J2DScreen* screen) {
    if (screen != NULL && screen->mNameTable != NULL) {
        u16 i;

        for (i = 0; i < self->mCRegUpdateMaterialNum; i++) {
            s32 index = fn_8008E9F4(screen->mNameTable, fn_8008EA8C(&self->mCRegUpdateMaterialName, i));
            if (index != -1) {
                self->mCRegUpdateMaterialID[i] = index;
            } else {
                self->mCRegUpdateMaterialID[i] = 0xFFFF;
            }
        }
        for (i = 0; i < self->mKRegUpdateMaterialNum; i++) {
            s32 index = fn_8008E9F4(screen->mNameTable, fn_8008EA8C(&self->mKRegUpdateMaterialName, i));
            if (index != -1) {
                self->mKRegUpdateMaterialID[i] = index;
            } else {
                self->mKRegUpdateMaterialID[i] = 0xFFFF;
            }
        }
    }
}

/* J2DAnmTevRegKey::~J2DAnmTevRegKey() */
J2DAnmTevRegKey* fn_800B9D0C(J2DAnmTevRegKey* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A2B8;
        if (&self->mKRegUpdateMaterialName != NULL) {
            self->mKRegUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (&self->mCRegUpdateMaterialName != NULL) {
            self->mCRegUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (self != NULL) {
            self->base.vtable = lbl_80499B5C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J2DAnmTexPattern* fn_800B9D94(J2DAnmTexPattern* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A2C8;
        fn_80066F08(self->mTIMGPtrArray, (void*)fn_800B932C);
        if (&self->mUpdateMaterialName != NULL) {
            self->mUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (self != NULL) {
            self->base.vtable = lbl_80499B5C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J2DAnmTextureSRTKey* fn_800B9E24(J2DAnmTextureSRTKey* self, s16 flag) {
    if (self != NULL) {
        self->base.vtable = lbl_8049A2D8;
        if (&self->mPostUpdateMaterialName != NULL) {
            self->mPostUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (&self->mUpdateMaterialName != NULL) {
            self->mUpdateMaterialName.vtable = lbl_804994B0;
        }
        if (self != NULL) {
            self->base.vtable = lbl_80499B5C;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049A2E8[]; /* JSURandomInputStream's vtable */
extern u8 lbl_80499B34[]; /* JSUInputStream's vtable */
JSUIosBase* fn_800B9EAC(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049A2E8;
        if (self != NULL) {
            self->vtbl = lbl_80499B34;
            if (self != NULL) {
                self->vtbl = lbl_80499B5C;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049A2FC[]; /* JSURandomInputStream's vtable */
JSUIosBase* fn_800B9F18(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049A2FC;
        if (self != NULL) {
            self->vtbl = lbl_80499B34;
            if (self != NULL) {
                self->vtbl = lbl_80499B5C;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

J2DAnmColorKey* fn_800B9F84(J2DAnmColorKey* self, s16 flag) {
    if (self != NULL) {
        self->base.base.vtable = lbl_8049A310;
        if (self != NULL) {
            self->base.base.vtable = lbl_8049A338;
            if (&self->base.mUpdateMaterialName != NULL) {
                self->base.mUpdateMaterialName.vtable = lbl_804994B0;
            }
            if (self != NULL) {
                self->base.base.vtable = lbl_80499B5C;
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern void* lbl_8049A324[]; /* J2DAnmColorKey's vtable */
J2DAnmColorKey* fn_800BA008(J2DAnmColorKey* self, s16 flag) {
    if (self != NULL) {
        self->base.base.vtable = lbl_8049A324;
        if (self != NULL) {
            self->base.base.vtable = lbl_8049A338;
            if (&self->base.mUpdateMaterialName != NULL) {
                self->base.mUpdateMaterialName.vtable = lbl_804994B0;
            }
            if (self != NULL) {
                self->base.base.vtable = lbl_80499B5C;
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern u8 lbl_8049A34C[]; /* JSURandomInputStream's vtable */
extern u8 lbl_80499B48[]; /* JSUInputStream's vtable */
JSUIosBase* fn_800BA08C(JSUIosBase* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_8049A34C;
        if (self != NULL) {
            self->vtbl = lbl_80499B48;
            if (self != NULL) {
                self->vtbl = lbl_80499B5C;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#ifndef J2D_DECLS_AT_TOP
/* Cubic between two keys: (time, value, tangent) */
static inline f32 J3DHermiteInterpolation(f32 frame, f32 time0, f32 value0, f32 tangent0, f32 time1, f32 value1,
                                          f32 tangent1) {
    f32 elapsed = frame - time0;
    f32 t = elapsed / (time1 - time0);
    f32 t2 = t * t;
    f32 doubleT = t + t;
    f32 t2MinusT = t2 - t;
    f32 value = value0 + (doubleT * t2MinusT - t2) * (value0 - value1);
    f32 slope = t * tangent0 - (tangent0 + tangent0 * t2MinusT + tangent1 * t2MinusT);

    return value - elapsed * slope;
}

/* The same cubic for s16 keys */
static inline f32 J3DHermiteInterpolationS(f32 frame, const s16* time0, const s16* value0, const s16* tangent0,
                                           const s16* time1, const s16* value1, const s16* tangent1) {
    f32 start = *time0;
    f32 length = *time1 - start;
    f32 from = *value0;
    f32 to = *value1;
    f32 t = (frame - start) / length;
    f32 slope = *tangent0;
    f32 excess = (to - from) - length * slope;
    f32 t2 = t * t;
    f32 cubic = t2 * (*tangent1 * length + from - to - excess);

    return excess * t2 + ((length * slope + cubic) * t + from) - cubic;
}
#endif

#pragma cplusplus on
extern "C" void fn_800BA0F8(const J2DAnmTransformKey* self, u16 index, J3DTransformInfo* info) {
    self->calcTransform(self->mFrame, index, info);
}

extern void* lbl_8049A364[]; /* J2DAnmTransformFull's vtable (inferred) */

/* J2DAnmTransformFull::~J2DAnmTransformFull() (inferred) */
extern "C" J2DAnmBase* fn_800BA128(J2DAnmBase* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049A364;
        if (self != NULL) {
            self->vtable = lbl_80499B48;
            if (self != NULL) {
                self->vtable = lbl_80499B5C;
            }
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" f32 fn_800BA194(const J3DAnmKeyTableBase* table, const s16* data, f32 frame) {
    u32 count;
    u32 half;
    u32 index;

    if (frame < data[0]) {
        return data[1];
    }
    if (table->mType == 0) {
        count = table->mMaxFrame;
        if (data[(count - 1) * 3] <= frame) {
            return data[(count - 1) * 3 + 1];
        }
        while (count > 1) {
            half = count >> 1;
            index = half * 3;
            if (frame >= data[index]) {
                data += index;
                count -= half;
            } else {
                count = half;
            }
        }
        return J3DHermiteInterpolationS(frame, &data[0], &data[1], &data[2], &data[3], &data[4], &data[5]);
    } else {
        count = table->mMaxFrame;
        if (data[(count - 1) * 4] <= frame) {
            return data[(count - 1) * 4 + 1];
        }
        while (count > 1) {
            half = count >> 1;
            index = half * 4;
            if (frame >= data[index]) {
                data += index;
                count -= half;
            } else {
                count = half;
            }
        }
        return J3DHermiteInterpolationS(frame, &data[0], &data[1], &data[3], &data[4], &data[5], &data[6]);
    }
}

/* J3DGetKeyFrameInterpolation<f32> */
extern "C" f32 fn_800BA3C8(const J3DAnmKeyTableBase* table, const f32* data, f32 frame) {
    u32 count;
    u32 half;
    u32 index;

    if (frame < data[0]) {
        return data[1];
    }
    if (table->mType == 0) {
        count = table->mMaxFrame;
        if (data[(count - 1) * 3] <= frame) {
            return data[(count - 1) * 3 + 1];
        }
        while (count > 1) {
            half = count >> 1;
            index = half * 3;
            if (frame >= data[index]) {
                data += index;
                count -= half;
            } else {
                count = half;
            }
        }
        return J3DHermiteInterpolation(frame, data[0], data[1], data[2], data[3], data[4], data[5]);
    } else {
        count = table->mMaxFrame;
        if (data[(count - 1) * 4] <= frame) {
            return data[(count - 1) * 4 + 1];
        }
        while (count > 1) {
            half = count >> 1;
            index = half * 4;
            if (frame >= data[index]) {
                data += index;
                count -= half;
            } else {
                count = half;
            }
        }
        return J3DHermiteInterpolation(frame, data[0], data[1], data[3], data[4], data[5], data[6]);
    }
}

#pragma cplusplus reset

#ifndef J2D_DECLS_AT_TOP
#define GX_LOAD_INDX_A 0x20
#define GX_LOAD_INDX_B 0x28

static inline void J3DFifoLoadIndx(u8 cmd, u16 index, u16 addr) {
    GXWGFifo.u8 = cmd;
    GXWGFifo.u16 = index;
    GXWGFifo.u16 = addr;
}

typedef struct J3DTexCoordScaleInfo {
    /* 0x0 */ u16 mScaleS;
    /* 0x2 */ u16 mScaleT;
    /* 0x4 */ u16 mWrapS;
    /* 0x6 */ u16 mWrapT;
} J3DTexCoordScaleInfo; // size 0x8

typedef struct J3DSys {
    /* 0x000 */ Mtx mViewMtx;
    /* 0x030 */ u8 unk_0x30[0x4];
    /* 0x034 */ u32 mFlags;
    /* 0x038 */ struct J3DModel* mModel;
    /* 0x03C */ struct J3DMatPacket* mMatPacket;
    /* 0x040 */ struct J3DShapePacket* mShapePacket;
    /* 0x044 */ struct J3DShape* mShape;
    /* 0x048 */ struct J3DDrawBuffer* mDrawBuffer[2];
    /* 0x050 */ u32 mDrawMode;
    /* 0x054 */ u32 mMaterialMode;
    /* 0x058 */ struct J3DTexture* mTexture;
    /* 0x05C */ u8 unk_0x5C[0xA8];
    /* 0x104 */ Mtx* mModelDrawMtx;
    /* 0x108 */ f32 (*mModelNrmMtx)[3][3];
    /* 0x10C */ void* mVtxPos;
    /* 0x110 */ void* mVtxNrm;
    /* 0x114 */ void* mVtxCol;
    /* 0x118 */ f32* mNBTScale;
} J3DSys;

extern J3DTexCoordScaleInfo lbl_80536E3C[8]; /* J3DSys::sTexCoordScaleTable */

void fn_80046898(Mtx mtx); /* PSMTXIdentity */
void fn_800C19AC(void);    /* makeTexCoordTable */
void fn_800C1B0C(void);    /* makeAlphaCmpTable */
void fn_800C1C3C(void);    /* makeZModeTable */
void fn_800C1D74(void);    /* makeTevSwapTable */

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj; // size 0x20
#endif

void fn_8005B93C(u8 numTexGens);              /* GXSetNumTexGens */
void fn_8005C46C(GXCullMode mode);            /* GXSetCullMode */
void fn_8005C4B0(u8 enable);                  /* GXSetCoPlanar */
void fn_8005D1E8(s32 chan, J2DGXColor color); /* GXSetChanAmbColor */
void fn_8005D2D8(s32 chan, J2DGXColor color); /* GXSetChanMatColor */
void fn_8005D3C8(u8 numChans);                /* GXSetNumChans */
/* GXSetChanCtrl */
void fn_8005D404(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn);
/* GXInitTexObj */
void fn_8005D6E0(GXTexObj* obj, const void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap);
void fn_8005DC74(GXTexObj* obj, s32 mapID);   /* GXLoadTexObj */
void fn_8005F11C(u8 numStages);               /* GXSetNumTevStages */

extern J2DGXColor lbl_80539DB8; /* ColorBlack (inferred) */
extern J2DGXColor lbl_80539DBC; /* ColorWhite (inferred) */
extern u8 lbl_8049A380[0x10];   /* NullTexData (inferred) */
extern const f32 lbl_8049A3C0[2][3]; /* IndMtx (inferred) */

void fn_8005E8DC(s32 tevStage); /* GXSetTevDirect */
/* GXSetFog */
void fn_8005F144(s32 type, f32 startZ, f32 endZ, f32 nearZ, f32 farZ, J2DGXColor color);
void fn_8005F368(u8 enable, u16 center, const void* table);     /* GXSetFogRangeAdj */
void fn_8005F4E0(u32 updateEnable);                             /* GXSetColorUpdate */
void fn_8005F50C(u8 updateEnable);                              /* GXSetAlphaUpdate */
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable); /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                 /* GXSetZCompLoc */

/* J3DSys, names inferred from J3DGraphBase */
void fn_800BAEB8(J3DSys* self); /* reinitGenMode */
void fn_800BAF04(J3DSys* self); /* reinitLighting */
void fn_800BAFB0(J3DSys* self); /* reinitTransform */
void fn_800BB0B4(J3DSys* self); /* reinitTexture */
void fn_800BB158(J3DSys* self); /* reinitTevStages */
void fn_800BB460(J3DSys* self); /* reinitIndStages */
void fn_800BB558(J3DSys* self); /* reinitPixelProc */

/* J3DSys::J3DSys() */
J3DSys* fn_800BA544(J3DSys* self) {
    u32 i;

    fn_800C19AC();
    fn_800C1D74();
    fn_800C1B0C();
    fn_800C1C3C();
    self->mFlags = 0;
    fn_80046898(self->mViewMtx);
    self->mDrawMode = 1;
    self->mMaterialMode = 0;
    self->mModel = NULL;
    self->mShape = NULL;
    self->mDrawBuffer[0] = NULL;
    self->mDrawBuffer[1] = NULL;
    self->mTexture = NULL;
    self->mMatPacket = NULL;
    self->mShapePacket = NULL;
    self->mModelDrawMtx = NULL;
    self->mModelNrmMtx = NULL;
    self->mVtxPos = NULL;
    self->mVtxNrm = NULL;
    self->mVtxCol = NULL;
    for (i = 0; i < 8; i++) {
        lbl_80536E3C[i].mScaleS = 1;
        lbl_80536E3C[i].mScaleT = 1;
        lbl_80536E3C[i].mWrapS = 0;
        lbl_80536E3C[i].mWrapT = 0;
    }
    return self;
}

/* Loads a position matrix from the matrix array */
void fn_800BA658(void* self, s32 slot, u16 index) {
    J3DFifoLoadIndx(GX_LOAD_INDX_A, index, 0xB000 | (u16)(slot * 0xC));
}

/* Loads a 3x3 normal matrix from the matrix array */
void fn_800BA67C(void* self, s32 slot, u16 index) {
    J3DFifoLoadIndx(GX_LOAD_INDX_B, index, 0x8000 | (u16)(slot * 9 + 0x400));
}

void fn_800BAE5C(J3DSys* self) {
    fn_800BAEB8(self);
    fn_800BAF04(self);
    fn_800BAFB0(self);
    fn_800BB0B4(self);
    fn_800BB158(self);
    fn_800BB460(self);
    fn_800BB558(self);
}

void fn_800BAEB8(J3DSys* self) {
    fn_8005D3C8(0);
    fn_8005B93C(1);
    fn_8005F11C(1);
    fn_8005E8B8(0);
    fn_8005C46C(GX_CULL_BACK);
    fn_8005C4B0(0);
}

void fn_800BAF04(J3DSys* self) {
    fn_8005D404(4, 0, 0, 1, 0, 0, 2); /* GX_COLOR0A0, GX_SRC_REG, GX_SRC_VTX, GX_DF_NONE, GX_AF_NONE */
    fn_8005D404(5, 0, 0, 1, 0, 0, 2); /* GX_COLOR1A1 */
    fn_8005D1E8(4, lbl_80539DB8);
    fn_8005D1E8(5, lbl_80539DB8);
    fn_8005D2D8(4, lbl_80539DBC);
    fn_8005D2D8(5, lbl_80539DBC);
}

void fn_8005FE94(u32 id); /* GXSetCurrentMtx */
void fn_800BAFB0(J3DSys* self) {
    fn_8005FE94(0); /* GX_PNMTX0 */
    fn_8005B6BC(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8005B6BC(1, 1, 5, 0x3C, 0, 0x7D);
    fn_8005B6BC(2, 1, 6, 0x3C, 0, 0x7D);
    fn_8005B6BC(3, 1, 7, 0x3C, 0, 0x7D);
    fn_8005B6BC(4, 1, 8, 0x3C, 0, 0x7D);
    fn_8005B6BC(5, 1, 9, 0x3C, 0, 0x7D);
    fn_8005B6BC(6, 1, 10, 0x3C, 0, 0x7D);
    fn_8005B6BC(7, 1, 11, 0x3C, 0, 0x7D);
}

void fn_800BB0B4(J3DSys* self) {
    GXTexObj texObj;

    fn_8005D6E0(&texObj, lbl_8049A380, 4, 4, 3, 0, 0, 0); /* GX_TF_IA8, GX_CLAMP, GX_CLAMP */
    fn_8005DC74(&texObj, 0);
    fn_8005DC74(&texObj, 1);
    fn_8005DC74(&texObj, 2);
    fn_8005DC74(&texObj, 3);
    fn_8005DC74(&texObj, 4);
    fn_8005DC74(&texObj, 5);
    fn_8005DC74(&texObj, 6);
    fn_8005DC74(&texObj, 7);
}

void fn_800BB460(J3DSys* self) {
    u32 i;

    for (i = 0; i < 16; i++) {
        fn_8005E8DC(i);
    }
    fn_8005E7CC(0, 0, 0);
    fn_8005E7CC(1, 1, 1);
    fn_8005E7CC(2, 2, 2);
    fn_8005E7CC(3, 3, 3);
    fn_8005E688(0, 0, 0); /* GX_ITS_1, GX_ITS_1 */
    fn_8005E688(1, 0, 0);
    fn_8005E688(2, 0, 0);
    fn_8005E688(3, 0, 0);
    fn_8005E510(1, lbl_8049A3C0, 1); /* GX_ITM_0 */
    fn_8005E510(2, lbl_8049A3C0, 1); /* GX_ITM_1 */
    fn_8005E510(3, lbl_8049A3C0, 1); /* GX_ITM_2 */
}

void fn_800BB558(J3DSys* self) {
    fn_8005F48C(0, 4, 5, 0); /* GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR */
    fn_8005F4E0(1);
    fn_8005F50C(1);
    fn_8005F674(1);
    fn_8005F144(0, 0.0f, 1.0f, 0.1f, 1.0f, lbl_80539DB8); /* GX_FOG_NONE */
    fn_8005F368(0, 0, NULL);
    fn_8005F538(1, 3, 1); /* GX_LEQUAL */
    fn_8005F56C(1);
}

void fn_800BB5EC(void) {

}

