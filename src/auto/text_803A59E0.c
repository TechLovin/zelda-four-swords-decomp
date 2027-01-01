// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
class JKRArchive;
class JKRHeap;
class J3DModel;
struct ResTIMG;
struct JPABaseEmitter;

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

/* JUtility::TColor */
struct JUTColor : public GXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }
    JUTColor(u32 color) { set(color); }
    void set(u32 color) { *(u32*)&r = color; }
    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

class J2DAnmTransform;

class J2DPane {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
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
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void setAnimation(J2DAnmTransform* anm);
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();

    void hide() { mVisible = false; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ bool mVisible;
    /* 0xB1 */ u8 unk_0xB1;
    /* 0xB2 */ u8 mAlpha;
    /* 0xB3 */ u8 unk_0xB3[0x100 - 0xB3];
}; /* size 0x100 */

class J2DScreen : public J2DPane {
public:
    J2DScreen(); /* fn_8009C4EC */

    /* 0x100 */ u8 unk_0x100[0x118 - 0x100];
}; /* size 0x118 */

class J2DPicture : public J2DPane {
public:
    J2DPicture(const ResTIMG* img); /* fn_80097800 */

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
    /* 0x114 */ virtual void unkVirtual_0x114();
    /* 0x118 */ virtual void unkVirtual_0x118();
    /* 0x11C */ virtual void unkVirtual_0x11C();
    /* 0x120 */ virtual void unkVirtual_0x120();
    /* 0x124 */ virtual void unkVirtual_0x124();
    /* 0x128 */ virtual void setBlack(JUTColor black);
    /* 0x12C */ virtual void setWhite(JUTColor white);
    /* 0x130 */ virtual bool setBlackWhite(JUTColor black, JUTColor white);

    /* 0x100 */ u8 unk_0x100[0x168 - 0x100];
}; /* size 0x168 */

/* J3DAnmTextureSRTKey and J3DAnmTevRegKey */
struct J3DAnmBase {
    void setFrame(f32 frame) { mFrame = frame; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[4];
    /* 0x08 */ f32 mFrame;
}; /* only the start is known */
struct J3DAnmTextureSRTKey : public J3DAnmBase {};
struct J3DAnmTevRegKey : public J3DAnmBase {};

/* The names that follow those of text_803A5380.c */
struct UnkTitleFileNames {
    /* 0x000 */ u8 unk_0x000[0x164];
    /* 0x164 */ char mScreen[0xC];            /* "title.blo" */
    /* 0x170 */ char mAnimation[0xC];         /* "title.btk" */
    /* 0x17C */ char mController[0x14];       /* "kk_titleCon_01.bti" */
    /* 0x190 */ char mProgressiveChoice[0x18]; /* "progressive_choice.bti" */
    /* 0x1A8 */ char mProgressiveInter[0x18]; /* "progressive_inter.bti" */
    /* 0x1C0 */ char mProgressivePro[0x14];   /* "progressive_pro.bti" */
    /* 0x1D4 */ char mProgressiveYes[0x14];   /* "progressive_yes.bti" */
    /* 0x1E8 */ char mProgressiveNo[0x14];    /* "progressive_no.bti" */
    /* 0x1FC */ char mBlack[0x10];            /* "kk_black.bti" */
};

/* The files of one of the title's clouds */
struct UnkCloudFileNames {
    /* 0x0 */ const char* mModel; /* .bmd */
    /* 0x4 */ const char* mSrtAnm; /* .btk */
    /* 0x8 */ const char* mRegAnm; /* .brk */
}; /* size 0xC */

struct UnkStruct_802F9714 {
    /* 0x0000 */ u8 unk_0x0000[0x2364];
    /* 0x2364 */ u8 unk_0x2364;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_802F9714* unk_0x20;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[8];
    /* 0x008 */ JKRHeap* unk_0x008;
    /* 0x00C */ u8 unk_0x00C[0x24 - 0xC];
    /* 0x024 */ JKRArchive* unk_0x024;
    /* 0x028 */ u8 unk_0x028[0x249 - 0x28];
    /* 0x249 */ u8 unk_0x249;
    /* 0x24A */ u8 unk_0x24A[0x250 - 0x24A];
    /* 0x250 */ u8 unk_0x250;
    /* 0x251 */ u8 unk_0x251[0x354 - 0x251];
}; /* size 0x354 */

extern "C" {
extern const UnkTitleFileNames lbl_80475F58;
extern UnkCloudFileNames lbl_804AF7D8[6];
extern u8 lbl_804AF820[]; /* UnkStruct_803A56C4 vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern JKRHeap* lbl_8053A8AC; /* JKRHeap::sCurrentHeap */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805432E0; /* 0.0f */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_800832A0(const char* name, JKRArchive* archive);                    /* JKRFileLoader::getGlbResource */
JKRHeap* fn_8008382C(JKRHeap* self);                                         /* JKRHeap::becomeCurrentHeap */
s32 fn_80083A68(JKRHeap* heap);                                              /* JKRHeap::getTotalFreeSize */
JKRHeap* fn_80084BAC(u32 size, JKRHeap* parent, bool errorFlag);             /* JKRSolidHeap::create */
s32 fn_80084D84(JKRHeap* self);                                              /* JKRSolidHeap::adjustSize */
bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
J2DAnmTransform* fn_800A4994(const void* data);                              /* J2DAnmLoaderDataBase::load */
/* Loads a model and its animations */
void fn_8016A3BC(JKRArchive* archive, const char* modelName, const char* srtName0, const char* srtName1,
                 const char* regName0, const char* regName1, u32 flags, JKRHeap* heap, J3DModel** model,
                 J3DAnmTextureSRTKey** srtAnm0, J3DAnmTextureSRTKey** srtAnm1, J3DAnmTevRegKey** regAnm0,
                 J3DAnmTevRegKey** regAnm1);
void fn_8016FDE0(void);                        /* UnkStruct_803A56C4_0x90's constructor */
void* fn_804030C4(u32 type, const char* name); /* these three get a resource from an archive */
void* fn_80403204(u32 type, const char* name);
void* fn_80403244(u32 type, const char* name);
void* fn_80428030(void* self);                                        /* MovieThreads' constructor */
void* fn_804578F4(void* self, const void* pos, s32 arg2, s32 arg3); /* constructor */
}

void* operator new(u32 size); /* fn_80084370 */

/* The object that fn_80428030 constructs */
class UnkClass_80428030 {
public:
    UnkClass_80428030() { fn_80428030(this); }

    /* 0x00 */ u8 unk_0x00[0x1C];
}; /* size 0x1C */

/* Sound object */
class UnkClass_804578F4 {
public:
    UnkClass_804578F4(const void* pos, s32 arg1, s32 arg2) { fn_804578F4(this, pos, arg1, arg2); }

    /* 0x00 */ u8 unk_0x00[0x5C];
}; /* size 0x5C */

struct UnkStruct_803A56C4_0x90 {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ UnkClass_804578F4* unk_0x18;
}; /* size 0x1C */

/* The title screen; destructor: fn_803A56C4 */
struct UnkStruct_803A56C4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ J2DScreen* mScreen;
    /* 0x008 */ J2DPicture* mControllerPicture;
    /* 0x00C */ J2DPicture* mChoicePicture;
    /* 0x010 */ J2DPicture* mInterPicture;
    /* 0x014 */ J2DPicture* mProPicture;
    /* 0x018 */ J2DPicture* mYesPicture;
    /* 0x01C */ J2DPicture* mNoPicture;
    /* 0x020 */ J2DPicture* mBlackPicture;
    /* 0x024 */ J2DAnmTransform* mAnimation;
    /* 0x028 */ JPABaseEmitter* unk_0x028[3];
    /* 0x034 */ JPABaseEmitter* unk_0x034[4];
    /* 0x044 */ JPABaseEmitter* unk_0x044;
    /* 0x048 */ UnkClass_80428030* unk_0x048;
    /* 0x04C */ f32 unk_0x04C;
    /* 0x050 */ f32 unk_0x050;
    /* 0x054 */ s32 unk_0x054;
    /* 0x058 */ s32 unk_0x058;
    /* 0x05C */ s32 unk_0x05C;
    /* 0x060 */ s32 unk_0x060;
    /* 0x064 */ s32 unk_0x064;
    /* 0x068 */ s16 unk_0x068;
    /* 0x06A */ s16 unk_0x06A;
    /* 0x06C */ s16 unk_0x06C;
    /* 0x06E */ s16 unk_0x06E;
    /* 0x070 */ s16 unk_0x070;
    /* 0x072 */ s16 unk_0x072;
    /* 0x074 */ s16 unk_0x074;
    /* 0x076 */ s16 unk_0x076;
    /* 0x078 */ s16 unk_0x078;
    /* 0x07A */ s16 unk_0x07A;
    /* 0x07C */ s16 unk_0x07C;
    /* 0x07E */ s16 unk_0x07E;
    /* 0x080 */ s16 unk_0x080;
    /* 0x082 */ s16 unk_0x082;
    /* 0x084 */ s32 unk_0x084;
    /* 0x088 */ s32 unk_0x088;
    /* 0x08C */ u8 unk_0x08C;
    /* 0x090 */ UnkStruct_803A56C4_0x90 unk_0x090[4];
    /* 0x100 */ JKRHeap* mHeap;
    /* 0x104 */ J3DModel* mCloudModel[6];
    /* 0x11C */ J3DAnmTextureSRTKey* mCloudSrtAnm[6];
    /* 0x134 */ J3DAnmTevRegKey* mCloudRegAnm[6];
    /* 0x14C */ u8 unk_0x14C;
    /* 0x14D */ u8 unk_0x14D;
    /* 0x14E */ u8 mText1Alpha;
    /* 0x14F */ u8 mText2Alpha;
    /* 0x150 */ u8 unk_0x150;
    /* 0x154 */ s32 unk_0x154;
}; /* size 0x158 */

extern "C" UnkStruct_803A56C4* lbl_8053AD88; /* the only instance */

static inline J2DPicture* createPicture(const void* img) {
    return new J2DPicture((const ResTIMG*)img);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_803A56C4* fn_803A59E0(UnkStruct_803A56C4* self) {
    const UnkTitleFileNames* names = &lbl_80475F58;

    self->vtable = lbl_804AF820;
    fn_80066FFC(self->unk_0x090, (void*)fn_8016FDE0, 0, sizeof(UnkStruct_803A56C4_0x90), 4);
    fn_80083A68(lbl_80529DEC.unk_0x008);
    lbl_8053AD88 = self;

    self->mScreen = new J2DScreen();
    fn_8009C69C(self->mScreen, names->mScreen, 0x1100000, lbl_80529DEC.unk_0x024);
    self->mAnimation = fn_800A4994(fn_800832A0(names->mAnimation, lbl_80529DEC.unk_0x024));
    self->mScreen->setAnimation(self->mAnimation);
    self->mScreen->search('Pcmark')->mVisible = false;
    self->mText1Alpha = self->mScreen->search('prsstrt1')->mAlpha;
    self->mText2Alpha = self->mScreen->search('prsstrt2')->mAlpha;

    ResTIMG* img = (ResTIMG*)fn_80403204('TIMG', names->mController);
    self->mControllerPicture = new J2DPicture(img);
    self->unk_0x048 = new UnkClass_80428030();
    self->mChoicePicture = createPicture(fn_80403244('TIMG', names->mProgressiveChoice));
    self->mInterPicture = createPicture(fn_80403244('TIMG', names->mProgressiveInter));
    self->mProPicture = createPicture(fn_80403244('TIMG', names->mProgressivePro));
    self->mYesPicture = createPicture(fn_80403244('TIMG', names->mProgressiveYes));
    self->mNoPicture = createPicture(fn_80403244('TIMG', names->mProgressiveNo));
    self->mBlackPicture = createPicture(fn_804030C4('TIMG', names->mBlack));
    self->mBlackPicture->setBlackWhite(JUTColor(8, 24, 40, 255), JUTColor(0, 0, 0, 0));

    if (lbl_80529DEC.unk_0x249 != 0) {
        self->unk_0x068 = 0;
    } else {
        self->unk_0x068 = 255;
    }
    self->unk_0x150 = 0;

    JKRHeap* heap = lbl_8053A8AC;
    self->mHeap = fn_80084BAC(0x80000, heap, false);
    fn_8008382C(self->mHeap);
    for (s32 i = 0; i < 6; i++) {
        fn_8016A3BC(lbl_80529DEC.unk_0x024, lbl_804AF7D8[i].mModel, lbl_804AF7D8[i].mSrtAnm, 0,
                    lbl_804AF7D8[i].mRegAnm, 0, 0x10240000, self->mHeap, &self->mCloudModel[i],
                    &self->mCloudSrtAnm[i], 0, &self->mCloudRegAnm[i], 0);
        if (self->mCloudSrtAnm[i] != NULL) {
            self->mCloudSrtAnm[i]->setFrame(lbl_805432E0);
        }
        if (self->mCloudRegAnm[i] != NULL) {
            self->mCloudRegAnm[i]->setFrame(lbl_805432E0);
        }
    }
    fn_80084D84(self->mHeap);
    fn_8008382C(heap);

    for (s32 i = 0; i < 4; i++) {
        self->unk_0x090[i].unk_0x18 = new UnkClass_804578F4(0, 0, 8);
    }

    self->unk_0x14C = 0;
    self->unk_0x050 = lbl_805432E0;
    self->unk_0x04C = lbl_805432E0;
    self->unk_0x06E = 0;
    self->unk_0x072 = 0;
    self->unk_0x07A = 0;
    self->unk_0x07E = 0;
    self->unk_0x14D = 0;
    self->unk_0x074 = 0;
    self->unk_0x076 = 0;
    self->unk_0x078 = 0;
    self->unk_0x058 = 0;
    self->unk_0x060 = 0;
    self->unk_0x064 = 0;
    self->unk_0x06C = 0;
    self->unk_0x05C = 0;
    self->unk_0x07C = 0;
    self->unk_0x080 = 0;
    self->unk_0x082 = 60;
    for (s32 i = 0; i < 3; i++) {
        self->unk_0x028[i] = 0;
    }
    for (s32 i = 0; i < 4; i++) {
        self->unk_0x034[i] = 0;
    }
    self->unk_0x044 = 0;
    lbl_8053AB10->unk_0x20->unk_0x2364 = 1;
    lbl_80529DEC.unk_0x250 = 0;
    return self;
}
#pragma cplusplus reset
