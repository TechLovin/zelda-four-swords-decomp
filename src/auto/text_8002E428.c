/* Functions from 0x8002E428 to 0x8002E8B4, found by decomp-toolkit. */
#include "common.h"

typedef struct JKRHeap JKRHeap;

/* velocity region */
typedef struct UnkEntry_8002E800 {
    /* 0x0 */ s32 mMaxVelocity;
    /* 0x4 */ u32 mWaveId;
    /* 0x8 */ f32 unk_0x8;
    /* 0xC */ f32 unk_0xC;
} UnkEntry_8002E800; /* size 0x10 */

/* key region */
typedef struct UnkTable_8002E800 {
    /* 0x0 */ s32 unk_0x0; /* highest key */
    /* 0x4 */ u32 mCount;
    /* 0x8 */ UnkEntry_8002E800* mEntries;
} UnkTable_8002E800; /* size 0xC */

/* JSystem's JASInstParam */
typedef struct JASInstParam {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u32 mWaveId;
    /* 0x1C */ void* const* mOscData;
    /* 0x20 */ u32 mOscCount;
    /* 0x24 */ u8 mIsPercussion;
    /* 0x26 */ u16 mDirectRelease;
} JASInstParam; /* size 0x28 */

#pragma cplusplus on
/* This only declares the virtual function, to call it. */
class JASInstEffectVirtual {
public:
    /* 0x08 */ virtual void effect(s32 key, s32 velocity, JASInstParam* param);
};
#pragma cplusplus reset

typedef struct JASInstEffect {
    /* 0x0 */ struct JASInstEffect* mNext;
    /* 0x4 */ struct JASInstEffectVirtual* mObject;
} JASInstEffect;

/* names inferred from JAudio ('BSIC' type id, key map of 0xC byte entries) */
typedef struct JASBasicInst {
    /* 0x00 */ void* vtable;
    /* 0x04 */ f32 unk_0x4;
    /* 0x08 */ f32 unk_0x8;
    /* 0x0C */ void* mOscs[2];
    /* 0x14 */ JASInstEffect* mEffects;
    /* 0x18 */ u32 mKeymapCount;
    /* 0x1C */ UnkTable_8002E800* mKeymap;
} JASBasicInst; /* size 0x20 */

extern u8 lbl_804919A8[]; /* JASBasicInst vtable */
extern u8 lbl_804919BC[]; /* JASInst (base class) vtable */
extern const f32 lbl_8053B180; /* 1.0f */

void fn_80027B18(void* ptr, u32 size); /* JASCalc::bzero */
void dtor_80084580(void* ptr); /* operator delete */
void fn_800845A4(void* ptr); /* operator delete[] */
void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment); /* operator new[] */
void fn_80066F08(void* array, void* dtor); /* __destroy_new_array */
void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count); /* __construct_new_array */

UnkTable_8002E800* fn_8002E74C(UnkTable_8002E800* self, s16 shouldDelete);
void fn_8002E890(UnkTable_8002E800* self);
UnkEntry_8002E800* fn_8002E824(UnkTable_8002E800* self, u32 index);

static inline void JASInstParam_init(JASInstParam* param, f32 volume, f32 pitch, void* const* oscs, u32 oscCount) {
    param->unk_0x14 = 0;
    param->mIsPercussion = FALSE;
    param->mOscData = oscs;
    param->mOscCount = oscCount;
    param->mVolume = volume;
    param->mPitch = pitch;
}

JASBasicInst* fn_8002E428(JASBasicInst* self) {
    self->vtable = lbl_804919BC;
    self->vtable = lbl_804919A8;
    self->unk_0x4 = lbl_8053B180;
    self->unk_0x8 = lbl_8053B180;
    self->mEffects = NULL;
    self->mKeymapCount = 0;
    self->mKeymap = NULL;
    fn_80027B18(self->mOscs, sizeof(self->mOscs));
    return self;
}

JASBasicInst* fn_8002E494(JASBasicInst* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_804919A8;
        fn_80066F08(self->mKeymap, (void*)fn_8002E74C);
        if (self != NULL) {
            self->vtable = lbl_804919BC;
        }
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" BOOL fn_8002E510(const JASBasicInst* self, s32 key, s32 velocity, JASInstParam* param) {
    void* const* oscs = self->mOscs;
    f32 pitch;
    f32 volume;
    JASInstEffect* effect;
    UnkTable_8002E800* keymap;
    UnkTable_8002E800* keyRegion;

    volume = self->unk_0x4;
    pitch = self->unk_0x8;
    effect = self->mEffects;

    param->unk_0x14 = 0;
    param->mIsPercussion = FALSE;
    param->mOscData = oscs;
    param->mOscCount = 2;
    param->mVolume = volume;
    param->mPitch = pitch;

    for (; effect != NULL; effect = effect->mNext) {
        effect->mObject->effect(key, velocity, param);
    }

    keymap = self->mKeymap;
    keyRegion = 0;
    for (u32 i = 0; i < self->mKeymapCount; i++) {
        if (key <= keymap[i].unk_0x0) {
            keyRegion = &keymap[i];
            break;
        }
    }
    if (keyRegion == NULL) {
        return FALSE;
    }

    for (u32 i = 0; i < keyRegion->mCount; i++) {
        UnkEntry_8002E800* veloRegion = fn_8002E824(keyRegion, i);

        if (velocity <= veloRegion->mMaxVelocity) {
            param->mVolume *= veloRegion->unk_0x8;
            param->mPitch *= veloRegion->unk_0xC;
            param->mWaveId = veloRegion->mWaveId;
            return TRUE;
        }
    }
    return FALSE;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_8002E65C(JASBasicInst* self, u32 count, JKRHeap* heap) {
    void* block;

    fn_80066F08(self->mKeymap, (void*)fn_8002E74C);
    /* new (heap, 0) UnkTable_8002E800[count] */
    block = fn_80084514(count * sizeof(UnkTable_8002E800) + 0x10, heap, 0);
    self->mKeymap = (UnkTable_8002E800*)fn_800671B0(block, (void*)fn_8002E890, (void*)fn_8002E74C,
                                                    sizeof(UnkTable_8002E800), count);
    self->mKeymapCount = count;
}

void fn_8002E6E8(JASBasicInst* self, JASInstEffect* effect) {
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

void fn_8002E718(JASBasicInst* self, s32 index, void* osc) {
    self->mOscs[index] = osc;
}

UnkTable_8002E800* fn_8002E728(JASBasicInst* self, u32 index) {
    if (index >= self->mKeymapCount) {
        return NULL;
    }
    return &self->mKeymap[index];
}

UnkTable_8002E800* fn_8002E74C(UnkTable_8002E800* self, s16 shouldDelete) {
    if (self != NULL) {
        fn_800845A4(self->mEntries);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8002E7A0(UnkTable_8002E800* self, u32 count, JKRHeap* heap) {
    fn_800845A4(self->mEntries);
    self->mEntries = fn_80084514(count * sizeof(UnkEntry_8002E800), heap, 0);
    self->mCount = count;
}

UnkEntry_8002E800* fn_8002E800(UnkTable_8002E800* self, u32 index) {
    if (index >= self->mCount) {
        return NULL;
    }
    return &self->mEntries[index];
}

UnkEntry_8002E800* fn_8002E824(UnkTable_8002E800* self, u32 index) {
    if (index >= self->mCount) {
        return NULL;
    }
    return &self->mEntries[index];
}

void* fn_8002E848(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804919BC;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8002E890(UnkTable_8002E800* self) {
    self->unk_0x0 = -1;
    self->mCount = 0;
    self->mEntries = NULL;
}

s32 fn_8002E8A8(void) {
    return 0x42534943;
}

