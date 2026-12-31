// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkActor_801F8658 {
public:
    /* 0x000 */ // vtable
    virtual void unkVirtual_0x08();
    virtual void unkVirtual_0x0C();
    virtual void unkVirtual_0x10();
    virtual void unkVirtual_0x14();
    virtual void unkVirtual_0x18();
    virtual void unkVirtual_0x1C();
    virtual void unkVirtual_0x20();

    /* 0x004 */ u8 unk_0x004[0x11C - 0x4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 unk_0x11F;
};

struct UnkStruct_801F8658 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_801F8658* mActors[0x400];
};

struct UnkStruct_8053AAF8;

extern "C" UnkStruct_8053AAF8* lbl_8053AAF8;

extern "C" u8 fn_80134CC8(UnkStruct_8053AAF8* arg0);
extern "C" void fn_801A3CFC(UnkActor_801F8658* actor);
extern "C" void fn_801E9AFC(void);
extern "C" void fn_801E9C74(void);

extern "C" void fn_801F8658(UnkStruct_801F8658* self) {
    u8 paused = FALSE;

    if (fn_80134CC8(lbl_8053AAF8)) {
        paused = TRUE;
    }

    for (u32 i = 0; i < 0x400; i++) {
        UnkActor_801F8658* actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C != 0 && actor->unk_0x11D != 0 && (!paused || actor->unk_0x11F != 0)) {
            fn_801A3CFC(actor);
            self->mActors[i]->unkVirtual_0x20();
        }
    }

    if (!paused) {
        fn_801E9AFC();
        fn_801E9C74();
    }
}
