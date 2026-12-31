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

extern "C" void fn_801F857C(UnkStruct_801F857C* self) {
    for (u32 i = 0; i < 0x400; i++) {
        if (self->mActors[i] != 0) {
            fn_80456120(self->unk_0x100C[i]);
            delete self->mActors[i];
            self->mActors[i] = 0;

            if ((s32)(i + 1) == self->mCount) {
                s32 last;
                for (last = self->mCount - 2; last >= 0; last--) {
                    if (self->mActors[last] != 0) {
                        break;
                    }
                }
                self->mCount = last + 1;
            }
        }
    }
    fn_80456120(self->unk_0x200C);
}
