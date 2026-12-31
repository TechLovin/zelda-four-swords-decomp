// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
class JKRArchive;
class J2DScreen;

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
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

class UnkPane;

extern "C" {
extern void* lbl_804AF86C[]; /* UnkPane vtable */
extern void* lbl_804B1C20[]; /* UnkKokkoScreen vtable */
extern const u64 lbl_80490410[4][2][7]; /* pane tags: player, side */
extern const char lbl_80490698[];       /* "mg_kokko.blo" */

void* fn_80084370(u32 size);                                                         /* operator new */
void fn_8009C4EC(J2DScreen* self);                                                   /* J2DScreen::J2DScreen */
bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
void fn_80402F04(UnkPane* self, J2DPane* pane);
}

class J2DScreen {
public:
    static J2DScreen* construct(void* screen) {
        if (screen != 0) {
            fn_8009C4EC((J2DScreen*)screen);
        }
        return (J2DScreen*)screen;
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

class UnkKokkoScreen {
public:
    void createPanes() {
        for (s32 i = 0; i < 4; i++) {
            unk_0x08[i] = new UnkPane();
            fn_80402F04(unk_0x08[i], mScreen->search(lbl_80490410[i][0][6]));

            unk_0x18[i] = new UnkPane();
            fn_80402F04(unk_0x18[i], mScreen->search(lbl_80490410[i][1][6]));
        }
    }

    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ UnkPane* unk_0x08[4];
    /* 0x18 */ UnkPane* unk_0x18[4];
    /* 0x28 */ u8 unk_0x28;
    /* 0x29 */ u8 unk_0x29;
    /* 0x2A */ u8 unk_0x2A;
    /* 0x2B */ u8 unk_0x2B;
    /* 0x2C */ u8 unk_0x2C;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ JKRArchive* mArchive;
};

extern "C" UnkStruct_80529DEC lbl_80529DEC;
extern "C" UnkKokkoScreen* lbl_8053AF08;
#pragma cplusplus reset

#pragma exceptions on
#pragma cplusplus on
extern "C" UnkKokkoScreen* fn_80447C30(UnkKokkoScreen* self) {
    self->mVtable = lbl_804B1C20;
    lbl_8053AF08 = self;

    self->mScreen = J2DScreen::construct(fn_80084370(sizeof(J2DScreen)));
    fn_8009C69C(self->mScreen, lbl_80490698, 0x1100000, lbl_80529DEC.mArchive);

    for (s32 i = 0; i < 4; i++) {
        self->unk_0x08[i] = new UnkPane();
        fn_80402F04(self->unk_0x08[i], self->mScreen->search(lbl_80490410[i][0][6]));

        self->unk_0x18[i] = new UnkPane();
        fn_80402F04(self->unk_0x18[i], self->mScreen->search(lbl_80490410[i][1][6]));
    }

    self->unk_0x28 = 0;
    self->unk_0x29 = 0;
    self->unk_0x2A = 0;
    self->unk_0x2B = 0;
    self->unk_0x2C = 0;
    return self;
}
#pragma cplusplus reset
