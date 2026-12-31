// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkStruct_8031709C;

extern "C" {
extern u8 lbl_804AAD60[]; /* vtable */

void* fn_80084370(u32 size);   /* operator new */
void* fn_801F5AE0(void* self); /* base constructor */
void fn_8031709C(UnkStruct_8031709C* self);
}

class UnkStruct_8031709C {
public:
    UnkStruct_8031709C() { fn_8031709C(this); }

    void* operator new(u32 size) { return fn_80084370(size); }

    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8;
    /* 0x09 */ u8 unk_0x9;
    /* 0x0A */ u8 unk_0xA[0x12];
}; // size 0x1C

struct UnkActor_80316A60 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x274]; /* includes the base class, built by fn_801F5AE0 */
    /* 0x278 */ UnkStruct_8031709C* unk_0x278;
};

extern "C" UnkActor_80316A60* fn_80316A60(UnkActor_80316A60* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AAD60;
    self->unk_0x278 = new UnkStruct_8031709C();
    return self;
}
#pragma cplusplus reset
