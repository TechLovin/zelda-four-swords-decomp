// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();

    void setUnk10C(s32 value) { unk_0x10C = value; }

    /* 0x004 */ u8 unk_0x004[0x108];
    /* 0x10C */ s32 unk_0x10C;
};

struct UnkActorList {
    s32 getCount() const { return mCount; }
    s32 getId(s32 index) const { return mIds[index]; }

    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 mIds[30];
    /* 0x80 */ s32 mCount;
};

extern "C" void* fn_801F856C(void); /* actor manager */
extern "C" void* fn_801F666C(void* manager, s32 id);

static inline void resetActors(const UnkActorList* list, s32 count) {
    for (s32 i = 0; i < count; i++) {
        UnkActor* actor = (UnkActor*)fn_801F666C(fn_801F856C(), list->getId(i));

        if (actor != 0) {
            actor->unk_0x10C = -1;
            actor->unkVirtual_0x24();
        }
    }
}

extern "C" void fn_801DAE24(const UnkActorList* __restrict self) {
    for (s32 i = 0; i < self->getCount(); i++) {
        UnkActor* actor = (UnkActor*)fn_801F666C(fn_801F856C(), self->getId(i));

        if (actor != 0) {
            actor->unk_0x10C = -1;
            actor->unkVirtual_0x24();
        }
    }
}
#pragma cplusplus reset
