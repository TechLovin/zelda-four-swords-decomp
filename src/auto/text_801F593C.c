// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct JPAEmitterManager;

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(f32 x, f32 y) const { return x >= x0 && y >= y0 && x < x1 && y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct JPABaseEmitter {
    enum {
        STATUS_STOP_EMIT = 0x01,
        STATUS_IMMORTAL = 0x40
    };

    void setStatus(u32 status) { mStatus |= status; }
    void clearStatus(u32 status) { mStatus &= ~status; }
    void becomeInvalidEmitter() {
        setStatus(STATUS_STOP_EMIT);
        mMaxFrame = 1;
    }
    void quitImmortalEmitter() { clearStatus(STATUS_IMMORTAL); }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xA4 - 0x28];
    /* 0xA4 */ Vec3f mGlobalTrs;
    /* 0xB0 */ u8 unk_0xB0[0xF4 - 0xB0];
    /* 0xF4 */ u32 mStatus;
};

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // the area emitters are kept in
};

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
};

// Base class of the actors.
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x100 - 0x4];
    /* 0x100 */ JPABaseEmitter* unk_0x100;
    /* 0x104 */ JPABaseEmitter* unk_0x104;
};

extern "C" {
extern void* lbl_804A5770[]; /* vtable */

UnkScene* fn_802D6A9C(void);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void* fn_801F856C(void);                                            // actor manager
void fn_801F8448(void* manager, UnkActor* actor);
void dtor_80084580(void* ptr); // operator delete
}

// Same body as fn_801EE434, inlined here.
static inline void releaseEmitter(JPABaseEmitter* emitter) {
    if (emitter != 0) {
        UnkScene* scene = fn_802D6A9C();

        if (scene->unk_0xCC.isInside(emitter->mGlobalTrs.x, emitter->mGlobalTrs.y - emitter->mGlobalTrs.z)) {
            emitter->quitImmortalEmitter();
            emitter->becomeInvalidEmitter();
        } else {
            fn_800EC240(fn_8013C824()->unk_0x0C, emitter);
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void* dtor_801F593C(UnkActor* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A5770;
        releaseEmitter(self->unk_0x100);
        releaseEmitter(self->unk_0x104);
        fn_801F8448(fn_801F856C(), self);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
