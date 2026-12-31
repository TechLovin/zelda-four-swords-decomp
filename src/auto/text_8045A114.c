// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;
typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

/* JAudio2's JASSoundParams */
typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
} JASSoundParams; // size 0x14

typedef struct AudibleChannel {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ f32 mPosX;
    /* 0x18 */ f32 mPosY;
    /* 0x1C */ f32 mPosZ;
    /* 0x20 */ f32 mDistance;
} AudibleChannel;

struct Audible;

typedef struct AudibleVtable {
    /* 0x00 */ void* unk_0x00[3];
    /* 0x0C */ JASSoundParams* (*getOuterParams)(struct Audible* self, int channelIndex);
} AudibleVtable;

typedef struct Audible {
    /* 0x00 */ AudibleVtable* vtable;
    /* 0x04 */ u8 unk_0x04[0xC];
    /* 0x10 */ u8 unk_0x10_0 : 5;
    u8 mCalcVolume : 1;
    u8 mCalcFxMix : 1;
    u8 unk_0x10_7 : 1;
    /* 0x11 */ u8 mCalcPan : 1;
    u8 mCalcDolby : 1;
    u8 mPanFlags : 6;
    /* 0x12 */ u8 unk_0x12[6];
    /* 0x18 */ AudibleChannel* mChannels[1];
} Audible;

#pragma cplusplus on
struct JAIAudible {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual JASSoundParams* getOuterParams(int channelIndex);

    /* 0x04 */ u8 unk_0x04[0xC];
    /* 0x10 */ u8 unk_0x10_0 : 5;
    /* 0x10 */ u8 mCalcVolume : 1;
    /* 0x10 */ u8 mCalcFxMix : 1;
    /* 0x10 */ u8 unk_0x10_7 : 1;
    /* 0x11 */ u8 mCalcPan : 1;
    /* 0x11 */ u8 mCalcDolby : 1;
    /* 0x11 */ u8 mPanFlags : 6;
    /* 0x12 */ u8 unk_0x12[6];
    /* 0x18 */ AudibleChannel* mChannels[1];
};
#pragma cplusplus reset

typedef struct Audience {
    /* 0x00 */ void* vtable;
    /* 0x04 */ f32 mMaxDistance;
    /* 0x08 */ f32 mMinDistance;
    /* 0x0C */ f32 mMinVolume;
    /* 0x10 */ f32 mDolbyFrontDistance;
    /* 0x14 */ f32 mDolbyBehindDistance;
    /* 0x18 */ f32 mDolbyBehindMax;
    /* 0x1C */ f32 mDolbyCenter;
    /* 0x20 */ f32 mDolbyFrontMax;
    /* 0x24 */ f32 mFxMixMin;
    /* 0x28 */ f32 mFxMixMax;
    /* 0x2C */ f32 mPanPower;
    /* 0x30 */ u8 unk_0x30[0xC];
    /* 0x3C */ f32 mDolbyFrontScale;
    /* 0x40 */ f32 mDolbyBehindScale;
    /* 0x44 */ f32 mVolumeScale;
    /* 0x48 */ u8 unk_0x48[4];
    /* 0x4C */ f32 mFxMixScale;
    /* 0x50 */ s32 mNumPlayers;
} Audience;

#define lbl_80543EB0 0.0f
#define lbl_80543EB4 1.0f
#define lbl_80543EC4 0.5f
#define lbl_80543ED0 32.0f
extern f32 lbl_80539D44[];     // __float_epsilon

static inline void JASSoundParams_init(JASSoundParams* params) {
    params->mVolume = lbl_80543EB4;
    params->mPitch = lbl_80543EB4;
    params->mFxMix = lbl_80543EB0;
    params->mPan = lbl_80543EC4;
    params->mDolby = lbl_80543EB0;
}

static inline f32 clamp01(f32 value) {
    if (value < lbl_80543EB0) {
        return lbl_80543EB0;
    }
    if (value > lbl_80543EB4) {
        return lbl_80543EB4;
    }
    return value;
}

static inline f32 Audience_calcVolume(const Audience* self, f32 distance) {
    if (distance > self->mMaxDistance) {
        return self->mMinVolume;
    }
    if (distance < self->mMinDistance) {
        return lbl_80543EB4;
    }
    return clamp01(lbl_80543EB4 + self->mVolumeScale * (distance - self->mMinDistance));
}

static inline f32 Audience_calcDolby(const Audience* self, f32 z) {
    if (z > self->mDolbyBehindDistance) {
        return self->mDolbyBehindMax;
    }
    if (z < self->mDolbyFrontDistance) {
        return self->mDolbyFrontMax;
    }
    if (z < lbl_80543EB0) {
        return self->mDolbyCenter + self->mDolbyFrontScale * z;
    }
    return self->mDolbyCenter + self->mDolbyBehindScale * z;
}

static inline f32 Audience_calcPan(const Audience* self, const AudibleChannel* channel) {
    f32 distance = channel->mDistance;
    f32 ratio;

    if (distance <= lbl_80543ED0 * lbl_80539D44[0]) {
        ratio = lbl_80543EB0;
    } else {
        ratio = channel->mPosX / distance;
    }
    return lbl_80543EC4 + ratio * self->mPanPower;
}

static inline f32 Audience_calcFxMix(const Audience* self, f32 distance) {
    if (distance > self->mMaxDistance) {
        return self->mFxMixMax;
    }
    if (distance < self->mMinDistance) {
        return self->mFxMixMin;
    }
    return self->mFxMixMin + self->mFxMixScale * (distance - self->mMinDistance);
}

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern void fn_80028974(GlobalObject* object);
extern void* fn_80021D0C(GlobalObject* object, s16 flag);
extern void* fn_80021CB8(GlobalObject* object, s16 flag);
extern void* fn_80021C64(GlobalObject* object, s16 flag);
extern void* fn_80021C10(GlobalObject* object, s16 flag);
extern void* fn_80021BBC(GlobalObject* object, s16 flag);
extern void* fn_80021B68(GlobalObject* object, s16 flag);
extern void* fn_80021B14(GlobalObject* object, s16 flag);
extern void* fn_80021AC0(GlobalObject* object, s16 flag);
extern void* fn_80021A6C(GlobalObject* object, s16 flag);
static DestructorChain lbl_8052DBE0;
static DestructorChain lbl_804B214C;
static DestructorChain lbl_804B2158;
static DestructorChain lbl_804B2164;
static DestructorChain lbl_804B2170;
static DestructorChain lbl_804B217C;
static DestructorChain lbl_804B2188;
static DestructorChain lbl_804B2194;
static DestructorChain lbl_804B21A0;
extern GlobalObject lbl_804B21AC;
extern GlobalObject lbl_804B21BC;
extern GlobalObject lbl_804B21CC;
extern GlobalObject lbl_804B21DC;
extern GlobalObject lbl_804B21EC;
extern GlobalObject lbl_804B21FC;
extern GlobalObject lbl_804B220C;
extern GlobalObject lbl_804B221C;
extern GlobalObject lbl_804B222C;
extern s8 lbl_8053A2AC;
extern s8 lbl_8053A2AD;
extern s8 lbl_8053A2AE;
extern s8 lbl_8053A2AF;
extern s8 lbl_8053A2B0;
extern s8 lbl_8053A2B1;
extern s8 lbl_8053A2B2;
extern s8 lbl_8053A2B3;
extern s8 lbl_8053A2B4;
void fn_8045A114(void) {
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_8052DBE0);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_804B214C);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_804B2158);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_804B2164);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_804B2170);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_804B217C);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_804B2188);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_804B2194);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_804B21A0);
        lbl_8053A2B4 = 1;
    }
}

extern void* lbl_80495450[];
extern void* lbl_80495480[];
extern void* lbl_804954D8[];
extern void* lbl_804954F8[];
extern void* lbl_804B2074[];
extern void* fn_80021D60(void* self, s16 shouldDelete);
extern void dtor_80084580(void* self);
void** fn_8045A338(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_804B2074;
        if (self != NULL) {
            *self = lbl_804954D8;
            if (self != NULL) {
                *self = lbl_804954F8;
                if (self != NULL) {
                    *self = lbl_80495480;
                    if (self != NULL) {
                        *self = lbl_80495450;
                        fn_80021D60(self, 0);
                    }
                }
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern void fn_8002DC74(JASSoundParams* self, const JASSoundParams* a, const JASSoundParams* b);
#pragma cplusplus on
extern "C" void fn_8002DC74(JASSoundParams* self, const JASSoundParams* a, const JASSoundParams* b);
extern "C" void fn_8045A3D8(Audience* self, const JASSoundParams* inParams, JAIAudible* audible, int channelIndex) {
    JASSoundParams params;
    AudibleChannel* channel = audible->mChannels[channelIndex];

    if (channel != NULL) {
        JASSoundParams_init(&params);
        if (audible->mCalcVolume) {
            params.mVolume = Audience_calcVolume(self, channel->mDistance);
        } else {
            params.mVolume = 1.0f;
        }
        if (audible->mCalcDolby) {
            params.mDolby = Audience_calcDolby(self, channel->mPosZ);
        } else {
            params.mDolby = self->mDolbyCenter;
        }
        if (audible->mCalcPan) {
            u32 isPanSet = audible->mPanFlags & 1;
            if (!isPanSet || (isPanSet && (audible->mPanFlags & 2))) {
                if (self->mNumPlayers > 2) {
                    params.mPan = (channelIndex & 1) ? 1.0f : 0.0f;
                } else {
                    params.mPan = Audience_calcPan(self, channel);
                }
                audible->mPanFlags |= 2;
            } else {
                params.mPan = 0.5f;
            }
        }
        params.mPitch = 1.0f;
        params.mFxMix = audible->mCalcFxMix ? Audience_calcFxMix(self, channel->mDistance) : 0.0f;
        fn_8002DC74(audible->getOuterParams(channelIndex), inParams, &params);
    }
}
#pragma cplusplus reset
