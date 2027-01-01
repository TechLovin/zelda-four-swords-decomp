// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    Vec3f& operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

struct Rect {
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    void move(const f32& x, const f32& y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkAnim;

/* The path of a 'RAIL' actor, see text_800FE3EC.c */
struct UnkStruct_800FD498 {
    void setNearest(u8 idx) {
        if (idx < mCount) {
            mNearest = idx;
        }
    }

    /* 0x00 */ u8 mId;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 mCount;
    /* 0x03 */ u8 mNearest;
    /* 0x04 */ void* mEntries[49];
}; // size 0xC8

/* Same object as in text_801053E8.c: a platform that follows a rail */
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f mPrevPos;
    /* 0x024 */ u8 unk_0x024[0x3C - 0x24];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect mRect; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x11C - 0x70];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ UnkStruct_800FD498 mRail;
    /* 0x2F8 */ u8 unk_0x2F8[0x354 - 0x2F8];
    /* 0x354 */ s32 mRailId;
    /* 0x358 */ s32 mSpeed;
    /* 0x35C */ u8 unk_0x35C[0x360 - 0x35C];
    /* 0x360 */ s32 mTimer;
    /* 0x364 */ s32 mStartIndex; // on the rail
    /* 0x368 */ s32 mSwitch;     // removes the actor when set
    /* 0x36C */ u8 unk_0x36C[0x370 - 0x36C];
    /* 0x370 */ s32 mState;
    /* 0x374 */ u8 mAnim[0x4]; // UnkAnim, size not known
};

struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
};

extern "C" {
extern const f32 lbl_8053C228; /* 0.0f */
extern const f32 lbl_8053C234; /* 0.5f */
extern const f32 lbl_8053C240; /* 0.2f */

u8 fn_800FD894(UnkStruct_800FD498* self, s32 type, u8* indices, s32 max);
s32 fn_800FDEA0(UnkStruct_800FD498* self, Vec3f pos, Vec3f* velocity, s32* layer, s16* angle, s32 maxTurn, f32 speed);
u32 fn_800FE21C(UnkStruct_800FD498* self, s32 idx);
s32 fn_800FE3EC(UnkStruct_800FD498* self, s32 id, Vec3f pos, s32 type);
u8 fn_801053E8(UnkActor* self, s32 player); /* is the player on it? */
void fn_801D1C18(UnkAnim* anim);
void fn_801F5930(UnkActor* self);
u8 fn_8022D75C(s32 player);
u8 fn_80230188(s32 player);
void fn_80239914(Rect* rect, s32 layer, s32 id);
void fn_8023DF68(s32 player, const Vec3f& offset);
Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);
u8 fn_802D800C(UnkScene* self, s32 bit);
}

static inline u8 isLayerUnk131DF(s32 layer) {
    return fn_802D6A9C()->unk_0x131DF[layer];
}

static inline bool isSwitchOn(s32 bit) {
    return bit > 0 && fn_802D800C(fn_802D6A9C(), bit);
}
static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801056E4(UnkActor* self) {
    fn_801F5930(self);

    s32 currentLayer = self->mLayer;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), currentLayer)) {
        Rect rect(self->mRect);

        rect.move(self->mPos.x, self->mPos.y);
        fn_80239914(&rect, self->mLayer, self->mId);
    }

    s32 switchId = self->mSwitch;
    if (switchId > 0 && fn_802D800C(fn_802D6A9C(), switchId)) {
        self->unk_0x11C = 0;
        return;
    }

    switch (self->mState) {
        case 0:
            if (self->mRailId > 0) {
                fn_800FE3EC(&self->mRail, self->mRailId, self->mPos, self->mLayer);
                if (self->mRailId > 0 && self->mStartIndex > 0 &&
                    self->mStartIndex <= fn_800FD894(&self->mRail, -1, 0, 0)) {
                    self->mRail.setNearest(self->mStartIndex);
                }
                self->mTimer = 0;
                self->mState = 1;
            }
            break;
        case 1:
            if (self->mRailId > 0) {
                Vec3f velocity;
                s32 layer;
                s16 angle;

                velocity.set(lbl_8053C228, lbl_8053C228, lbl_8053C228);
                layer = self->mLayer;
                s32 result = fn_800FDEA0(&self->mRail, self->mPos, &velocity, &layer, &angle, 0x200,
                                         lbl_8053C240 * self->mSpeed + lbl_8053C234);
                self->mVelocity.x = velocity.x;
                self->mVelocity.y = velocity.y;
                self->mVelocity.z = velocity.z;
                self->mPos += self->mVelocity;
                if (result != 0 && fn_800FE21C(&self->mRail, 0xFF)) {
                    self->mTimer = 0;
                    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053C228;
                    self->mState = 2;
                }
            }
            break;
        case 2:
            self->mTimer++;
            if (self->mTimer >= 60) {
                self->mTimer = 0;
                self->mState = 1;
            }
            break;
    }

    for (s32 i = 0; i < 4; i++) {
        if (fn_801053E8(self, i) && !fn_8022D75C(i) && !fn_80230188(i) && !(fn_8023E724(i)->z > lbl_8053C228)) {
            fn_8023DF68(i, self->mPos - self->mPrevPos);
        }
    }
    fn_801D1C18((UnkAnim*)self->mAnim);
}
#pragma cplusplus reset
