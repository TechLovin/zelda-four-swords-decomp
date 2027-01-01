// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
}; /* size = 0xC */

struct JPABaseEmitter;

struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ UnkActor* mOwl;  /* the 'EOWL' actor */
    /* 0x254 */ UnkActor* mEndm; /* the 'ENDM' actor */
    /* 0x258 */ JPABaseEmitter* mEmitters[20];
    /* 0x2A8 */ JPABaseEmitter* unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
};

struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
};

extern "C" {
extern const f32 lbl_80542D58; /* 1.0f */
extern const f32 lbl_80542D60; /* 0.0f */
extern const f32 lbl_80542DA8; /* -0.35f */
extern const f32 lbl_80542DAC; /* 192.0f */
extern const f32 lbl_80542DB0; /* 384.0f */
extern const f32 lbl_80542DB4; /* 256.0f */
extern const f32 lbl_80542DB8; /* 512.0f */
extern const f32 lbl_80542DBC; /* 1.0f / 512.0f */

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
UnkActorManager* fn_801F856C(void);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_8023077C(void);
}

static inline s32 getCount(const UnkActorManager* self) { return self->mCount; }
static inline UnkActor* getActor(const UnkActorManager* self, s32 index) { return self->mActors[index]; }

static inline void findOwl(UnkActor* self) {
    s32 count = getCount(fn_801F856C());

    for (s32 i = 0; i < count; i++) {
        UnkActor* actor = getActor(fn_801F856C(), i);

        if (actor != NULL && actor->mName == 'EOWL' && actor->unk_0x11C == 1) {
            self->mOwl = actor;
            break;
        }
    }
}

static inline void findEndm(UnkActor* self) {
    s32 count = getCount(fn_801F856C());

    for (s32 i = 0; i < count; i++) {
        UnkActor* actor = getActor(fn_801F856C(), i);

        if (actor != NULL && actor->mName == 'ENDM' && actor->unk_0x11C == 1) {
            self->mEndm = actor;
            break;
        }
    }
}

extern "C" void fn_8036F5BC(UnkActor* self) {
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = -1;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x2A8 = 0;
    self->unk_0x2AC = 0;
    self->unk_0x2B0 = 0;
    for (int i = 0; i < 20; i++) {
        self->mEmitters[i] = 0;
    }
    self->unk_0x2B4 = 0;
    self->mEndm = 0;
    self->mOwl = 0;
    self->unk_0x230 = 0;
    self->unk_0x03C.set(0.0f, -0.35f, 0.0f);
    self->unk_0x24C = 24;
    self->unk_0x240 = 10;
    self->unk_0x23C = 10;
    self->unk_0x244 = 0;
    fn_8023077C();
    fn_80230498(0, &self->mPos, self->unk_0x24C + self->unk_0x244, 0xFF, -0x80, -0x80, 1);
    for (int i = 1; i < 4; i++) {
        fn_80230498(i, &self->mPos, 0, 0, -0x80, -0x80, 1);
    }

    // the center of the screen the actor is on
    Vec3f center(512.0f * (s32)(self->mPos.x / 512.0f) + 256.0f, 384.0f * (s32)(self->mPos.y / 384.0f) + 192.0f, 0.0f);
    self->unk_0x2A8 = fn_8013CC50(self->mLayer, &center, 0x274, 0, 0, NULL, NULL, 1, 1.0f);

    s32 count = getCount(fn_801F856C());
    for (int i = 0; i < count; i++) {
        UnkActor* actor = getActor(fn_801F856C(), i);

        if (actor != NULL && actor->mName == 'EOWL' && actor->unk_0x11C == 1) {
            self->mOwl = actor;
            break;
        }
    }

    count = getCount(fn_801F856C());
    for (int i = 0; i < count; i++) {
        UnkActor* actor = getActor(fn_801F856C(), i);

        if (actor != NULL && actor->mName == 'ENDM' && actor->unk_0x11C == 1) {
            self->mEndm = actor;
            break;
        }
    }
}
