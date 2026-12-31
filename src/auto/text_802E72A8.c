// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
}; // size 0x4

class UnkSoundObject {
public:
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 vtable */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void startSound(JAISoundID id);
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ UnkSoundObject* mSoundObject;
    /* 0x234 */ s32 mTimer;
};

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802E72A8(UnkActor* self) {
    self->mSoundObject->startSound(0x3003C);
    if (self->mTimer == 0) {
        self->mTimer = 60;
        self->mSoundObject->startSound(0x3003D);
    }
}
#pragma cplusplus reset
