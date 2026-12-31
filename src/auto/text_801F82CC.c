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
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 unk_0xC4;
    /* 0x0C5 */ u8 unk_0x0C5[0x11C - 0xC5];
    /* 0x11C */ u8 unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x160 - 0x11D];
    /* 0x160 */ struct UnkActor* mNext;
    /* 0x164 */ u8 unk_0x164[0x198 - 0x164];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x2018];
    /* 0x2018 */ UnkActor* mHead;
} UnkActorManager;

void fn_801F31C4(UnkActor* actor, UnkBox* box);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u8 UnkBox_intersects(const UnkBox* a, const UnkBox* b) {
    UnkBox box;
    u8 result;

    box.left = a->left;
    box.top = a->top;
    box.right = a->right;
    box.bottom = a->bottom;

    if (box.left <= b->left) {
        box.left = b->left;
    }
    if (box.top <= b->top) {
        box.top = b->top;
    }
    if (box.right >= b->right) {
        box.right = b->right;
    }
    if (box.bottom >= b->bottom) {
        box.bottom = b->bottom;
    }
    result = FALSE;
    if (box.right >= box.left && box.bottom >= box.top) {
        result = TRUE;
    }
    return result;
}

s32 fn_801F82CC(UnkActorManager* manager, UnkActor* self, u8 arg2, f32 maxHeightDiff) {
    UnkBox box;
    UnkBox otherBox;
    s32 id = -1;
    s32 layer;
    u8 ignoreHeight;
    UnkActor* actor;

    fn_801F31C4(self, &box);
    layer = self->mLayer;
    ignoreHeight = UnkScene_getUnk131DF(fn_802D6A9C(), layer);
    for (actor = manager->mHead; actor != NULL; actor = actor->mNext) {
        if (actor->unk_0x11C == 0) {
            continue;
        }
        if (actor->mLayer != self->mLayer) {
            continue;
        }
        if (actor->unk_0xC4 != 0) {
            continue;
        }
        if (!arg2 && actor->mType == 'ARIJ') {
            continue;
        }
        if (!ignoreHeight && __fabsf(self->unk_0x14 - actor->unk_0x14) > maxHeightDiff) {
            continue;
        }
        fn_801F31C4(actor, &otherBox);
        if (UnkBox_intersects(&otherBox, &box)) {
            id = actor->mId;
            break;
        }
    }
    return id;
}
