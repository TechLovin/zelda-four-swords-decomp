// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

extern const f32 lbl_80541404; /* 32.0f */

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
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual int unkVirtual_0x3C(); /* compared with mWarpId */

    void setSlr4Index(s32 slot, s32 index) { mSlr4Indexes[slot] = index; }

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x1A0 - 0x18];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x25C - 0x1A4];
    /* 0x25C */ s32 mWarpId;
    /* 0x260 */ s32 mSlr4Indexes[2]; /* the first two 'SLR4' actors */
};

class UnkActorManager {
public:
    s32 getCount() const { return mCount; }
    UnkActor* get(s32 index) const { return mActors[index]; }

    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
};

extern "C" UnkActorManager* fn_801F856C(void); /* actor manager */
extern "C" void fn_802EEA24(s8 arg0);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802EE704(UnkActor* self) {
    s32 count = fn_801F856C()->getCount();

    for (s32 i = 0; i < count; i++) {
        UnkActor* actor = fn_801F856C()->get(i);

        if (actor != NULL && actor->mName == 'WARP' && self->mWarpId == actor->unkVirtual_0x3C()) {
            Vec3f pos;

            Vec3f_copy(&pos, &actor->mPos);
            pos.x = self->mPos.x;
            pos.y = self->mPos.y + lbl_80541404;
            Vec3f_copy(&actor->mPos, &pos);
        }
    }

    s32 found = 0;
    for (s32 i = 0; i < count; i++) {
        UnkActor* actor = fn_801F856C()->get(i);

        if (actor != NULL && actor->mName == 'SLR4') {
            self->setSlr4Index(found, i);
            found++;
            fn_802EEA24(1);
            if (found >= 2) {
                break;
            }
        }
    }
}
#pragma cplusplus reset
