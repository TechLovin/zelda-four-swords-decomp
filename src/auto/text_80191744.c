// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class JKRHeap;

class UnkClass_80191744 {
public:
    /* 0x00 */ u32 unk_0x00;
    /* 0x04 */ u32 unk_0x04;

    /* vtable pointer at 0x08 */
    /* 0x08 */ virtual void unk_vfunc_0x08();
    /* 0x0C */ virtual void unk_vfunc_0x0C();
    /* 0x10 */ virtual void unk_vfunc_0x10();
    /* 0x14 */ virtual void unk_vfunc_0x14();
    /* 0x18 */ virtual void unk_vfunc_0x18();
    /* 0x1C */ virtual void unk_vfunc_0x1C();
    /* 0x20 */ virtual void unk_vfunc_0x20();
    /* 0x24 */ virtual void unk_vfunc_0x24();
    /* 0x28 */ virtual void unk_vfunc_0x28();
    /* 0x2C */ virtual void unk_vfunc_0x2C();
    /* 0x30 */ virtual ~UnkClass_80191744();
};

struct UnkStruct_80191744 {
    /* 0x000 */ JKRHeap* mHeap;
    /* 0x004 */ u8 unk_0x004[0x7B4];
    /* 0x7B8 */ UnkClass_80191744* unk_0x7B8;
    /* 0x7BC */ u8 unk_0x7BC[0x10];
    /* 0x7CC */ UnkClass_80191744* unk_0x7CC;
};

extern "C" {
void fn_8008383C(JKRHeap* heap);
void dtor_80084580(void* ptr); /* operator delete */
}

/* destructor */
extern "C" UnkStruct_80191744* fn_80191744(UnkStruct_80191744* self, s16 shouldDelete) {
    if (self != NULL) {
        if (self->unk_0x7CC != NULL) {
            delete self->unk_0x7CC;
        }
        if (self->unk_0x7B8 != NULL) {
            delete self->unk_0x7B8;
        }
        fn_8008383C(self->mHeap);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus reset
