// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkActor_801C1224 {
public:
    /* 0x000 */ // vtable
    virtual void unkVirtual_0x08();
    virtual void unkVirtual_0x0C();
    virtual void unkVirtual_0x10();
    virtual void unkVirtual_0x14();
    virtual void unkVirtual_0x18();
    virtual void unkVirtual_0x1C();
    virtual void unkVirtual_0x20();
    virtual void unkVirtual_0x24();

    /* 0x004 */ u8 unk_0x4[0x108];
    /* 0x10C */ s32 unk_0x10C;
    /* 0x110 */ u8 unk_0x110[0x120];
    /* 0x230 */ u32 unk_0x230; /* flags */
};

struct UnkStruct_804C7E70 {
    s32 getCount() const { return unk_0xC; }
    s32 getId(s32 i) const { return unk_0x10[i]; }

    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ s32 unk_0xC;      /* number of ids */
    /* 0x10 */ s32 unk_0x10[16]; /* actor ids */
    /* 0x50 */ s32 unk_0x50;     /* -1 when unset */
};

extern "C" void* fn_801F856C(void); /* actor manager */
extern "C" void* fn_801F666C(void* manager, s32 id);
