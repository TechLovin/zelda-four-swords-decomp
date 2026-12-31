// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class JKRArchive;
class J2DScreen;
class UnkPane;

/* Class, slot and parameter names follow JSystem (inferred) */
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

    /* 0x04 */ u8 unk_0x04[0xAE];
    /* 0xB2 */ u8 mAlpha;
};

extern "C" {
extern void* lbl_804AF86C[];      /* UnkPane vtable */
extern void* lbl_804B1988[];      /* UnkClass_80440C6C vtable */
extern const u64 lbl_8048FAA8[7]; /* Pba04, Pba03, Pba02, Pba01, Pbb03, Pbb02, Pbb01 */
extern const char lbl_8048FAE0[]; /* "button.blo" */

void* fn_80084370(u32 size);                                                         /* operator new */
J2DScreen* fn_8009C4EC(J2DScreen* self);                                             /* J2DScreen constructor */
bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
void fn_80402F04(UnkPane* self, J2DPane* pane);
}

class J2DScreen {
public:
    /* new J2DScreen() */
    static J2DScreen* create() {
        J2DScreen* screen = (J2DScreen*)fn_80084370(sizeof(J2DScreen));
        if (screen != NULL) {
            fn_8009C4EC(screen);
        }
        return screen;
    }

    J2DPane* search(u64 tag) { return ((J2DPane*)this)->search(tag); }

    /* 0x000 */ u8 unk_0x000[0x118];
}; // size 0x118

class UnkPane {
public:
    UnkPane() { mVtable = lbl_804AF86C; }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 unk_0x08[6];
    /* 0x20 */ s16 unk_0x20[4];
    /* 0x28 */ u8 mAlpha;
}; // size 0x2C

/* Same class as UnkClass_80440C6C (text_80440C6C.c) */
class UnkClass_80440C6C {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ UnkPane* unk_0x08;
    /* 0x0C */ u8 mPaneAlpha[7];
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ JKRArchive* unk_0x20;
};

extern "C" UnkStruct_80529DEC lbl_80529DEC;
extern "C" UnkClass_80440C6C* lbl_8053AED8; /* the current instance */
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_80440C6C* fn_80440FDC(UnkClass_80440C6C* self) {
    s32 i;
    J2DScreen* screen;

    self->mVtable = lbl_804B1988;
    lbl_8053AED8 = self;

    screen = (J2DScreen*)fn_80084370(sizeof(J2DScreen));
    if (screen != NULL) {
        fn_8009C4EC(screen);
    }
    self->mScreen = screen;
    fn_8009C69C(self->mScreen, lbl_8048FAE0, 0x1100000, lbl_80529DEC.unk_0x20);

    self->unk_0x08 = new UnkPane();
    fn_80402F04(self->unk_0x08, self->mScreen->search(0x4E646174613031ULL)); /* Ndata01 */

    for (i = 0; i < 7; i++) {
        self->mPaneAlpha[i] = self->mScreen->search(lbl_8048FAA8[i])->mAlpha;
    }
    return self;
}
#pragma cplusplus reset
