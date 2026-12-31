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

typedef struct UnkEffect UnkEffect;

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
    /* 0x1A4 */ u8 unk_0x1A4[0x8C];
    /* 0x230 */ UnkEffect* unk_0x230;
    /* 0x234 */ UnkEffect* unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x8];
    /* 0x244 */ u32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x10];
    /* 0x258 */ u32 unk_0x258;
} UnkActor;

typedef struct {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

extern const u32 lbl_8046D8F8[4]; /* bit offsets of the switch ids in the parameters */
extern void* lbl_8053AC98;
extern const f32 lbl_80540DC0;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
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
    return (params >> lbl_8046D8F8[index]) & 0x1F;
}

void fn_802CBAFC(UnkActor* self) {
    s32 count = getCount(fn_801F856C());
    s32 i;

    for (i = 0; i < count; i++) {
        UnkActor* actor = getActor(fn_801F856C(), i);

        if (actor != NULL && (actor->mType == 'SWT4' || actor->mType == 'LOSW') &&
            self->unk_0x170 == actor->unk_0x170) {
            u32 params = getParams(actor);
            s32 j;

            for (j = 0; j < 4; j++) {
                if (self->unk_0x244 == getSwitchId(params, j)) {
                    self->unk_0x258 = params >> 27;
                    if (fn_802D800C(fn_802D6A9C(), self->unk_0x258)) {
                        fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer, 0xBE);
                        if (self->unk_0x230 == NULL) {
                            self->unk_0x230 = fn_8013CC50(self->mLayer, &self->mPos, 0x428, 1, 0, NULL, NULL, 1, lbl_80540DC0);
                        }
                        if (self->unk_0x234 == NULL) {
                            self->unk_0x234 = fn_8013CC50(self->mLayer, &self->mPos, 0x429, 1, 0, NULL, NULL, 1, lbl_80540DC0);
                        }
                        self->unk_0x238 = 4;
                        break;
                    }
                }
            }
        }
    }
}
