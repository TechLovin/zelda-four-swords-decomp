// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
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
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

struct TBox2 {
    /* 0x00 */ f32 x0;
    /* 0x04 */ f32 y0;
    /* 0x08 */ f32 x1;
    /* 0x0C */ f32 y1;
};

extern "C" TBox2* fn_80095FB4(J2DPane* self); /* J2DPane::getGlbBounds */

struct UnkPaneMove {
    f32 getGlobalPosX() { return fn_80095FB4(mPane)->x0; }
    f32 getInitPosX() { return unk_0x08; }

    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x28 - 0xC];
    /* 0x28 */ u8 mAlpha;
};

struct UnkStruct_803CE11C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ J2DPane* mScreen;
    /* 0x008 */ u8 unk_0x008[0x20 - 0x8];
    /* 0x020 */ UnkPaneMove* unk_0x020;
    /* 0x024 */ u8 unk_0x024[0x80 - 0x24];
    /* 0x080 */ s32 unk_0x080; /* message */
    /* 0x084 */ u8 unk_0x084[0x110 - 0x84];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
    /* 0x113 */ u8 unk_0x113[0x117 - 0x113];
    /* 0x117 */ u8 unk_0x117;
    /* 0x118 */ u8 unk_0x118[0x196 - 0x118];
    /* 0x196 */ u8 mPaneAlpha[9];
    /* 0x19F */ u8 unk_0x19F[0x1A4 - 0x19F];
    /* 0x1A4 */ u8 unk_0x1A4;
};

struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x1D2];
    /* 0x1D2 */ s16 unk_0x1D2; /* frames the movement takes */
};

/* the save data */
struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u64 unk_0x08; /* serial number of the memory card */
    /* 0x10 */ s32 mIndex;
};

struct UnkStruct_8051C1A0; /* memory card manager */

extern "C" {
extern const u64 lbl_80476938[9]; /* pane tags */
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern UnkStruct_8050EC80 lbl_8050EC80;
extern UnkStruct_8051C1A0 lbl_8051C1A0;
extern const f32 lbl_80543458; /* 0.0f */
extern const f32 lbl_80543498;

u32 fn_803B9940(UnkStruct_8051C1A0* self, s32 chan); /* state of the card */
void fn_803B9B8C(UnkStruct_8051C1A0* self);
void fn_803C24BC(UnkStruct_803CE11C* self);
void fn_804023D0(UnkPaneMove* self, J2DPane* pane, u8 alpha);
u8 fn_80402628(UnkPaneMove* self, s16 duration, u8 start, u8 end);
u8 fn_80402B10(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
}

static inline void UnkStruct_803CE11C_resetPaneAlphas(UnkStruct_803CE11C* self) {
    for (s32 i = 0; i < 9; i++) {
        fn_804023D0(self->unk_0x020, self->mScreen->search(lbl_80476938[i]), self->mPaneAlpha[i]);
    }
}

extern "C" void fn_803CE11C(UnkStruct_803CE11C* self) {
    u32 cardState = fn_803B9940(&lbl_8051C1A0, 0);

    if (self->unk_0x020->getGlobalPosX() - self->unk_0x020->getInitPosX() < lbl_80543498) {
        fn_80402B10(self->unk_0x020, lbl_8050DB0C.unk_0x1D2, 0, lbl_80543458, lbl_80543498);
        fn_80402628(self->unk_0x020, lbl_8050DB0C.unk_0x1D2, self->unk_0x020->mAlpha, 0);
        for (int i = 0; i < 9; i++) {
            fn_804023D0(self->unk_0x020, self->mScreen->search(lbl_80476938[i]), self->mPaneAlpha[i]);
        }
        self->unk_0x117 = 0;
    } else {
        switch (cardState) {
            case 0:
                self->unk_0x080 = 0x4C;
                self->mPrevState = self->mState;
                self->unk_0x1A4 = 1;
                fn_803C24BC(self);
                self->mState = 2;
                lbl_8050EC80.unk_0x08 = 0;
                break;
            case 8:
                self->unk_0x080 = 0x4D;
                self->mPrevState = self->mState;
                self->unk_0x1A4 = 1;
                self->mState = 2;
                break;
            case 9:
                self->unk_0x080 = 0x4E;
                self->mPrevState = self->mState;
                self->unk_0x1A4 = 1;
                self->mState = 2;
                break;
            case 10:
                self->unk_0x080 = 0x4F;
                self->mPrevState = self->mState;
                self->unk_0x1A4 = 1;
                self->mState = 2;
                break;
            case 6:
            case 7:
                self->unk_0x080 = 0x50;
                self->mPrevState = self->mState;
                self->mState = 11;
                break;
            case 11:
            case 12:
                self->unk_0x080 = 0x51;
                self->mPrevState = self->mState;
                self->unk_0x1A4 = 1;
                self->mState = 2;
                break;
            case 2:
                fn_803B9B8C(&lbl_8051C1A0);
                self->unk_0x080 = 0;
                self->mPrevState = self->mState;
                self->mState = 17;
                break;
            case 1:
                self->unk_0x080 = 0x57;
                self->mPrevState = self->mState;
                self->mState = 7;
                break;
            default:
                self->unk_0x080 = 0;
                break;
        }
    }
}
