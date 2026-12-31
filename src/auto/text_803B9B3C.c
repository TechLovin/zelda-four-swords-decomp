// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x0[0x18];
} OSMutex; // size 0x18

typedef struct OSCond {
    /* 0x00 */ u8 unk_0x0[0x8];
} OSCond; // size 0x8

typedef struct UnkThreadOwner {
    /* 0x0000 */ u8 unk_0x0[0x1FCC];
    /* 0x1FCC */ s32 unk_0x1FCC;
    /* 0x1FD0 */ u8 unk_0x1FD0[4];
    /* 0x1FD4 */ OSMutex mMutex;
    /* 0x1FEC */ OSCond mCond;
} UnkThreadOwner;

BOOL fn_8004377C(OSMutex* mutex); // OSTryLockMutex
void fn_80043644(OSMutex* mutex); // OSUnlockMutex
void fn_8004392C(OSCond* cond);   // OSSignalCond

void fn_803B9B3C(UnkThreadOwner* self) {
    if (fn_8004377C(&self->mMutex)) {
        self->unk_0x1FCC = 2;
        fn_80043644(&self->mMutex);
        fn_8004392C(&self->mCond);
    }
}
