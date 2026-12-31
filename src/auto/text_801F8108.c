// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x14 - 0x8];
    /* 0x014 */ f32 unk_0x14; // height
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

typedef struct UnkStruct_8053AAF8_04 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ UnkActorManager* unk_0x08;
} UnkStruct_8053AAF8_04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

#pragma cplusplus on

extern "C" void fn_801F31C4(UnkActor* actor, UnkBox* box);
extern "C" UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline UnkActorManager* getActorManager(void) {
    return lbl_8053AAF8->unk_0x04->unk_0x08;
}

static inline UnkActor* UnkActorManager_getActor(UnkActorManager* self, s32 index) {
    return self->mActors[index];
}

static inline u8 UnkBox_intersects(const UnkBox* a, const UnkBox* b) {
    f32 left;
    f32 bottom;
    f32 right;
    f32 top;
    u8 result;

    left = a->left;
    top = a->top;
    right = a->right;
    bottom = a->bottom;

    if (left <= b->left) {
        left = b->left;
    }
    if (top <= b->top) {
        top = b->top;
    }
    if (right >= b->right) {
        right = b->right;
    }
    if (bottom >= b->bottom) {
        bottom = b->bottom;
    }
    result = FALSE;
    if (right >= left && bottom >= top) {
        result = TRUE;
    }
    return result;
}

/* id of an active actor of one of the types ('NULL' ends the list) overlapping self, -1 if none */
static inline s32 UnkActorManager_findOverlap(UnkActorManager* manager, UnkActor* self, u32* types, s32 excludeId,
                                              f32 range) {
    UnkBox otherBox;
    UnkBox box;
    s32 foundId = -1;
    s32 layer = self->mLayer;
    u8 ignoreHeight = UnkScene_getUnk131DF(fn_802D6A9C(), layer);

    for (s32 i = 0; i < manager->mCount; i++) {
        UnkActor* actor = manager->mActors[i];

        if (actor == NULL) {
            continue;
        }
        if (actor->unk_0x11C == 0) {
            continue;
        }
        if (actor->mLayer != self->mLayer) {
            continue;
        }
        if (excludeId == actor->mId) {
            continue;
        }
        if (!ignoreHeight && __fabsf(self->unk_0x14 - actor->unk_0x14) > range) {
            continue;
        }
        for (u32* it = types; *it != 'NULL'; it++) {
            if (*it == actor->mType) {
                fn_801F31C4(self, &box);
                fn_801F31C4(actor, &otherBox);
                if (UnkBox_intersects(&box, &otherBox)) {
                    foundId = actor->mId;
                    break;
                }
            }
        }
        if (foundId >= 0) {
            break;
        }
    }
    return foundId;
}

extern "C" s32 fn_801F8108(UnkActor* self, f32 range, u32 type, s32 excludeId) {
    UnkBox otherBox;
    UnkBox box;
    u32 types[2] = { type, 'NULL' };
    UnkActorManager* manager = lbl_8053AAF8->unk_0x04->unk_0x08;
    s32 foundId = -1;
    s32 layer = self->mLayer;
    u8 ignoreHeight = UnkScene_getUnk131DF(fn_802D6A9C(), layer);

    for (s32 i = 0; i < manager->mCount; i++) {
        UnkActor* actor = manager->mActors[i];

        if (actor == NULL) {
            continue;
        }
        if (actor->unk_0x11C == 0) {
            continue;
        }
        if (actor->mLayer != self->mLayer) {
            continue;
        }
        if (excludeId == actor->mId) {
            continue;
        }
        if (!ignoreHeight && __fabsf(self->unk_0x14 - actor->unk_0x14) > range) {
            continue;
        }
        for (u32* it = types; *it != 'NULL'; it++) {
            if (*it == actor->mType) {
                fn_801F31C4(self, &box);
                fn_801F31C4(actor, &otherBox);
                if (UnkBox_intersects(&box, &otherBox)) {
                    foundId = actor->mId;
                    break;
                }
            }
        }
        if (foundId >= 0) {
            break;
        }
    }
    return foundId;
}
