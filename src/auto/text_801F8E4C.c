// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
/* The original is C++: actors are deleted through their virtual destructor. */
#pragma cplusplus on

class UnkActor_801F8E4C {
public:
    /* 0x000 */ // vtable
    virtual ~UnkActor_801F8E4C();
};

struct UnkObject_801F8E4C {
    /* 0x00 */ u8 unk_0x00[0x31];
    /* 0x31 */ u8 unk_0x31;
};

struct UnkStruct_801F8E4C {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_801F8E4C* mActors[0x400];
    /* 0x1008 */ s32 mCount;
    /* 0x100C */ UnkObject_801F8E4C* unk_0x100C[0x400];
    /* 0x200C */ UnkObject_801F8E4C* unk_0x200C;
    /* 0x2010 */ s32 unk_0x2010;
    /* 0x2014 */ s32 unk_0x2014;
    /* 0x2018 */ s32 unk_0x2018;
    /* 0x201C */ u8 unk_0x201C[0x1025];
    /* 0x3041 */ u8 unk_0x3041;
};

struct UnkObject2_801F8E4C {
    /* 0x0000 */ u8 unk_0x0000[0x305C];
    /* 0x305C */ u8 unk_0x305C;
};

struct UnkManager_801F8E4C {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ UnkObject2_801F8E4C* unk_0x8;
};

struct UnkGlobal_801F8E4C {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ UnkManager_801F8E4C* unk_0x4;
};

extern "C" UnkGlobal_801F8E4C* lbl_8053AAF8;
extern "C" void fn_80456120(UnkObject_801F8E4C* self);

/* Same code as fn_801F857C, inlined here. */
static inline void deleteActors(UnkStruct_801F8E4C* self) {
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

extern "C" void fn_801F8E4C(UnkStruct_801F8E4C* self) {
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
    self->unk_0x200C->unk_0x31 = 1;
    self->unk_0x2010 = 0;
    self->unk_0x2014 = -1;
    self->mCount = -1;
    lbl_8053AAF8->unk_0x4->unk_0x8->unk_0x305C = 0;
    self->unk_0x2018 = 0;
    self->unk_0x3041 = 0;
}
