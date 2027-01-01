// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

/* Class names follow JSystem (inferred) */
class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
};

class JAUSoundObject {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ virtual void func_0x08();
    /* 0x0C */ virtual void func_0x0C();
    /* 0x10 */ virtual void func_0x10();
    /* 0x14 */ virtual void func_0x14(JAISoundID id); // starts a sound
};

/* Same object as in text_803AE598.c */
struct UnkActor_803ADE9C {
    /* 0x000 */ u8 unk_0x000[0x174];
    /* 0x174 */ JAUSoundObject* unk_0x174[17];
    /* 0x1B8 */ u8 unk_0x1B8[0x380 - 0x1B8];
    /* 0x380 */ s32 mShownPoints[16]; // counts up to the points of each player
    /* 0x3C0 */ s32 unk_0x3C0[17];    // sprite ids
    /* 0x404 */ u8 unk_0x404[0x438 - 0x404];
    /* 0x438 */ s32 mFinishedCount;
    /* 0x43C */ u8 unk_0x43C[0x440 - 0x43C];
    /* 0x440 */ s32 unk_0x440; // countdown
    /* 0x444 */ u8 unk_0x444[0x448 - 0x444];
    /* 0x448 */ s32 unk_0x448; // step of the sprite animation
    /* 0x44C */ u8 unk_0x44C[0x450 - 0x44C];
    /* 0x450 */ s32 unk_0x450;
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 unk_0x458[0x4AC - 0x458];
    /* 0x4AC */ u8 unk_0x4AC[17]; // selected slots
    /* 0x4BD */ u8 unk_0x4BD[0x4C1 - 0x4BD];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 unk_0x4C2;
    /* 0x4C3 */ u8 mFrame;
    /* 0x4C4 */ u8 unk_0x4C4;
    /* 0x4C5 */ u8 mTimer;
    /* 0x4C6 */ u8 unk_0x4C6[0x4C8 - 0x4C6];
    /* 0x4C8 */ u8 mLastSelected; // 0xFF: none
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x170];
    /* 0x170 */ s32 unk_0x170[8]; // points of each player, in hundreds
};

struct UnkStruct_8053AAF8;

extern "C" {
extern s32 lbl_804AF910[14]; // sprite of each frame
extern s32 lbl_804AF948[14]; // end time of each frame, -1: finished
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80; /* sound manager */

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
s32 fn_80403070(s32 index);
s32 fn_80403414(s32 index);
void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803ADE9C(UnkActor_803ADE9C* self);
}
#pragma cplusplus reset
