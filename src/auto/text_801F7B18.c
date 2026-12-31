// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SlotTable SlotTable;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131A8];
    /* 0x131A8 */ s32 unk_0x131A8[4]; /* actor id per player, -1 if none */
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ s32 mType; /* four character code */
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230;
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

#pragma cplusplus on

extern "C" UnkScene* fn_802D6A9C(void);
extern "C" void fn_802D39B8(UnkScene* self, s32 index, s32 value);
extern "C" u8 fn_8023EBB8(s32 index);
extern "C" s32 fn_8023EF50(s32 index);
extern "C" SlotTable* fn_80204638(void);
extern "C" void fn_802048F4(SlotTable* self);

/* stores the actor id of every player in the scene, -1 for the missing ones */
static inline void updatePlayerIds(void) {
    s32 i;
    s32 id;

    for (i = 0; i < 4; i++) {
        fn_802D39B8(fn_802D6A9C(), i, -1);
        if (fn_8023EBB8(i)) {
            id = fn_8023EF50(i);
            fn_802D39B8(fn_802D6A9C(), i, id);
        }
    }
}

static inline UnkActor* UnkActorManager_getActor(UnkActorManager* self, s32 index) {
    return self->mActors[index];
}

static inline s32 UnkActorManager_getCount(UnkActorManager* self) {
    return self->mCount;
}

/* deactivates every actor but the players' ones and a few types */
static inline void UnkActorManager_deactivateActors(UnkActorManager* self) {
    s32 count = self->mCount;
    s32 i;

    for (i = 0; i < count; i++) {
        if (UnkActorManager_getActor(self, i) != NULL && UnkActorManager_getActor(self, i)->unk_0x11C &&
            UnkActorManager_getActor(self, i)->mType != 'TZOK') {
            s32 id = UnkActorManager_getActor(self, i)->mId;

            if (id != fn_802D6A9C()->unk_0x131A8[0] && id != fn_802D6A9C()->unk_0x131A8[1] &&
                id != fn_802D6A9C()->unk_0x131A8[2] && id != fn_802D6A9C()->unk_0x131A8[3]) {
                if (self->mActors[i]->mType != 'RANK' && self->mActors[i]->mType != 'GBAO' &&
                    self->mActors[i]->mType != 'ENDM' && self->mActors[i]->mType != 'DMGA') {
                    if (self->mActors[i]->mType == 'RASN') {
                        if (self->mActors[i]->unk_0x230 == 0) {
                            self->mActors[i]->unk_0x11C = FALSE;
                        }
                    } else {
                        self->mActors[i]->unk_0x11C = FALSE;
                    }
                }
            }
        }
    }
}

extern "C" void fn_801F7B18(UnkActorManager* self) {
    fn_802D6A9C();
    for (s32 i = 0; i < 4; i++) {
        fn_802D39B8(fn_802D6A9C(), i, -1);
        if (fn_8023EBB8(i)) {
            s32 id = fn_8023EF50(i);

            fn_802D39B8(fn_802D6A9C(), i, id);
        }
    }

    s32 count = self->mCount;
    for (s32 i = 0; i < count; i++) {
        if (self->mActors[i] != NULL && self->mActors[i]->unk_0x11C && self->mActors[i]->mType != 'TZOK') {
            s32 id = self->mActors[i]->mId;

            if (id != fn_802D6A9C()->unk_0x131A8[0] && id != fn_802D6A9C()->unk_0x131A8[1] &&
                id != fn_802D6A9C()->unk_0x131A8[2] && id != fn_802D6A9C()->unk_0x131A8[3]) {
                UnkActor* actor = self->mActors[i];

                if (actor->mType != 'RANK' && actor->mType != 'GBAO' && actor->mType != 'ENDM' &&
                    actor->mType != 'DMGA') {
                    if (actor->mType == 'RASN') {
                        if (actor->unk_0x230 == 0) {
                            actor->unk_0x11C = FALSE;
                        }
                    } else {
                        actor->unk_0x11C = FALSE;
                    }
                }
            }
        }
    }
    fn_802048F4(fn_80204638());
}
