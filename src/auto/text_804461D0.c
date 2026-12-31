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
extern void* lbl_804AF86C[];          /* UnkPane vtable */
extern void* lbl_804B1BB0[];          /* UnkHorseRaceScreen vtable */
extern const u64 lbl_8048FC08[4][24]; /* pane tags, one row per player */
extern const char lbl_80490020[];     /* "mg_horse_race.blo" */

void* fn_80084370(u32 size);                                                         /* operator new */
bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
void fn_80402F04(UnkPane* self, J2DPane* pane);
}

class J2DScreen : public J2DPane {
public:
    J2DScreen(); /* fn_8009C4EC */

    /* 0x004 */ u8 unk_0x004[0x114];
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

class UnkHorseRaceScreen {
public:
    void createPanes() {
        for (s32 i = 0; i < 4; i++) {
            unk_0x08[i] = new UnkPane();
            fn_80402F04(unk_0x08[i], mScreen->search(lbl_8048FC08[i][1]));

            unk_0x18[i] = new UnkPane();
            fn_80402F04(unk_0x18[i], mScreen->search(lbl_8048FC08[i][8]));

            unk_0x28[i] = new UnkPane();
            fn_80402F04(unk_0x28[i], mScreen->search(lbl_8048FC08[i][23]));
        }
    }

    void reset() {
        for (s32 i = 0; i < 4; i++) {
            unk_0x38[i] = 0;
            unk_0x3C[i] = 0;
            unk_0x40[i] = 1;
        }
        unk_0x44 = 0;
    }

    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ UnkPane* unk_0x08[4];
    /* 0x18 */ UnkPane* unk_0x18[4];
    /* 0x28 */ UnkPane* unk_0x28[4];
    /* 0x38 */ u8 unk_0x38[4]; /* hundredths, see fn_801ED3DC */
    /* 0x3C */ u8 unk_0x3C[4]; /* seconds */
    /* 0x40 */ u8 unk_0x40[4];
    /* 0x44 */ u8 unk_0x44; /* bits 0-3: unk_0x38/unk_0x3C set, bits 4-7: unk_0x40 set */
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ JKRArchive* mArchive;
};

extern "C" UnkStruct_80529DEC lbl_80529DEC;
extern "C" UnkHorseRaceScreen* lbl_8053AEF8;
#pragma cplusplus reset

#pragma exceptions on
#pragma cplusplus on
extern "C" UnkHorseRaceScreen* fn_804461D0(UnkHorseRaceScreen* self) {
    s32 i;

    self->mVtable = lbl_804B1BB0;
    lbl_8053AEF8 = self;

    self->mScreen = new J2DScreen();
    fn_8009C69C(self->mScreen, lbl_80490020, 0x1100000, lbl_80529DEC.mArchive);

    for (i = 0; i < 4; i++) {
        self->unk_0x08[i] = new UnkPane();
        fn_80402F04(self->unk_0x08[i], self->mScreen->search(lbl_8048FC08[i][1]));

        self->unk_0x18[i] = new UnkPane();
        fn_80402F04(self->unk_0x18[i], self->mScreen->search(lbl_8048FC08[i][8]));

        self->unk_0x28[i] = new UnkPane();
        fn_80402F04(self->unk_0x28[i], self->mScreen->search(lbl_8048FC08[i][23]));
    }

    for (i = 0; i < 4; i++) {
        self->unk_0x38[i] = 0;
        self->unk_0x3C[i] = 0;
        self->unk_0x40[i] = 1;
    }
    self->unk_0x44 = 0;
    return self;
}
#pragma cplusplus reset
