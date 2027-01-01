// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;
typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; /* size 0x784 */

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; /* size 0xF0C */

/* same actor as in text_8011E4FC.c; it burns away when it touches fire */
typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ UnkRect unk_0x060; /* relative to mPos */
    /* 0x070 */ UnkRect unk_0x070; /* relative to mPos */
    /* 0x080 */ u8 unk_0x080[0x100 - 0x80];
    /* 0x100 */ JPABaseEmitter* unk_0x100;
    /* 0x104 */ JPABaseEmitter* unk_0x104;
    /* 0x108 */ u8 unk_0x108[0x198 - 0x108];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230; /* 1: small */
    /* 0x234 */ s32 mState; /* 0: whole, 1: burning, 2: gone */
    /* 0x238 */ s32 unk_0x238; /* sound when burnt */
    /* 0x23C */ s32 mDrop; /* index into lbl_80464BE8, 0: none */
    /* 0x240 */ f32 mSize;
    /* 0x244 */ u8 anim[0x27C - 0x244]; /* AnimPlayer */
    /* 0x27C */ JPABaseEmitter* unk_0x27C;
} Actor;

extern const s32 lbl_80464BE8[9]; /* types of the dropped actors */
extern const s32 lbl_80464C0C[9]; /* their parameters */
extern const f32 lbl_8053C8B8; /* 0.0f */
extern const f32 lbl_8053C8BC;
extern const f32 lbl_8053C8C0;
extern const f32 lbl_8053C8D4; /* 0.1f */
extern const f32 lbl_8053C8D8; /* -0.02f */

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
UnkStruct_8053AB10_0x28* fn_8013C824(void);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801CC538(s32 index, const Vec2f* pos, Vec3f* outDelta, s32* outId);
u8 fn_801CC640(s32 playerIndex, s32* outId, Vec3f* pos);
u8 fn_801CC820(s32 playerIndex, Vec3f* pos);
s32 fn_801CD950(f32* value, f32 target, f32 step); /* 0 once the value is at the target */
void fn_801D1C18(AnimPlayer* anim);
void fn_801F0D20(Actor* self, u32 soundId);
void fn_801F0E34(Actor* self, u32 soundId, s32 arg2);
s32 fn_801F2718(Actor* self, u32 type); /* id of a touching actor of that type */
s32 fn_801F285C(Actor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
void fn_801F3668(Actor* self);
void fn_801F5930(Actor* self);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkStruct_804CB8B0* fn_8020D58C(void);
void fn_8020D7D0(UnkList_8020D60C* self, s32 id);
u8 fn_802379E4(s32 player, const Vec2f* pos);
void fn_80239914(UnkRect* rect, s32 layer, s32 id);
/* these return a player index, or < 0 */
s32 fn_8023AA18(const UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AB94(UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AC74(UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AD54(UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AE34(UnkRect* rect, s32 layer, Vec2f* outPos);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkRect_setMoved(UnkRect* self, const UnkRect* src, f32 x, f32 y) {
    self->left = src->left;
    self->top = src->top;
    self->right = src->right;
    self->bottom = src->bottom;
    self->left += x;
    self->top += y;
    self->right += x;
    self->bottom += y;
}

static inline void Actor_getRect(Actor* self, UnkRect* rect) {
    rect->left = self->unk_0x060.left;
    rect->top = self->unk_0x060.top;
    rect->right = self->unk_0x060.right;
    rect->bottom = self->unk_0x060.bottom;
    rect->left += self->mPos.x;
    rect->top += self->mPos.y;
    rect->right += self->mPos.x;
    rect->bottom += self->mPos.y;
}

/* whether a player's sword hits it */
static inline u8 Actor_checkPlayer(Actor* self) {
    s32 player = fn_801F285C(self, NULL, NULL, 1, -1);

    if (player >= 0) {
        Vec2f hitPos;

        fn_801F0E34(self, 0x400D1, 0);
        Vec2f_set(&hitPos, self->mPos.x, self->mPos.y);
        fn_802379E4(player, &hitPos);
        return TRUE;
    }
    return FALSE;
}

/* whether something thrown by a player hits it */
static inline u8 Actor_checkItems(Actor* self) {
    UnkRect rect;
    Vec2f pos;
    Vec3f delta;
    s32 player;

    Vec2f_set(&pos, lbl_8053C8B8, lbl_8053C8B8);
    UnkRect_setMoved(&rect, &self->unk_0x070, self->mPos.x, self->mPos.y - self->mPos.z);
    if (fn_8023AA18(&rect, self->mLayer, &pos) >= 0) {
        return TRUE;
    }
    player = fn_8023AE34(&rect, self->mLayer, &pos);
    if (player >= 0) {
        fn_801CC820(player, NULL);
        return TRUE;
    }
    player = fn_8023AC74(&rect, self->mLayer, &pos);
    if (player >= 0) {
        fn_801CC538(player, &pos, &delta, NULL);
        return TRUE;
    }
    player = fn_8023AD54(&rect, self->mLayer, &pos);
    if (player >= 0) {
        fn_801CC640(player, NULL, NULL);
        return TRUE;
    }
    return FALSE;
}

static inline u8 Actor_isTouchingFire(Actor* self) {
    UnkRect rect;
    Vec2f pos;

    Actor_getRect(self, &rect);
    pos.y = pos.x = lbl_8053C8B8;
    if (fn_8023AB94(&rect, self->mLayer, &pos) >= 0 || fn_801F2718(self, 'FIRE') >= 0) {
        return TRUE;
    }
    return FALSE;
}

static inline void removeFromList(s32 id) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    fn_8020D7D0(&manager->mLists[manager->unk_0x0], id);
}

static inline void Actor_removeFromList(Actor* self) {
    UnkStruct_804CB8B0* manager;
    s32 id;

    id = self->mId;
    manager = fn_8020D58C();
    fn_8020D7D0(&manager->mLists[manager->unk_0x0], id);
}

static inline void Actor_spawn(Actor* self, s32 type, s32 params) {
    fn_801F9484(fn_801F856C(), type, self->mLayer, &self->mPos, params, -1, -1);
}

void fn_8011E030(Actor* self) {
    UnkRect rect;
    UnkStruct_804CB8B0* manager;
    s32 id;

    fn_801F5930(self);
    Actor_getRect(self, &rect);

    switch (self->mState) {
        case 2:
            break;
        case 0:
            fn_80239914(&rect, self->mLayer, self->mId);
            if (!Actor_checkPlayer(self) && !Actor_checkItems(self)) {
                if (Actor_isTouchingFire(self)) {
                    s32 layer;

                    if (self->unk_0x100 != NULL) {
                        JPAEmitterManager* emitterManager = fn_8013C824()->unk_0x0C;
                        fn_800EC240(emitterManager, self->unk_0x100);
                        self->unk_0x100 = NULL;
                    }
                    if (self->unk_0x104 != NULL) {
                        JPAEmitterManager* emitterManager = fn_8013C824()->unk_0x0C;
                        fn_800EC240(emitterManager, self->unk_0x104);
                        self->unk_0x104 = NULL;
                    }
                    layer = self->mLayer;
                    if (layer == 0) {
                        f32 scale = lbl_8053C8BC;

                        if (self->unk_0x230 == 1) {
                            scale = lbl_8053C8C0;
                        }
                        self->unk_0x27C = fn_8013CC50(layer, &self->mPos, 0x28D, 1, 0, NULL, NULL, 1, scale);
                        fn_8013CC50(self->mLayer, &self->mPos, 0x28E, 1, 0, NULL, NULL, 1, scale);
                    }
                    fn_801F0E34(self, 0x30061, 0);
                    self->mState = 1;
                } else {
                    id = self->mId;
                    manager = fn_8020D58C();
                    fn_8020D7D0(&manager->mLists[manager->unk_0x0], id);
                }
            }
            break;
        case 1:
            if (fn_801CD950(&self->mSize, lbl_8053C8D4, lbl_8053C8D8) == 0) {
                JPABaseEmitter* emitter = self->unk_0x27C;

                if (emitter != NULL) {
                    emitter->mFlags |= 1;
                    emitter->unk_0x24 = 1;
                }
                switch (self->unk_0x238) {
                    case 0:
                        break;
                    case 1:
                        fn_801F0D20(self, 3);
                        break;
                    case 2:
                        fn_801F0D20(self, 0x42);
                        break;
                    case 3:
                        fn_801F0D20(self, 6);
                        break;
                }
                if (self->mDrop != 0) {
                    Actor_spawn(self, lbl_80464BE8[self->mDrop], lbl_80464C0C[self->mDrop]);
                }
                fn_801F3668(self);
                self->mState = 2;
            }
            break;
    }

    Vec3f_set(&self->mScale, self->mSize, self->mSize, self->mSize);
    fn_801D1C18((AnimPlayer*)self->anim);
}
