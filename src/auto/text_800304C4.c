/* Functions from 0x800304C4 to 0x800307D0, found by decomp-toolkit. */
#include "common.h"

typedef struct JKRHeap JKRHeap;

/* JSystem's JASOscillator::Data */
typedef struct JASOscillatorData {
    /* 0x00 */ s32 mTarget;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ const void* unk_0x08;
    /* 0x0C */ const void* unk_0x0C;
    /* 0x10 */ f32 mScale;
    /* 0x14 */ f32 unk_0x14;
} JASOscillatorData; /* size 0x18 */

/* JSystem's JASInstParam */
typedef struct JASInstParam {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u32 mWaveId;
    /* 0x1C */ JASOscillatorData** mOscData;
    /* 0x20 */ u32 mOscCount;
    /* 0x24 */ u8 mIsPercussion;
    /* 0x26 */ u16 mDirectRelease;
} JASInstParam; /* size 0x28 */

#pragma cplusplus on
/* This only declares the virtual function, to call it. */
class JASInstEffectVirtual {
public:
    /* 0x08 */ virtual void effect(u32 key, s32 velocity, JASInstParam* param);
};
#pragma cplusplus reset

typedef struct JASInstEffect {
    /* 0x0 */ struct JASInstEffect* mNext;
    /* 0x4 */ struct JASInstEffectVirtual* mObject;
} JASInstEffect;

typedef struct JASVeloRegion {
    /* 0x0 */ s32 mMaxVelocity;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ f32 unk_0x8;
    /* 0xC */ f32 unk_0xC;
} JASVeloRegion; /* size 0x10 */

/* names inferred from JAudio ('PERC' type id, one entry per key) */
typedef struct JASPerc {
    /* 0x00 */ f32 unk_0x0;
    /* 0x04 */ f32 unk_0x4;
    /* 0x08 */ f32 unk_0x8;
    /* 0x0C */ u16 unk_0xC;
    /* 0x10 */ JASInstEffect* mEffects;
    /* 0x14 */ u32 mVeloRegionCount;
    /* 0x18 */ JASVeloRegion* mVeloRegions;
} JASPerc; /* size 0x1C */

typedef struct JASDrumSet {
    /* 0x000 */ void* vtable;
    /* 0x004 */ JASPerc* mPercs[128];
} JASDrumSet; /* size 0x204 */

extern u8 lbl_80491A50[]; /* JASDrumSet vtable */
extern u8 lbl_804919BC[]; /* JASInst vtable */

extern const f32 lbl_8053B1B0; /* 1.0f */
extern const f32 lbl_8053B1B4; /* 0.0f */
extern const f32 lbl_8053B1B8; /* 0.5f */

/* fn_80030570's static locals */
extern JASOscillatorData lbl_804B2880;
extern JASOscillatorData* lbl_8053A350; /* &lbl_804B2880 */
extern s8 lbl_8053A354;                 /* lbl_8053A350's init guard */

void fn_80027B18(void* ptr, u32 size); /* JASCalc::bzero */
void dtor_80084580(void* ptr); /* operator delete */
void fn_800845A4(void* ptr); /* operator delete[] */
void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment); /* operator new[] */

void fn_80027B18(void* ptr, u32 size); /* JASCalc::bzero */
JASDrumSet* fn_800304C4(JASDrumSet* self) {
    self->vtable = lbl_804919BC;
    self->vtable = lbl_80491A50;
    fn_80027B18(self->mPercs, sizeof(self->mPercs));
    return self;
}

JASDrumSet* fn_80030514(JASDrumSet* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491A50;
        if (self != NULL) {
            self->vtable = lbl_804919BC;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" BOOL fn_80030570(JASDrumSet* self, s32 key, s32 velocity, JASInstParam* param) {
    JASPerc* perc;
    JASInstEffect* effect;
    u32 i;

    if ((u32)key >= 128) {
        return FALSE;
    }
    perc = self->mPercs[key];
    if (perc == NULL) {
        return FALSE;
    }

    param->unk_0x14 = 0;
    param->mIsPercussion = TRUE;
    param->mVolume = perc->unk_0x0;
    param->mPitch = perc->unk_0x4;
    param->mPan = perc->unk_0x8;
    param->mDirectRelease = perc->unk_0xC;

    lbl_804B2880.mTarget = 0;
    lbl_804B2880.unk_0x04 = lbl_8053B1B0;
    lbl_804B2880.unk_0x08 = NULL;
    lbl_804B2880.unk_0x0C = NULL;
    lbl_804B2880.mScale = lbl_8053B1B0;
    lbl_804B2880.unk_0x14 = lbl_8053B1B4;
    if (!lbl_8053A354) {
        lbl_8053A350 = &lbl_804B2880;
        lbl_8053A354 = TRUE;
    }
    param->mOscData = &lbl_8053A350;
    param->mOscCount = 1;

    for (effect = perc->mEffects; effect != NULL; effect = effect->mNext) {
        effect->mObject->effect(key, velocity, param);
    }

    for (i = 0; i < perc->mVeloRegionCount; i++) {
        JASVeloRegion* region = &perc->mVeloRegions[i];

        if (velocity <= region->mMaxVelocity) {
            param->mVolume *= region->unk_0x8;
            param->mPitch *= region->unk_0xC;
            param->mWaveId = region->unk_0x4;
            return TRUE;
        }
    }
    return FALSE;
}
#pragma cplusplus reset

void fn_800306DC(JASDrumSet* self, s32 index, JASPerc* perc) {
    self->mPercs[index] = perc;
}

void fn_800306EC(JASPerc* self) {
    self->unk_0x0 = lbl_8053B1B0;
    self->unk_0x4 = lbl_8053B1B0;
    self->unk_0x8 = lbl_8053B1B8;
    self->unk_0xC = 1000;
    self->mEffects = NULL;
    self->mVeloRegionCount = 0;
    self->mVeloRegions = NULL;
}

void fn_8003071C(JASPerc* self, u32 count, JKRHeap* heap) {
    fn_800845A4(self->mVeloRegions);
    self->mVeloRegions = fn_80084514(count * sizeof(JASVeloRegion), heap, 0);
    self->mVeloRegionCount = count;
}

JASVeloRegion* fn_8003077C(JASPerc* self, s32 index) {
    return &self->mVeloRegions[index];
}

void fn_8003078C(JASPerc* self, JASInstEffect* effect) {
    JASInstEffect* node = self->mEffects;

    if (node == NULL) {
        self->mEffects = effect;
        return;
    }
    while (node->mNext != NULL) {
        node = node->mNext;
    }
    node->mNext = effect;
}

void fn_800307BC(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0xC) = arg1;
}

s32 fn_800307C4(void) {
    return 0x50455243;
}

