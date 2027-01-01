// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

struct JUTColor : public GXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }
    void set(u32 color) { *(u32*)&r = color; }
};

struct ResTIMG;
class JKRArchive;
class JPABaseEmitter;
class J2DAnmTransform;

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
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void setAnimation(J2DAnmTransform* anm);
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

    void hide() { mVisible = false; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ bool mVisible;
    /* 0xB1 */ u8 unk_0xB1;
    /* 0xB2 */ u8 mAlpha;
};

class J2DPicture {
public:
    J2DPicture(const ResTIMG* img); /* fn_80097800 */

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
    /* 0x10C */ virtual void unkVirtual_0x10C();
    /* 0x110 */ virtual void unkVirtual_0x110();
    /* 0x114 */ virtual void unkVirtual_0x114();
    /* 0x118 */ virtual void unkVirtual_0x118();
    /* 0x11C */ virtual void unkVirtual_0x11C();
    /* 0x120 */ virtual void unkVirtual_0x120();
    /* 0x124 */ virtual void unkVirtual_0x124();
    /* 0x128 */ virtual void unkVirtual_0x128();
    /* 0x12C */ virtual void unkVirtual_0x12C();
    /* 0x130 */ virtual bool setBlackWhite(JUTColor black, JUTColor white);

    /* 0x004 */ u8 unk_0x004[0x164];
}; // size 0x168

class J2DScreen {
public:
    J2DScreen(); /* fn_8009C4EC */

    J2DPane* search(u64 tag) { return ((J2DPane*)this)->search(tag); }

    /* 0x000 */ u8 unk_0x000[0x118];
}; // size 0x118

/* The game over screen, same class as in text_80439B28.c (its destructor) */
class UnkStruct_8053AEC8 {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ J2DAnmTransform* mAnimation;
    /* 0x0C */ JPABaseEmitter* unk_0x0C[8];
    /* 0x2C */ JPABaseEmitter* unk_0x2C;
    /* 0x30 */ JPABaseEmitter* unk_0x30;
    /* 0x34 */ J2DPicture* mBlackPicture;
    /* 0x38 */ s32 unk_0x38;
    /* 0x3C */ s32 unk_0x3C;
    /* 0x40 */ u8 unk_0x40;
    /* 0x41 */ u8 mBlackAlpha;
    /* 0x42 */ u8 unk_0x42;
    /* 0x44 */ s32 unk_0x44;
    /* 0x48 */ s32 unk_0x48;
    /* 0x4C */ f32 unk_0x4C;
    /* 0x50 */ f32 unk_0x50;
    /* 0x54 */ s16 unk_0x54;
    /* 0x56 */ s16 unk_0x56;
    /* 0x58 */ u8 unk_0x58;
    /* 0x59 */ u8 unk_0x59;
    /* 0x5A */ u8 unk_0x5A;
    /* 0x5B */ u8 unk_0x5B;
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5D */ u8 unk_0x5D;
    /* 0x5E */ u8 unk_0x5E;
    /* 0x5F */ u8 unk_0x5F;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ JKRArchive* unk_0x4C;
};

/* The file's constants and strings */
struct UnkStruct_8048F6D0 {
    /* 0x00 */ s32 unk_0x00[3];   /* 100, 200, 300 */
    /* 0x0C */ char mScreenName[0x10];    /* "gameover.blo" */
    /* 0x1C */ char mAnimationName[0x10]; /* "gameover.bck" */
    /* 0x2C */ char mBlackName[0x14];     /* "kk_black.bti" */
};

extern "C" {
extern u8 lbl_804B17A0[]; /* UnkStruct_8053AEC8 vtable */
extern const UnkStruct_8048F6D0 lbl_8048F6D0;
extern const char lbl_8048F6DC[] = "gameover.blo";
extern const char lbl_8048F6EC[] = "gameover.bck";
extern const char lbl_8048F6FC[] = "kk_black.bti";
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AEC8* lbl_8053AEC8; /* the current instance */
extern const f32 lbl_80543C40;
extern const f32 lbl_80543C44;

bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
J2DAnmTransform* fn_800A4994(const void* data); /* J2DAnmLoaderDataBase::load */
void* fn_80403084(u32 type, const char* name);  /* gets a resource from the archive at lbl_80529DEC + 0x4C */
void* fn_804030C4(u32 type, const char* name);  /* gets a resource from the archive */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AEC8* fn_80439C78(UnkStruct_8053AEC8* self) {
    self->vtable = lbl_804B17A0;
    lbl_8053AEC8 = self;

    self->mScreen = new J2DScreen();
    fn_8009C69C(self->mScreen, lbl_8048F6D0.mScreenName, 0x1100000, lbl_80529DEC.unk_0x4C);

    /* The original has the SDK's inline OSInitFastCast (GQR2-5 setup) here */
    self->mAnimation = fn_800A4994(fn_80403084('SCRN', lbl_8048F6D0.mAnimationName));
    self->mScreen->search('Ndata01')->setAnimation(self->mAnimation);

    self->unk_0x3C = 0;
    for (int i = 0; i < 8; i++) {
        self->unk_0x0C[i] = 0;
    }
    self->unk_0x2C = 0;
    self->unk_0x30 = 0;

    const ResTIMG* img = (const ResTIMG*)fn_804030C4('TIMG', lbl_8048F6D0.mBlackName);
    self->mBlackPicture = new J2DPicture(img);
    self->mBlackPicture->setBlackWhite(JUTColor(0x000000FF), JUTColor(0));

    self->unk_0x4C = lbl_80543C40;
    self->unk_0x50 = lbl_80543C44;
    self->unk_0x54 = 0;
    self->unk_0x56 = 0;
    self->unk_0x40 = 0;
    self->unk_0x42 = 0;
    self->mScreen->search('Pblk')->hide();
    self->mBlackAlpha = self->mScreen->search('Pblk')->mAlpha;
    self->unk_0x5B = 0;
    self->unk_0x44 = -1;
    self->unk_0x48 = 0;
    self->unk_0x58 = 0;
    self->unk_0x59 = 255;
    self->unk_0x5A = 255;
    self->unk_0x38 = 0;
    self->unk_0x5C = 0;
    self->unk_0x5D = 0;
    self->unk_0x5E = 0;
    self->unk_0x5F = 0;
    return self;
}
#pragma cplusplus reset
