// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size: 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ UnkRect rect;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkEntry_8020D60C; // size: 0x18

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; // size: 0x784

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; // size: 0xF0C

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

/* the actor fn_8031EB28 sets up */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240; /* scale */
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C; /* timer of 0x250 */
    /* 0x250 */ s32 unk_0x250; /* animation frame */
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258; /* rupee type */
    /* 0x25C */ s32 unk_0x25C; /* timer */
    /* 0x260 */ s32 unk_0x260; /* flag to set */
    /* 0x264 */ s16 unk_0x264;
    /* 0x268 */ JPABaseEmitter* unk_0x268;
} UnkActor;

extern const u32 lbl_80471708[4]; /* 'FIRE', 'BLZE', 'DDGO', 'NULL' */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541A20; /* 0.0f */
extern const f32 lbl_80541A24; /* 1.0f */
extern const f32 lbl_80541A28;
extern const f32 lbl_80541A2C;
extern const f32 lbl_80541A30;
extern const f32 lbl_80541A34;
extern const f32 lbl_80541A38;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F26CC(UnkActor* self, const u32* types); // ID of a touching actor of these types, or < 0
void fn_801F3668(UnkActor* self);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkStruct_804CB8B0* fn_8020D58C(void);
void fn_8020D8C0(UnkList_8020D60C* list, const UnkRect* rect, s32 layer, s32 id);
void fn_80239914(UnkRect* rect, s32 layer, s32 id);
s32 fn_8023AB94(UnkRect* rect, s32 layer, Vec2f* outPos);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541A24;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

/* adds the rect to the current hit list */
static inline void UnkActor_addHitRect(UnkActor* self, const UnkRect* rect) {
    UnkStruct_804CB8B0* manager;
    s32 layer;
    s32 id;

    id = self->mId;
    layer = self->mLayer;
    manager = fn_8020D58C();
    fn_8020D8C0(&manager->mLists[manager->unk_0x0], rect, layer, id);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void becomeInvalidEmitter(JPABaseEmitter* emitter) {
    emitter->mStatus |= 1;
    emitter->mMaxFrame = 1;
}

static inline void deleteEmitter(JPABaseEmitter** emitter) {
    if (*emitter != NULL) {
        becomeInvalidEmitter(*emitter);
        *emitter = NULL;
    }
}

static inline void addHitRect(const UnkRect* rect, s32 layer, s32 id) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    fn_8020D8C0(&manager->mLists[manager->unk_0x0], rect, layer, id);
}

static inline void setFlag(s32 flag) {
    if (flag > 0) {
        fn_802D8050(fn_802D6A9C(), flag, TRUE, 0xFF);
    }
}

void fn_8031E640(UnkActor* self) {
    UnkRect rect;
    Vec3f velocity;
    Vec2f pos;

    rect.left = self->unk_0x060.left;
    rect.top = self->unk_0x060.top;
    rect.right = self->unk_0x060.right;
    rect.bottom = self->unk_0x060.bottom;
    Vec2f_set(&pos, self->mPos.x, self->mPos.y);
    rect.left += pos.x;
    rect.top += pos.y;
    rect.right += pos.x;
    rect.bottom += pos.y;

    switch (self->mState) {
        case 0:
            fn_80239914(&rect, self->mLayer, self->mId);
            UnkActor_addHitRect(self, &rect);
            if (fn_8023AB94(&rect, self->mLayer, &pos) >= 0 || fn_801F26CC(self, lbl_80471708) >= 0) {
                if (self->unk_0x248 == 0) {
                    fn_801F0E34(self, 0x30005, 0);
                    fn_801F9484(fn_801F856C(), 'BLZE', self->mLayer, &self->mPos, 0, -1, -1);
                } else {
                    fn_8013CC50(self->mLayer, &self->mPos, 0x28D, 0, 0, NULL, NULL, 1, lbl_80541A28 * self->unk_0x240);
                    fn_8013CC50(self->mLayer, &self->mPos, 0x28E, 0, 0, NULL, NULL, 1, lbl_80541A28 * self->unk_0x240);
                    fn_801F0E34(self, 0x30061, 0);
                }
                self->mState = 1;
                self->unk_0x25C = 40;
            }
            break;
        case 1:
            fn_80239914(&rect, self->mLayer, self->mId);
            self->unk_0x25C--;
            if (self->unk_0x25C <= 0) {
                s32 id;
                s32 type = self->unk_0x258;

                if (type == 4 || type == 5) {
                    type -= 4;
                } else {
                    type += 4;
                }
                id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, type);
                setFlag(self->unk_0x260);
                if (id >= 0) {
                    UnkActor* rupee = fn_801F666C(fn_801F856C(), id);

                    if (rupee != NULL) {
                        Vec3f_set(&velocity, lbl_80541A20, lbl_80541A20, lbl_80541A2C);
                        Vec3f_copy(&rupee->mVelocity, &velocity);
                    }
                }
                fn_8013CC50(self->mLayer, &self->mPos, 0x19D, 0, 0, NULL, NULL, 1, lbl_80541A30);
                fn_801F3668(self);
            }
            break;
        case 3:
            if (self->mState == 3) {
                deleteEmitter(&self->unk_0x268);
            }
            /* fallthrough */
        case 2:
            self->unk_0x23C += lbl_80541A30;
            self->unk_0x238 -= lbl_80541A34;
            if (self->unk_0x238 < lbl_80541A30) {
                fn_801F3668(self);
            }
            break;
    }

    if (self->unk_0x248 == 1) {
        self->unk_0x24C--;
        if (self->unk_0x24C <= 0) {
            self->unk_0x250++;
            self->unk_0x250 &= 3;
            if (self->unk_0x250 == 0) {
                self->unk_0x24C = (s32)(lbl_80541A38 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 60;
            } else {
                self->unk_0x24C = 2;
            }
        }
    }
}
