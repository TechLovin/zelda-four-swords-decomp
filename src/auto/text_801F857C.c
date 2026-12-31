// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
/* The original is C++: actors are deleted through their virtual destructor. */
#pragma cplusplus on

class UnkActor_801F857C {
public:
    /* 0x000 */ // vtable
    virtual ~UnkActor_801F857C();
};

class UnkObject;

struct UnkStruct_801F857C {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_801F857C* mActors[0x400];
    /* 0x1008 */ s32 mCount;
    /* 0x100C */ UnkObject* unk_0x100C[0x400];
    /* 0x200C */ UnkObject* unk_0x200C;
};

extern "C" void fn_80456120(UnkObject* self);
