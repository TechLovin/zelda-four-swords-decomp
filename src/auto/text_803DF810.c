// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

// Movie player; its functions are plain pointers in the object, not a vtable.
struct UnkMoviePlayer {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ void* (*unk_0x10)(UnkMoviePlayer* self);
    /* 0x14 */ void (*unk_0x14)(UnkMoviePlayer* self, f32 arg1);

    void* unk_vt_0x10() { return unk_0x10(this); }
    void unk_vt_0x14(f32 arg1) { unk_0x14(this, arg1); }
};

class UnkStruct_8053ADD0 {
public:
    typedef void (UnkStruct_8053ADD0::*StateFunc)();

    /* 0x00 */ u8 unk_0x00[0x64];
    /* 0x64 */ UnkMoviePlayer* mMoviePlayer;
    /* 0x68 */ s32 unk_0x68;
    /* 0x6C */ u8 unk_0x6C[0x84 - 0x6C];
    /* 0x84 */ s32 mState;
    /* 0x88 */ u8 unk_0x88[0x94 - 0x88];
    /* 0x94 */ s32 unk_0x94;
    /* 0x98 */ u8 unk_0x98[0x9E - 0x98];
    /* 0x9E */ u8 unk_0x9E;
    /* 0x9F */ u8 unk_0x9F;
    /* 0xA0 */ u8 mMovieState;
    /* 0xA1 */ u8 unk_0xA1; // set once unk_vt_0x14 was called for the current movie
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x248];
    /* 0x248 */ u8 unk_0x248;
}; // only the start is known

struct UnkStruct_802B1D98;

extern "C" {
extern UnkStruct_8053ADD0::StateFunc lbl_804B0568[16];
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_802B1D98* lbl_8053ACA8;
extern UnkStruct_8053ADD0* lbl_8053ADD0; // the only instance
extern void* lbl_8053AF80;
extern const f32 lbl_80543604;

u8 fn_802B1DCC(UnkStruct_802B1D98* self);
void fn_803DCCA4(UnkStruct_8053ADD0* self);
BOOL fn_80427D60(UnkMoviePlayer* self);
void fn_80427D94(UnkMoviePlayer* self);
BOOL fn_80427DB4(UnkMoviePlayer* self, u8 arg1);
u8 fn_804286A0(void); // is the movie ready to draw?
void fn_80458408(void* self, s32 soundId, u8 enabled);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}

extern "C" void fn_803DF810(UnkStruct_8053ADD0* self) {
    if (self->unk_0x94 == 0 && self->mState != 7) {
        fn_80458FF0(lbl_8053AF80, 0x0100001A, 0, 0);
        fn_80458408(lbl_8053AF80, 0x0100001A, 0);
        lbl_80529DEC.unk_0x248 = 0;
    }

    (lbl_8053ADD0->*lbl_804B0568[self->mState])();
    fn_803DCCA4(self);

    if (self->mMovieState == 1) {
        if (fn_80427DB4(self->mMoviePlayer, self->unk_0x9E)) {
            self->unk_0xA1 = 0;
            self->mMovieState = 2;
        } else {
            fn_80427D94(self->mMoviePlayer);
        }
    } else if (self->mMovieState == 2) {
        BOOL playing = fn_80427D60(self->mMoviePlayer);

        if (fn_804286A0() && self->unk_0xA1 == 0) {
            self->mMoviePlayer->unk_0x14(self->mMoviePlayer, lbl_80543604);
            self->unk_0xA1 = 1;
        }
        if (self->unk_0x68 != 2 || fn_802B1DCC(lbl_8053ACA8)) {
            fn_80427D94(self->mMoviePlayer);
            self->mMovieState = 0;
        } else if (self->mMoviePlayer->unk_0x10(self->mMoviePlayer) == NULL || !playing) {
            fn_80427D94(self->mMoviePlayer);
            if (fn_80427DB4(self->mMoviePlayer, self->unk_0x9E)) {
                self->unk_0xA1 = 0;
            } else {
                fn_80427D94(self->mMoviePlayer);
                self->mMovieState = 1;
            }
        }
    } else if (self->mMovieState == 3) {
        fn_80427D94(self->mMoviePlayer);
        self->mMovieState = 0;
    }
}

#pragma exceptions reset
#pragma cplusplus reset
