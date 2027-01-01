// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_804316EC UnkStruct_804316EC;

#pragma cplusplus on
struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

/* JUtility::TColor */
struct JUTColor : public GXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }
    void set(u32 color) { *(u32*)&r = color; }
    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

struct J2DWindow;
#pragma cplusplus reset
typedef struct JUTColor JUTColor;
typedef struct J2DWindow J2DWindow;

typedef struct UnkStruct_804522C8 {
    /* 0x00 */ u8 unk_0x00[0xFA];
    /* 0xFA */ s16 unk_0xFA;
} UnkStruct_804522C8;

typedef struct UnkStruct_80453848 {
    /* 0x00 */ u8 unk_0x00[0xD0];
    /* 0xD0 */ s32 unk_0xD0;
    /* 0xD4 */ u8 unk_0xD4[0xDC - 0xD4];
    /* 0xDC */ s32 unk_0xDC;
    /* 0xE0 */ u8 unk_0xE0[0xF4 - 0xE0];
    /* 0xF4 */ u32 unk_0xF4;
} UnkStruct_80453848;

extern UnkStruct_804316EC* lbl_8053AEC0;

void fn_804316EC(UnkStruct_804316EC*);
/* J2DWindow::setContentsColor */
void fn_800A0CE4(J2DWindow* self, JUTColor color0, JUTColor color1, JUTColor color2, JUTColor color3);

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;
typedef struct UnkStruct_80440EE8 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
} UnkStruct_80440EE8;

typedef struct UnkStruct_803B7B90 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ s32 unk_0xC;
} UnkStruct_803B7B90;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;


extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543DFC;
void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(s32, s32, f32, f32);

#pragma use_lmw_stmw on
#pragma cplusplus on
struct ResTIMG;
class JKRArchive;
class J2DAnmTextureSRTKey;
class J2DAnmTevRegKey;

/* Class, slot and member names follow JSystem (inferred) */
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
    /* 0x6C */ virtual void setAnimation(J2DAnmTextureSRTKey* anm);
    /* 0x70 */ virtual void setAnimation(J2DAnmTevRegKey* anm);
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ bool mVisible;
    /* 0xB1 */ u8 unk_0xB1;
    /* 0xB2 */ u8 mAlpha;
};

class J2DScreen {
public:
    J2DScreen(); /* fn_8009C4EC */

    /* 0x000 */ u8 unk_0x000[0x118];
}; /* size 0x118, a J2DPane too */

class J2DAnmTextureSRTKey {
public:
    /* 0x08 */ virtual ~J2DAnmTextureSRTKey();
    /* 0x0C */ virtual void searchUpdateMaterialID(J2DPane* screen);
};
class J2DAnmTevRegKey {
public:
    /* 0x08 */ virtual ~J2DAnmTevRegKey();
    /* 0x0C */ virtual void searchUpdateMaterialID(J2DPane* screen);
};

struct J2DContentsColor {
    /* 0x0 */ JUTColor mColor[4];
}; /* size 0x10, constructor fn_80453830 */

struct J2DWindow : public J2DPane {
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual bool setBlackWhite(JUTColor black, JUTColor white);
    /* 0xAC */ virtual JUTColor getBlack() const;
    /* 0xB0 */ virtual JUTColor getWhite() const;

    void getContentsColor(J2DContentsColor& colors) const {
        colors.mColor[0] = mContentsColor[0];
        colors.mColor[1] = mContentsColor[1];
        colors.mColor[2] = mContentsColor[2];
        colors.mColor[3] = mContentsColor[3];
    }
    void setContentsColor(J2DContentsColor colors) {
        fn_800A0CE4(this, colors.mColor[0], colors.mColor[1], colors.mColor[2], colors.mColor[3]);
    }

    /* 0x0B3 */ u8 unk_0x0B3[0x128 - 0xB3];
    /* 0x128 */ JUTColor mContentsColor[4];
}; /* only the start is known */

class J2DPicture : public J2DPane {
public:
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
    /* 0x134 */ virtual JUTColor getBlack() const;
    /* 0x138 */ virtual JUTColor getWhite() const;
};

struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

/* The pane tags; fn_8044D894 uses them too */
struct UnkPaneTags {
    /* 0x000 */ u64 mText[3];        /* Pcntn01, Psc01, Psg01 */
    /* 0x018 */ u64 mWindow[3];      /* Wcntn01, Wsc01, Wsg01 */
    /* 0x030 */ u64 mTextShadow[3];  /* Pcntnk01, Psck01, Psgk01 */
    /* 0x048 */ u64 unk_0x048[6];    /* Ps01 - Ps06 */
    /* 0x078 */ u64 unk_0x078[6];    /* Psk01 - Psk06 */
    /* 0x0A8 */ u64 unk_0x0A8[6];    /* Prs01 - Prs06 */
    /* 0x0D8 */ u64 unk_0x0D8[6];    /* Prsk01 - Prsk06 */
    /* 0x108 */ u64 unk_0x108[6];    /* Pts01 - Pts06 */
    /* 0x138 */ u64 unk_0x138[6];    /* Ptsk01 - Ptsk06 */
    /* 0x168 */ u64 unk_0x168[7];    /* Padhu12 - Padhu72 */
    /* 0x1A0 */ u64 unk_0x1A0[7];    /* Padvw11 - Padvw71 */
    /* 0x1D8 */ u64 unk_0x1D8[7];    /* Padvw12 - */
    /* 0x210 */ u64 unk_0x210[7];
    /* 0x248 */ u64 unk_0x248[4];
    /* 0x268 */ u64 unk_0x268[4];
    /* 0x288 */ u64 unk_0x288[4];
    /* 0x2A8 */ u64 unk_0x2A8[15];
}; /* size 0x320 */

/* The names that follow "kk_pCselect_01.bti" */
struct UnkFileNames {
    /* 0x00 */ char mCursor[0x14]; /* "kk_pCselect_01.bti" */
    /* 0x14 */ char mScreen[0xC];  /* "collect.blo" */
    /* 0x20 */ char mBtk01[0xC];   /* "collect.btk" */
    /* 0x2C */ char mBtk02[0x10];  /* "collect_02.btk" */
    /* 0x3C */ char mBtk03[0x10];  /* "collect_03.btk" */
    /* 0x4C */ char mBrk[0x10];    /* "collect.brk" */
}; /* size 0x5C */

/* A layout pane and its movement (see fn_80402E08). */
class UnkPane {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkPane();

    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x20 - 0x08];
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 mMoveTimer;
    /* 0x24 */ s16 mScaleTimer;
    /* 0x26 */ s16 mAlphaTimer;
    /* 0x28 */ u8 unk_0x28[0x2C - 0x28];
}; /* size 0x2C */

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
}; /* only the start is known */

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x4C];
    /* 0x04C */ JKRArchive* unk_0x04C;
    /* 0x050 */ u8 unk_0x050[0x118 - 0x50];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
}; /* only the start is known */

struct JPAEmitterManager;

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;

    void becomeInvalidEmitter() {
        mStatus |= 1;
        mMaxFrame = 1;
    }
}; /* only the start is known */

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
}; /* only the start is known */

/* The object lbl_8053AF40 points to; it's larger than this */
struct UnkClass_8045270C {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J2DPane* unk_0x04; /* screen */
    /* 0x08 */ UnkPane* unk_0x08;
    /* 0x0C */ UnkPane* unk_0x0C[15];
    /* 0x48 */ UnkPane* unk_0x48[3];
    /* 0x54 */ UnkPane* unk_0x54[3];
    /* 0x60 */ UnkPane* unk_0x60[3];
    /* 0x6C */ JPABaseEmitter* unk_0x6C[7];
    /* 0x88 */ JPABaseEmitter* unk_0x88[7];
    /* 0xA4 */ JPABaseEmitter* unk_0xA4[3];
    /* 0xB0 */ JPABaseEmitter* unk_0xB0[4];
    /* 0xC0 */ JPABaseEmitter* unk_0xC0[3];
    /* 0xCC */ void* unk_0xCC; /* animation data */
    /* 0xD0 */ J2DAnmTevRegKey* unk_0xD0;
    /* 0xD4 */ void* unk_0xD4; /* animation data */
    /* 0xD8 */ J2DAnmTextureSRTKey* unk_0xD8[4];
    /* 0xE8 */ void* unk_0xE8; /* animation data */
    /* 0xEC */ J2DAnmTextureSRTKey* unk_0xEC;
    /* 0xF0 */ void* unk_0xF0; /* animation data */
    /* 0xF4 */ J2DAnmTextureSRTKey* unk_0xF4;
    /* 0xF8 */ s16 unk_0xF8; /* index into unk_0x108 */
    /* 0xFA */ s16 unk_0xFA;
    /* 0xFC */ s16 unk_0xFC;
    /* 0xFE */ s16 unk_0xFE;
    /* 0x100 */ u8 unk_0x100[0x108 - 0x100];
    /* 0x108 */ f32 unk_0x108[3];
    /* 0x114 */ f32 unk_0x114;
    /* 0x118 */ f32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x120 - 0x11C];
    /* 0x120 */ s32 unk_0x120;
    /* 0x124 */ s32 unk_0x124;
    /* 0x128 */ s32 unk_0x128;
    /* 0x12C */ s32 unk_0x12C;
    /* 0x130 */ s16 unk_0x130;
    /* 0x132 */ s16 unk_0x132;
    /* 0x134 */ s16 unk_0x134;
    /* 0x136 */ u8 unk_0x136;
    /* 0x137 */ u8 unk_0x137;
    /* 0x138 */ u8 unk_0x138;
    /* 0x139 */ u8 unk_0x139;
    /* 0x13A */ u8 unk_0x13A;
    /* 0x13B */ u8 unk_0x13B;
    /* 0x13C */ u8 unk_0x13C;
    /* 0x13D */ u8 unk_0x13D;
    /* 0x13E */ u8 unk_0x13E;
    /* 0x13F */ u8 unk_0x13F;
    /* 0x140 */ s32 unk_0x140;
    /* selected, not selected: */
    /* 0x144 */ JUTColor mWindowBlack[2];
    /* 0x14C */ JUTColor mWindowWhite[2];
    /* 0x154 */ JUTColor mTextBlack[2];
    /* 0x15C */ JUTColor mTextWhite[2];
    /* 0x164 */ J2DContentsColor mWindowColor[2];
    /* 0x184 */ s32 unk_0x184;
};

extern "C" {
extern const char lbl_80491400[17]; /* "kk_pYback_01.bti" */
extern const char lbl_80491414[0x5C]; /* "kk_pCselect_01.bti" and the rest of UnkFileNames */
extern const UnkPaneTags lbl_80490FC8;

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void fn_8009711C(s32* color);                                                /* JUtility::TColor::TColor */
void fn_80453830(UnkStruct_803B7B90* self);                                  /* J2DContentsColor's constructor */
TBox2* fn_80095FB4(J2DPane* self);                                           /* J2DPane::getGlbBounds */
bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
void* fn_800A4994(const void* data);                                         /* J2DAnmLoaderDataBase::load */
void fn_80402F04(UnkPane* self, J2DPane* pane);
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80543DF8; /* 300.0f */
extern const f32 lbl_80543E18; /* -480.0f */

void fn_80402E08(UnkPane* self, f32 x, f32 y);
void* fn_80403084(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x4C */
void* fn_804030C4(u32 type, const char* name); /* gets a resource from the archive */
void fn_804310CC(UnkStruct_804316EC* self);
void fn_8044D894(UnkClass_8045270C* self);

extern u8 lbl_804B1D58[]; /* UnkClass_8045270C vtable */
extern UnkClass_8045270C* lbl_8053AF40; /* the only instance */
extern void* lbl_8053AF80; /* sound manager */

void fn_80459274(void* self);
void dtor_80084580(void* ptr); /* operator delete */
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
}

/* Same code as fn_8044C968 */
static inline void resetPanes(UnkClass_8045270C* self) {
    for (s32 i = 0; i < 3; i++) {
        fn_80402E08(self->unk_0x48[i], lbl_80543DF8, lbl_80543DFC);
        fn_80402E08(self->unk_0x60[i], lbl_80543DF8, lbl_80543DFC);
        self->unk_0x48[i]->unk_0x20 = 0;
        self->unk_0x60[i]->unk_0x20 = 0;
        self->unk_0x48[i]->mPane->setAlpha(0);
        self->unk_0x48[i]->mAlphaTimer = 0;
        self->unk_0x54[i]->mPane->setAlpha(0);
        self->unk_0x54[i]->mAlphaTimer = 0;
        self->unk_0x60[i]->mPane->setAlpha(0);
        self->unk_0x60[i]->mAlphaTimer = 0;
    }

    self->unk_0x04->search('Pcul01')->move(lbl_80543DF8 + self->unk_0x114, self->unk_0x118 + self->unk_0x108[self->unk_0xF8]);
    self->unk_0x04->search('Pcul01')->setAlpha(0);
    self->unk_0x132 = 0;
    self->unk_0xFE = 0;
    self->unk_0xFA = 2;
}

static inline void deleteEmitters(UnkClass_8045270C* self) {
    for (s32 i = 0; i < 7; i++) {
        if (self->unk_0x6C[i] != NULL) {
            self->unk_0x6C[i]->becomeInvalidEmitter();
            self->unk_0x6C[i] = 0;
        }
        if (self->unk_0x88[i] != NULL) {
            self->unk_0x88[i]->becomeInvalidEmitter();
            self->unk_0x88[i] = 0;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (self->unk_0xB0[i] != NULL) {
            self->unk_0xB0[i]->becomeInvalidEmitter();
            self->unk_0xB0[i] = 0;
        }
    }
    for (s32 i = 0; i < 3; i++) {
        if (self->unk_0xA4[i] != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
            fn_800EC240(manager, self->unk_0xA4[i]);
            self->unk_0xA4[i] = 0;
        }
        if (self->unk_0xC0[i] != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
            fn_800EC240(manager, self->unk_0xC0[i]);
            self->unk_0xC0[i] = 0;
        }
    }
}
#pragma cplusplus reset

void fn_804522C8(UnkStruct_804522C8* self) {
    if (self->unk_0xFA == 7 || self->unk_0xFA == 8 || self->unk_0xFA == 9) {
        fn_804316EC(lbl_8053AEC0);
    }
}

void fn_80452308(UnkStruct_80440EE8* arg0) {
    fn_8013B490(lbl_8053AB10);
    fn_8009D340(arg0->unk_0x04, lbl_8053AB10->unk_0x10, lbl_80543DFC, lbl_80543DFC);
}

#pragma cplusplus on
extern "C" void fn_80452350(UnkClass_8045270C* self) {
    fn_804310CC(lbl_8053AEC0);
    self->unk_0xF8 = 0;
    self->unk_0xFE = 0;
    resetPanes(self);
    self->unk_0xFC = 0;

    self->unk_0x08->mPane->setAlpha(0);
    self->unk_0x08->mAlphaTimer = 0;
    for (s32 i = 0; i < 15; i++) {
        fn_80402E08(self->unk_0x0C[i], lbl_80543DFC, lbl_80543E18);
        self->unk_0x0C[i]->mMoveTimer = 0;
    }

    if (lbl_8053AAF8->unk_0x7F != 0 &&
        ((lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 2) ||
         (lbl_80529DEC.unk_0x118 == 1 && lbl_80529DEC.unk_0x11C == 2) ||
         (lbl_80529DEC.unk_0x118 == 2 && lbl_80529DEC.unk_0x11C == 2) ||
         (lbl_80529DEC.unk_0x118 == 3 && lbl_80529DEC.unk_0x11C == 2) ||
         (lbl_80529DEC.unk_0x118 == 4 && lbl_80529DEC.unk_0x11C == 2) ||
         (lbl_80529DEC.unk_0x118 == 5 && lbl_80529DEC.unk_0x11C == 2) ||
         (lbl_80529DEC.unk_0x118 == 6 && lbl_80529DEC.unk_0x11C == 2) ||
         (lbl_80529DEC.unk_0x118 == 7 && lbl_80529DEC.unk_0x11C == 1))) {
        const ResTIMG* timg = (const ResTIMG*)fn_804030C4('TIMG', lbl_80491400);
        ((J2DPicture*)self->unk_0x04->search('Psc01'))->changeTexture(timg, 0);
    } else {
        const ResTIMG* timg = (const ResTIMG*)fn_80403084('TIMG', lbl_80491414);
        ((J2DPicture*)self->unk_0x04->search('Psc01'))->changeTexture(timg, 0);
    }

    fn_8044D894(self);
    self->unk_0x184 = 9;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_8045270C* fn_8045270C(UnkClass_8045270C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1D58;
        fn_80459274(lbl_8053AF80);
        deleteEmitters(self);
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0xD8[i];
            self->unk_0xD8[i] = 0;
        }
        delete self->unk_0xEC;
        self->unk_0xEC = 0;
        delete self->unk_0xF4;
        self->unk_0xF4 = 0;
        delete self->unk_0xD0;
        self->unk_0xD0 = 0;
        delete self->unk_0x08;
        self->unk_0x08 = 0;
        for (s32 i = 0; i < 15; i++) {
            delete self->unk_0x0C[i];
            self->unk_0x0C[i] = 0;
        }
        for (s32 i = 0; i < 3; i++) {
            delete self->unk_0x48[i];
            self->unk_0x48[i] = 0;
            delete self->unk_0x54[i];
            self->unk_0x54[i] = 0;
            delete self->unk_0x60[i];
            self->unk_0x60[i] = 0;
        }
        lbl_8053AF40 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

void fn_80453830(UnkStruct_803B7B90* self) {
    self->unk_0x0 = -1;
    self->unk_0x4 = -1;
    self->unk_0x8 = -1;
    self->unk_0xC = -1;
}

BOOL fn_80453848(UnkStruct_80453848* self) {
    BOOL result = FALSE;

    if ((self->unk_0xF4 & 8) && self->unk_0xD0 + self->unk_0xDC == 0) {
        result = TRUE;
    }
    return result;
}

void fn_80453874(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80453884(J2DWindow* window, const JUTColor* __restrict colors) {
    fn_800A0CE4(window, colors[0], colors[1], colors[2], colors[3]);
}

