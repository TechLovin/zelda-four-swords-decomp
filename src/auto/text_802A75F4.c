// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

class UnkActor_802A75F4 {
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual u8 unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54(s32 arg1);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x170 - 0x11D];
    /* 0x170 */ s32 unk_0x170;
    /* 0x174 */ u8 unk_0x174[0x1A0 - 0x174];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 mTileIndex;
    /* 0x248 */ u8 unk_0x248[0x258 - 0x248];
    /* 0x258 */ u16 mTile;
    /* 0x25A */ u8 unk_0x25A[0x25C - 0x25A];
    /* 0x25C */ u32 unk_0x25C; // id looked up in the parameters of the switches
    /* 0x260 */ u32 unk_0x260; // switch bit of the switch found
    /* 0x264 */ s32 mSwitch;   // switch bit, < 0: look for a switch actor
};

struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_802A75F4* mActors[0x400];
    /* 0x1008 */ s32 mCount;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

extern "C" {
extern const u32 lbl_8046C828[4]; /* bit offsets of the switch ids in the parameters */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AC98;

UnkActorManager* fn_801F856C(void);
s32 fn_80226AE0(const Vec3f* pos, s32 layer);
void fn_802A3884(void* self, const Vec3f* pos, s32 unused, s32 layer, s32 tile);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
s32 fn_802F9908(void* self, s32 layer, s32 index);
}

static inline s32 getCount(const UnkActorManager* self) {
    return self->mCount;
}

static inline UnkActor_802A75F4* getActor(const UnkActorManager* self, s32 index) {
    return self->mActors[index];
}

static inline u32 getParams(const UnkActor_802A75F4* self) {
    return self->mParams;
}

static inline u32 getSwitchId(u32 params, s32 index) {
    return (params >> lbl_8046C828[index]) & 0x1F;
}

static inline void updateTile(UnkActor_802A75F4* self) {
    self->mTileIndex = fn_80226AE0(&self->mPos, self->mLayer);
    self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, self->mTileIndex) & 0x3FF;
}

static inline void finish(UnkActor_802A75F4* self) {
    self->unkVirtual_0x54(-1);
    self->unk_0x11C = 0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802A75F4(UnkActor_802A75F4* self) {
    if (self->mState != 1) {
        return;
    }

    if (self->unkVirtual_0x34()) {
        updateTile(self);
        finish(self);
        return;
    }

    updateTile(self);
    if (self->mTile == 0x12 || self->mTile == 0x50 || self->mTile == 0x52 || self->mTile == 0x41 ||
        self->mTile == 0x43 || self->mTile == 0x68 || self->mTile == 0x6A || self->mTile == 0x15A ||
        self->mTile == 0x13 || self->mTile == 0x14 || self->mTile == 0x51) {
        self->mState = 2;
        if (self->mTile == 0x41) {
            self->mTile = 0x12;
        }

        s32 switchId = self->mSwitch;
        if (switchId < 0) {
            s32 count = getCount(fn_801F856C());

            for (s32 i = 0; i < count; i++) {
                UnkActor_802A75F4* actor = getActor(fn_801F856C(), i);

                if (actor != NULL && (actor->mType == 'SWT4' || actor->mType == 'LOSW') &&
                    self->unk_0x170 == actor->unk_0x170) {
                    u32 params = getParams(actor);

                    if ((params & 0x1F) == 1 || (params & 0x1F) == 2) {
                        for (s32 j = 0; j < 4; j++) {
                            if (self->unk_0x25C == getSwitchId(params, j)) {
                                self->unk_0x260 = params >> 27;
                                if (fn_802D800C(fn_802D6A9C(), self->unk_0x260)) {
                                    finish(self);
                                } else if (self->mTile == 0x13 || self->mTile == 0x51) {
                                    if (self->mTile == 0x13) {
                                        self->mTile = 0x12;
                                    } else {
                                        self->mTile = 0x51;
                                    }
                                    self->unkVirtual_0x30(0xFF, 0);
                                    fn_802A3884(lbl_8053AC98, &self->mPos, -1, self->mLayer, self->mTile);
                                }
                                break;
                            }
                        }
                    }
                }
            }

            if (self->mTile == 0x43 || self->mTile == 0x68 || self->mTile == 0x6A || self->mTile == 0x41) {
                if (self->unkVirtual_0x34()) {
                    finish(self);
                } else {
                    self->mState = 1;
                }
            }
        } else if (fn_802D800C(fn_802D6A9C(), switchId)) {
            finish(self);
        } else if (self->mTile == 0x43 || self->mTile == 0x68 || self->mTile == 0x6A) {
            self->mState = 1;
        }
    }
}
#pragma cplusplus reset
