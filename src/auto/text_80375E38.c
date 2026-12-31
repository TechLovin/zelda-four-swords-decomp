// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x78];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0xDC];
    /* 0x170 */ s32 unk_0x170;
    /* 0x174 */ u8 unk_0x174[0x2C];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x90];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x10];
    /* 0x248 */ u32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x8];
    /* 0x254 */ u32 unk_0x254;
} UnkActor;

typedef struct {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

extern const u32 lbl_80475138[4]; /* bit offsets of the switch ids in the parameters */
extern void* lbl_8053AC98;

UnkActorManager* fn_801F856C(void);
void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 layer, u16 tile);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);

static inline s32 getCount(const UnkActorManager* self) {
    return self->mCount;
}

static inline UnkActor* getActor(const UnkActorManager* self, s32 index) {
    return self->mActors[index];
}

static inline u32 getParams(const UnkActor* self) {
    return self->mParams;
}

static inline u32 getSwitchId(u32 params, s32 index) {
    return (params >> lbl_80475138[index]) & 0x1F;
}

void fn_80375E38(UnkActor* self) {
    s32 count = getCount(fn_801F856C());
    s32 i;

    for (i = 0; i < count; i++) {
        UnkActor* actor = getActor(fn_801F856C(), i);

        if (actor != NULL && (actor->mType == 'SWT4' || actor->mType == 'LOSW') &&
            self->unk_0x170 == actor->unk_0x170) {
            u32 params = actor->mParams;
            s32 j;

            for (j = 0; j < 4; j++) {
                if (self->unk_0x248 == ((params >> lbl_80475138[j]) & 0x1F)) {
                    self->unk_0x254 = params >> 27;
                    if (fn_802D800C(fn_802D6A9C(), self->unk_0x254)) {
                        fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer, 0x35);
                        self->unk_0x234 = 2;
                        break;
                    }
                }
            }
        }
    }
}
