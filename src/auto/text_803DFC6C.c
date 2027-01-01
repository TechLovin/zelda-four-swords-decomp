// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class JKRHeap;

/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
    /* 0x0C */ virtual void unkVirtual_0x0C();
};

/* Same object as in text_803DF810.c */
class UnkMoviePlayer {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkMoviePlayer();
};

/* Same class as in text_803DF810.c and text_803DF624.c */
class UnkStruct_8053ADD0 {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04; // screen drawn over the movie
    /* 0x08 */ UnkObject* unk_0x08; // screen drawn behind the movie
    /* 0x0C */ u8 unk_0x0C[0x10 - 0xC];
    /* 0x10 */ UnkObject* mFadePicture;
    /* 0x14 */ UnkObject* unk_0x14[7];
    /* 0x30 */ UnkObject* unk_0x30;
    /* 0x34 */ UnkObject* unk_0x34[2];
    /* 0x3C */ u8 unk_0x3C[0x40 - 0x3C];
    /* 0x40 */ UnkObject* unk_0x40;
    /* 0x44 */ UnkObject* unk_0x44[2];
    /* 0x4C */ u8 unk_0x4C[0x50 - 0x4C];
    /* 0x50 */ UnkObject* unk_0x50[2];
    /* 0x58 */ UnkObject* unk_0x58;
    /* 0x5C */ u8 unk_0x5C[0x60 - 0x5C];
    /* 0x60 */ UnkObject* unk_0x60;
    /* 0x64 */ UnkMoviePlayer* mMoviePlayer;
    /* 0x68 */ u8 unk_0x68[0xA0 - 0x68];
    /* 0xA0 */ u8 mMovieState;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JKRHeap* unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x2C - 0xC];
    /* 0x2C */ UnkObject* unk_0x2C;
}; // only the start is known

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_804B0688[];                // UnkStruct_8053ADD0 vtable
extern UnkStruct_8053ADD0* lbl_8053ADD0; // the only instance

s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */
void dtor_80084580(void* ptr);  /* operator delete */
void fn_80427D94(UnkMoviePlayer* self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053ADD0* fn_803DFC6C(UnkStruct_8053ADD0* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B0688;
        fn_80083A68(lbl_80529DEC.unk_0x08);
        if (self->mMovieState == 2) {
            fn_80427D94(self->mMoviePlayer);
            self->mMovieState = 0;
        }
        delete self->unk_0x60;
        self->unk_0x60 = 0;
        delete self->mMoviePlayer;
        self->mMoviePlayer = 0;
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        delete self->unk_0x08;
        self->unk_0x08 = 0;
        for (s32 i = 0; i < 7; i++) {
            delete self->unk_0x14[i];
            self->unk_0x14[i] = 0;
        }
        delete self->unk_0x30;
        self->unk_0x30 = 0;
        for (s32 i = 0; i < 2; i++) {
            delete self->unk_0x34[i];
            self->unk_0x34[i] = 0;
        }
        delete self->unk_0x40;
        self->unk_0x40 = 0;
        for (s32 i = 0; i < 2; i++) {
            delete self->unk_0x44[i];
            self->unk_0x44[i] = 0;
        }
        for (s32 i = 0; i < 2; i++) {
            delete self->unk_0x50[i];
            self->unk_0x50[i] = 0;
        }
        delete self->unk_0x58;
        self->unk_0x58 = 0;
        delete self->mFadePicture;
        self->mFadePicture = 0;
        lbl_80529DEC.unk_0x2C->unkVirtual_0x0C();
        lbl_8053ADD0 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
