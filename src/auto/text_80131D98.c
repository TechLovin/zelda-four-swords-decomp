// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkActor_80131D98 {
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
    virtual void unkVirtual_0x28();
    virtual void unkVirtual_0x2C();
    virtual void unkVirtual_0x30();
    virtual void unkVirtual_0x34();
    virtual void unkVirtual_0x38();
    virtual void unkVirtual_0x3C();
    virtual void unkVirtual_0x40();
    virtual void unkVirtual_0x44();
    virtual void unkVirtual_0x48();
    virtual void unkVirtual_0x4C();
    virtual void unkVirtual_0x50();
    virtual void unkVirtual_0x54();
    virtual void unkVirtual_0x58();
    virtual void unkVirtual_0x5C();
    virtual u8 unkVirtual_0x60();

    /* 0x004 */ u8 unk_0x4[0x19C];
    /* 0x1A0 */ u32 mType;
};

extern "C" void* fn_801F856C(void); /* actor manager */
extern "C" s32 fn_801F7A08(void* manager, u32 type);
extern "C" void* fn_801F666C(void* manager, s32 id);

extern "C" s32 fn_80131D98(void) {
    s32 id = fn_801F7A08(fn_801F856C(), 'OPGL');
    if (id < 0) {
        return 0;
    }

    UnkActor_80131D98* actor = (UnkActor_80131D98*)fn_801F666C(fn_801F856C(), id);
    if (actor == NULL) {
        return 0;
    }
    if (actor->mType != 'OPGL') {
        return 0;
    }
    return actor->unkVirtual_0x60() != 0;
}
