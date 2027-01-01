// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct JPAEmitterManager;
struct JPABaseEmitter;

struct Vec2f {
    void set(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct Rect {
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    void move(f32 x, f32 y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
};

struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
};

struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
}; /* size 0x784 */

struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
}; /* size 0xF0C */

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
};

/* same object as in text_80375F3C.c: a target switched by arrows */
struct UnkActor {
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

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect mRect; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ JPABaseEmitter* mEmitter; /* while on */
    /* 0x234 */ s32 mState;
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 mKind;
    /* 0x240 */ s32 unk_0x240; /* which player counts it is enabled for */
    /* 0x244 */ u8 mIsOn;
    /* 0x248 */ s32 mSwitch;
    /* 0x24C */ s32 mOnTime;
    /* 0x250 */ s32 mArrowId; /* the arrow that hit it last */
};

extern "C" {
extern void* lbl_8053AC98;
extern const f32 lbl_80542F20; /* 1.0f */
extern const f32 lbl_80542F24; /* 32.0f */

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
UnkStruct_8053AB10_0x28* fn_8013C824(void);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8108(UnkActor* self, f32 range, u32 type, s32 excludeId);
void* fn_801F856C(void); /* actor manager */
UnkStruct_804CB8B0* fn_8020D58C(void);
void fn_8020D7D0(UnkList_8020D60C* self, s32 id);
void fn_80239914(Rect* rect, s32 layer, s32 id);
s32 fn_8023BA68(Rect* rect, s32 layer, Vec2f* pos, s32 arg3);
void fn_802A3884(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 tile);
void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 tile);
void* fn_802D6A9C(void);
void fn_802D78B4(void* self, s32 index, u8 value);
}

static inline void addToCurrentList(s32 id) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    fn_8020D7D0(&manager->mLists[manager->unk_0x0], id);
}

static inline void setSceneSwitch(void* scene, s32 index, u8 value) {
    fn_802D78B4(scene, index, value);
}

static inline void turnOn(UnkActor* self) {
    self->unkVirtual_0x30(0xFF, 1);
    fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->mLayer, 0x35);
    fn_8013CC50(self->mLayer, &self->mPos, 0x181, 0, 0, NULL, NULL, 1, lbl_80542F20);
    fn_801F0E34(self, 0x3008F, 0);
}

static inline void turnOff(UnkActor* self) {
    self->unkVirtual_0x30(0xFF, 0);
    fn_802A3884(lbl_8053AC98, &self->mPos, 0, self->mLayer, 0xAC);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803759C4(UnkActor* self) {
    Vec2f pos;
    pos.set(self->mPos.x, self->mPos.y);
    Rect rect(self->mRect);

    rect.move(pos.x, pos.y);
    fn_80239914(&rect, self->mLayer, self->mId);
    addToCurrentList(self->mId);

    s32 arrowId = self->mArrowId;
    if (arrowId != -1) {
        UnkActor* arrow = (UnkActor*)fn_801F666C(fn_801F856C(), arrowId);
        if (arrow != NULL && arrow->mType == 'ARRW') {
            return;
        }
        self->mArrowId = -1;
    }

    switch (self->mState) {
    case 0:
        if (self->mTimer != 0) {
            self->mTimer--;
        } else {
            fn_8023BA68(&rect, self->mLayer, &pos, 1);
            s32 id = fn_801F8108(self, lbl_80542F24, 'ARRW', -1);
            if (id >= 0) {
                UnkActor* arrow = (UnkActor*)fn_801F666C(fn_801F856C(), id);
                if (arrow != NULL && arrow->mType == 'ARRW') {
                    self->mIsOn ^= 1;
                    self->mArrowId = id;
                    if (self->mKind >= 3) {
                        void* scene = fn_802D6A9C();
                        setSceneSwitch(scene, self->mSwitch, self->mIsOn);
                    }
                    if (self->mKind == 0 || self->mKind == 4) {
                        turnOn(self);
                        self->mState = 2;
                    } else {
                        if (self->mKind == 2) {
                            self->mState = 1;
                            self->mTimer = self->mOnTime;
                        } else {
                            self->mTimer = 25;
                        }
                        if (self->mIsOn == 0) {
                            turnOff(self);
                        } else {
                            turnOn(self);
                        }
                    }
                }
            }
        }
        break;
    case 1:
        if (self->mTimer != 0) {
            self->mTimer--;
            if (self->mTimer == 0) {
                self->mState = 0;
                turnOff(self);
                self->mIsOn = 0;
            }
        }
        break;
    case 2:
        self->mIsOn = 1;
        break;
    }

    if (self->mIsOn == 1) {
        if (self->mEmitter == NULL) {
            self->mEmitter = fn_8013CC50(self->mLayer, &self->mPos, 0x182, 0, 0, NULL, NULL, 1, lbl_80542F20);
        }
    } else if (self->mEmitter != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;

        fn_800EC240(manager, self->mEmitter);
        self->mEmitter = 0;
    }
}
#pragma cplusplus reset
