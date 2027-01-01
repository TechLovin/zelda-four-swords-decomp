// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

struct SlotTable;

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct UnkBox {
    bool contains(const Vec2f& pos) const {
        return pos.x >= min.x && pos.y >= min.y && pos.x < max.x && pos.y < max.y;
    }

    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
}; // size 0x10

struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0xCC];
    /* 0x000CC */ UnkBox unk_0xCC; // layers 0-7
    /* 0x000DC */ u8 unk_0x000DC[0x131A8 - 0xDC];
    /* 0x131A8 */ s32 unk_0x131A8[4]; // actor id per player, -1 if none
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec2f mPos;
    /* 0x014 */ u8 unk_0x014[0x11C - 0x14];
    /* 0x11C */ u8 unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ s32 mType; // four character code
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 unk_0x230;
};

struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
};

extern "C" {
UnkScene* fn_802D6A9C(void);
void fn_802D39B8(UnkScene* self, s32 index, s32 value);
u8 fn_8023EBB8(s32 index);
s32 fn_8023EF50(s32 index);
SlotTable* fn_80204638(void);
void fn_802048F4(SlotTable* self);
void fn_801F7CAC(UnkActorManager* self);
}

static inline bool isPlayerActor(s32 id) {
    return id == fn_802D6A9C()->unk_0x131A8[0] || id == fn_802D6A9C()->unk_0x131A8[1] ||
           id == fn_802D6A9C()->unk_0x131A8[2] || id == fn_802D6A9C()->unk_0x131A8[3];
}

static inline void updatePlayerActorIds() {
    for (s32 i = 0; i < 4; i++) {
        fn_802D39B8(fn_802D6A9C(), i, -1);
        if (fn_8023EBB8(i)) {
            s32 id = fn_8023EF50(i);

            fn_802D39B8(fn_802D6A9C(), i, id);
        }
    }
}

/* deactivates the actors of layer 0 that are off screen, but the players' ones and a few types */
static inline void UnkActorManager_deactivateOffScreenActors(UnkActorManager* self) {
    UnkScene* scene = fn_802D6A9C();
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_802D39B8(fn_802D6A9C(), i, -1);
        if (fn_8023EBB8(i)) {
            s32 id = fn_8023EF50(i);

            fn_802D39B8(fn_802D6A9C(), i, id);
        }
    }

    s32 count = self->mCount;
    for (i = 0; i < count; i++) {
        if (self->mActors[i] != NULL && self->mActors[i]->unk_0x11C && self->mActors[i]->mLayer == 0 &&
            self->mActors[i]->mType != 'TZOK' && self->mActors[i]->mType != 'FAZR' &&
            self->mActors[i]->mType != 'DMGA' && !scene->unk_0xCC.contains(self->mActors[i]->mPos)) {
            s32 id = self->mActors[i]->mId;

            if (id != fn_802D6A9C()->unk_0x131A8[0] && id != fn_802D6A9C()->unk_0x131A8[1] &&
                id != fn_802D6A9C()->unk_0x131A8[2] && id != fn_802D6A9C()->unk_0x131A8[3]) {
                if (self->mActors[i]->mType != 'RANK' && self->mActors[i]->mType != 'GBAO') {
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

void fn_801F7CAC(UnkActorManager* self) {
    UnkScene* scene = fn_802D6A9C();

    updatePlayerActorIds();

    s32 count = self->mCount;
    for (s32 i = 0; i < count; i++) {
        if (self->mActors[i] != NULL && self->mActors[i]->unk_0x11C && self->mActors[i]->mLayer == 0 &&
            self->mActors[i]->mType != 'TZOK' && self->mActors[i]->mType != 'FAZR' &&
            self->mActors[i]->mType != 'DMGA' && !scene->unk_0xCC.contains(self->mActors[i]->mPos)) {
            s32 id = self->mActors[i]->mId;

            if (id != fn_802D6A9C()->unk_0x131A8[0] && id != fn_802D6A9C()->unk_0x131A8[1] &&
                id != fn_802D6A9C()->unk_0x131A8[2] && id != fn_802D6A9C()->unk_0x131A8[3]) {
                if (self->mActors[i]->mType != 'RANK' && self->mActors[i]->mType != 'GBAO') {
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
    fn_802048F4(fn_80204638());
}
