// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Box2f {
    void set(f32 x0, f32 y0, f32 x1, f32 y1) {
        minX = x0;
        minY = y0;
        maxX = x1;
        maxY = y1;
    }

    void copy(const Box2f& other) {
        minX = other.minX;
        minY = other.minY;
        maxX = other.maxX;
        maxY = other.maxY;
    }

    void move(f32 x, f32 y) {
        minX += x;
        minY += y;
        maxX += x;
        maxY += y;
    }

    bool isInside(f32 x, f32 y) const { return x >= minX && y >= minY && x < maxX && y < maxY; }

    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
}; // size 0x10

struct JPABaseEmitter {
    void setGlobalTranslation(f32 x, f32 y, f32 z) {
        mGlobalTranslation[0] = x;
        mGlobalTranslation[1] = y;
        mGlobalTranslation[2] = z;
    }

    void setGlobalTranslation(const Vec3f& pos) {
        f32 x = pos.x;
        f32 y = pos.y;
        f32 z = pos.z;

        mGlobalTranslation[0] = x;
        mGlobalTranslation[1] = y;
        mGlobalTranslation[2] = z;
    }

    void becomeInvalid() {
        mFlags |= 1;
        mMaxFrame = 1;
    }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xA4 - 0x28];
    /* 0xA4 */ f32 mGlobalTranslation[3];
    /* 0xB0 */ u8 unk_0xB0[0xF4 - 0xB0];
    /* 0xF4 */ u32 mFlags;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
};

// Same actor as in text_802B7568.c (init) and text_802B6DAC.c (draw)
struct UnkActor {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();

    char getType() const { return unk_0x248[0]; }

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Box2f mBox; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0xC4 - 0x70];
    /* 0x0C4 */ u8 unk_0x0C4; // held by mPlayer
    /* 0x0C8 */ s32 mPlayer;
    /* 0x0CC */ u8 unk_0x0CC[0x16C - 0xCC];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x198 - 0x170];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ JPABaseEmitter* mEmitter;
    /* 0x234 */ s32 mState; // 0: waiting, 1: reset, 2: being lifted, 3: held or thrown
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 mTimer;
    /* 0x240 */ s32 mEmitterTimer;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ const char* unk_0x248; // the first letter is the type
};

extern "C" {
extern const Vec2f lbl_8046CAD0[4]; // a step in each direction
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AC98;
extern const f32 lbl_80540A78; // 1.0f
extern const f32 lbl_80540A88; // 0.0f
extern const f32 lbl_80540A90; // -30.0f
extern const f32 lbl_80540A94;
extern const f32 lbl_80540A98;
extern const f32 lbl_80540A9C;
extern const f32 lbl_80540AA0;
extern const f32 lbl_80540AA4; // -0.15f

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801F2B20(UnkActor* self, s32 arg1);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
s32 fn_8022CAF8(s32 player);
u8 fn_8022F478(s32 player);
u8 fn_8022F9E4(s32 player, s32 arg1, u8 arg2, u8 arg3);
void fn_80230C6C(s32 player);
s32 fn_80230CFC(s32 player); // the player's direction
u8 fn_80236E3C(s32 player);
u8 fn_80239C00(s32 player, const Box2f* box, s32 layer);
s32 fn_8023DE58(s32 player);    // the player's layer
Vec3f* fn_8023E724(s32 player); // the player's position
Vec3f* fn_8023E7B0(s32 player);
u8 fn_8023F264(s32 player);
void fn_8029D8F0(void* self, const Vec3f* pos, s32 layer, s32 arg3, s32 arg4);
void* fn_802D6A9C(void);
void fn_802D7584(void* self, s32 index, u8 value);
u8 fn_8030C210(void* self, const Vec3f* pos);
void fn_802B7044(UnkActor* self);
}

static inline void callFn_8029D8F0(const Vec3f& pos, s32 layer, s32 arg3, s32 arg4) {
    fn_8029D8F0(lbl_8053AC98, &pos, layer, arg3, arg4);
}

static inline JPABaseEmitter* createEffect(s32 layer, const Vec3f& pos, u16 id) {
    return fn_8013CC50(layer, &pos, id, 0, 0, 0, 0, 1, lbl_80540A78);
}

// Is the spot in front of the player in the box?
static inline bool isPlayerFacing(const Box2f& box, s32 player) {
    const Vec3f* playerPos = fn_8023E724(player);
    Vec2f pos;

    pos.x = playerPos->x;
    pos.y = playerPos->y;

    const Vec2f& offset = lbl_8046CAD0[fn_80230CFC(player)];

    pos.x += offset.x;
    pos.y += offset.y;
    return box.isInside(pos.x, pos.y);
}

void fn_802B7044(UnkActor* self) {
    switch (self->mState) {
        case 0: {
            self->mBox.set(lbl_80540A90, lbl_80540A94, lbl_80540A98, lbl_80540A9C);

            Box2f box;
            box.copy(self->mBox);
            box.move(self->mPos.x, self->mPos.y);

            for (int i = 0; i < 4; i++) {
                if (fn_8023F264(i) && fn_80236E3C(i) && fn_80239C00(i, &box, self->mLayer) &&
                    isPlayerFacing(box, i) == true && fn_8022F9E4(i, self->unk_0x198, 1, 0)) {
                    fn_802D7584(fn_802D6A9C(), self->unk_0x16C, 1);
                    self->mTimer = 50;
                    self->mState = 2;
                    break;
                }
            }
            if (self->mState == 0 && self->mTimer != 0) {
                self->mTimer--;
            }
            break;
        }
        case 1:
            self->mState = 0;
            self->mTimer = 20;
            break;
        case 2:
            self->mTimer--;
            if (self->mTimer == 0) {
                callFn_8029D8F0(Vec3f(self->mPos.x - lbl_80540AA0, self->mPos.y, self->mPos.z), self->mLayer, self->unk_0x244, 0);
                self->mState = 3;
                if (self->getType() == 'u') {
                    self->mEmitter = createEffect(self->mLayer, Vec3f(self->mPos.x, self->mPos.y, self->mPos.z), 0x280);
                } else {
                    self->mEmitter = createEffect(self->mLayer, Vec3f(self->mPos.x, self->mPos.y, self->mPos.z), 0x27F);
                }
                self->mEmitterTimer = 50;
            }
            break;
        case 3:
            if (self->unk_0x0C4) {
                if ((fn_8022CAF8(self->mPlayer) == 4 || fn_8022CAF8(self->mPlayer) == 5) && fn_8022F478(self->mPlayer)) {
                    fn_80230C6C(self->mPlayer);
                } else if (fn_8023DE58(self->mPlayer) < 8) {
                    const Vec3f* heldPos = fn_8023E7B0(self->mPlayer);

                    self->mPos.x = heldPos->x;
                    self->mPos.y = heldPos->y;
                    self->mPos.z = heldPos->z;
                    if (self->mEmitter != 0) {
                        if (self->mEmitterTimer == 0) {
                            self->mEmitter->becomeInvalid();
                            self->mEmitter = 0;
                        } else {
                            self->mEmitter->setGlobalTranslation(self->mPos.x, self->mPos.y, self->mPos.z);
                            self->mEmitterTimer--;
                        }
                    }
                } else {
                    fn_80230C6C(self->mPlayer);
                }
            } else {
                self->mVelocity.z += lbl_80540AA4;
                self->mPos.add(self->mVelocity);
                if (self->mPos.z < lbl_80540A88) {
                    self->unkVirtual_0x24();
                } else if (fn_801F2B7C(self, 0, self->mPlayer, 6) || fn_801F2B20(self, 0)) {
                    self->unkVirtual_0x24();
                }
            }
            fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
            break;
    }
}
