// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

#pragma cplusplus on

struct TVec3f {
    TVec3f() {}
    TVec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    TVec3f(const TVec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 z_ = other.z;

        z = z_;
        *(__vec2x32float__*)&x = xy;
    }

    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    f32 x;
    f32 y;
    f32 z;
};

struct Rect {
    Rect(f32 left_, f32 top_, f32 right_, f32 bottom_) {
        left = left_;
        top = top_;
        right = right_;
        bottom = bottom_;
    }
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    void moveX(f32 x) {
        left += x;
        right += x;
    }
    void moveY(f32 y) {
        top += y;
        bottom += y;
    }
    void move(const f32& x, const f32& y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

class UnkActor {
public:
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    s32 getUnk4() const { return unk_0x4; }

    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x70 - 0x18];
    /* 0x070 */ Rect unk_0x70;
    /* 0x080 */ u8 unk_0x80[0x94 - 0x80];
    /* 0x094 */ s16 unk_0x94;
    /* 0x096 */ u8 unk_0x96[0x11C - 0x96];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u32 mState;
    /* 0x234 */ s32 mTimer;
    /* 0x238 */ u8 unk_0x238[0x248 - 0x238];
    /* 0x248 */ s32 mPlayerIndex;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0x26C - 0x260];
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
};

struct UnkStruct_8053AB10_0x24 {
    /* 0x000 */ u8 unk_0x0[0x1D4];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x840 - 0x1DC];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ f32 unk_0x844;
    /* 0x848 */ f32 unk_0x848;
    /* 0x84C */ f32 unk_0x84C;
    /* 0x850 */ f32 unk_0x850;
    /* 0x854 */ f32 unk_0x854;
};

struct UnkStruct_8053AB10_0x30 {
    /* 0x000 */ u8 unk_0x0[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ UnkStruct_8053AB10_0x24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x30 - 0x28];
    /* 0x30 */ UnkStruct_8053AB10_0x30* unk_0x30;
};

extern "C" {
extern f32 lbl_80539D38[]; // __float_nan
extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern s32 lbl_804A3740[7];
extern const f32 lbl_8053E9C0; // 0.0f
extern const f32 lbl_8053E9C4; // 50.0f
extern const f32 lbl_8053E9C8; // 32.0f
extern const f64 lbl_8053E9D0; // 0.5
extern const f64 lbl_8053E9D8; // 3.0
extern const f64 lbl_8053E9E0; // 0.0
extern const f32 lbl_8053E9E8; // 64.0f
extern const f32 lbl_8053E9EC; // 8.0f
extern const f32 lbl_8053E9F0;
extern const f32 lbl_8053E9F4;
extern const f32 lbl_8053E9F8;
extern const f32 lbl_8053E9FC; // -10.0f
extern const f32 lbl_8053EA00;
extern const f32 lbl_8053EA04; // 4.0f
extern const f32 lbl_8053EA08; // -8.0f

s32 fn_80138A30(void* arg0);
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
void fn_801F0D20(UnkActor* self, u32 soundId);
void* fn_801F856C(void);
void fn_801F6884(void* self);
s32 fn_801F68E0(void* self);
u8 fn_8022D534(s32 player);
u8 fn_8022DCD8(s32 player);
s32 fn_8022EA0C(s32 player);
s32 fn_8022FD8C(s32 id);
void fn_8022FE80(s32 player, s32 arg1, s32 arg2, u8 arg3, u8 arg4);
void fn_8022FEB8(Rect* rect, s32 arg1, s32 arg2, u8 arg3, u8 arg4);
u8 fn_802300EC(s32 player);
u8 fn_80230188(s32 player);
void fn_80230C6C(s32 player);
u8 fn_80236B50(s32 player);
s32 fn_8023DE58(s32 player);
TVec3f* fn_8023E724(s32 player);
u8 fn_8023F264(s32 player);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
void fn_802D8050(void* self, s32 arg1, u8 arg2, u8 arg3);
u8 fn_80384C58(s32 player, s32 id);
u8 fn_803865B8(s32 player);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 arg3, TVec3f pos, s32 flags);
}

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
    case 0x7F800000:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
        break;
    case 0:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
        break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

static inline void setSceneFlag(s32 flag, u8 value, u8 arg2) {
    fn_802D8050(fn_802D6A9C(), flag, value, arg2);
}

static inline void setFlag(s32 flag, u8 value) {
    if (flag != 0) {
        setSceneFlag(flag, value, 0xFF);
    }
}

static inline void setCameraTarget(UnkStruct_8053AB10_0x24* camera, f32 x, f32 y) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844 = camera->unk_0x84C = x;
        camera->unk_0x848 = camera->unk_0x850 = y;
        camera->unk_0x854 = 1.0f;
        camera->unk_0x1D4 = -1.0f;
        camera->unk_0x1D8 = -1.0f;
    }
}

static inline void startFade(UnkStruct_8053AB10_0x30* fade) {
    if (fade->unk_0x284 == 0) {
        fade->unk_0x284 = 1;
        fade->unk_0x28C = 0.05f;
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801B3FC4(UnkActor* self) {
    TVec3f pos;
    s32 direction = -1;
    f32 distance = 0.0f;

    switch (self->mState) {
    case 0:
        if (self->unk_0x25C != 0) {
            if (self->unkVirtual_0x34()) {
                if (self->unk_0x254 != 0) {
                    setFlag(self->unk_0x254, 1);
                }
                self->unk_0x94 = 1;
            } else {
                self->unk_0x94 = 0;
                Rect rect(self->unk_0x70);
                rect.move(self->unk_0x26C, self->unk_0x270);
                fn_8022FEB8(&rect, self->unk_0x4, self->unk_0x198, 0, 0);
                self->mPlayerIndex = fn_8022FD8C(self->unk_0x198);
                if (self->mPlayerIndex >= 0 && fn_802300EC(self->mPlayerIndex)) {
                    TVec3f messagePos(self->mPos);
                    messagePos.y -= 50.0f;
                    if (fn_8038AD24(self->mPlayerIndex, lbl_804A3740[self->unk_0x258], self->unk_0x198, self->unk_0x4, messagePos, 0)) {
                        self->mState = 3;
                    }
                }
            }
        }
        break;
    case 1:
        if (self->unk_0x25C != 0) {
            self->unkVirtual_0x30(0xFF, 1);
            self->mState = 10;
        }
        break;
    case 2:
        if (self->unk_0x25C != 0) {
            if (!self->unkVirtual_0x34()) {
                if (self->unk_0x254 != 0) {
                    setFlag(self->unk_0x254, 1);
                }
                self->unk_0x94 = 1;
            } else {
                self->unk_0x94 = 0;
            }
        }
        break;
    case 3:
        fn_8022FE80(self->mPlayerIndex, self->unk_0x4, self->unk_0x198, 1, 0);
        if (fn_803865B8(self->mPlayerIndex) && fn_80384C58(self->mPlayerIndex, self->unk_0x198)) {
            self->mState = 0;
        }
        break;
    case 4:
        if (self->unk_0x25C == 0) {
            break;
        }
        fn_801EEC98(self, self->unk_0x198, 0, &direction, &distance, 0, 0, 0);
        if (self->unk_0x250 == 3) {
            if (direction < 0 || distance > 32.0f) {
                break;
            }
        } else {
            s32 i;
            s32 count = 0;

            for (i = 0; i < 4; i++) {
                if (fn_8023F264(i) && i == fn_8022EA0C(i) && self->getUnk4() == fn_8023DE58(i) && !fn_80230188(i) &&
                    !fn_8022DCD8(i) && !fn_80236B50(i) && !fn_8022D534(i)) {
                    f32 dx = fn_8023E724(i)->x - self->mPos.x;
                    f32 dy = fn_8023E724(i)->y - self->mPos.y;

                    if (sqrtf(dx * dx + dy * dy) < 64.0f) {
                        count++;
                    }
                }
            }
            if (count < fn_80138A30(lbl_8053AAF8) || direction < 0 || distance > 32.0f) {
                break;
            }
        }
        if (self->unk_0x258 == 0) {
            if (self->unk_0x254 != 0) {
                setFlag(self->unk_0x254, 1);
            }
            self->unk_0x11C = 0;
            break;
        }
        self->mState = 5;
    case 5: {
        s32 i;

        if (fn_801F68E0(fn_801F856C()) == 0) {
            break;
        }
        for (i = 0; i < 4; i++) {
            fn_80230C6C(i);
        }
        self->mState = 6;
    }
    case 6: {
        pos.set(self->mPos.x, self->mPos.y, self->mPos.z);
        pos.y -= 8.0f;
        setCameraTarget(lbl_8053AB10->unk_0x24, pos.x, pos.y);
        startFade(lbl_8053AB10->unk_0x30);
        Rect rect(-64.0f, -64.0f, 64.0f, 64.0f);
        rect.move(self->unk_0x26C, self->unk_0x270);
        pos.x = pos.y = pos.z = 0.0f;
        pos.y = -10.0f;
        fn_8022FEB8(&rect, self->unk_0x4, self->unk_0x198, 0, 0);
        self->mPlayerIndex = fn_8022FD8C(self->unk_0x198);
        if (self->mPlayerIndex < 0) {
            self->mPlayerIndex = 0;
        }
        if (fn_8038AD24(self->mPlayerIndex, lbl_804A3740[self->unk_0x258], self->unk_0x198, self->unk_0x4, pos, 0x4102)) {
            self->mState = 7;
        }
        break;
    }
    case 7:
        pos.set(self->mPos.x, self->mPos.y, self->mPos.z);
        pos.y -= 8.0f;
        setCameraTarget(lbl_8053AB10->unk_0x24, pos.x, pos.y);
        startFade(lbl_8053AB10->unk_0x30);
        fn_8022FE80(self->mPlayerIndex, self->unk_0x4, self->unk_0x198, 0, 0);
        if (fn_80388CAC(self->mPlayerIndex, self->unk_0x198)) {
            if (self->unk_0x250 == 3) {
                fn_801F6884(fn_801F856C());
                if (self->unk_0x254 != 0) {
                    setFlag(self->unk_0x254, 1);
                }
                self->unk_0x11C = 0;
            } else {
                self->mTimer = 90;
                self->mState = 8;
            }
        }
        break;
    case 8:
        if (self->mTimer != 0) {
            fn_802D79E8(fn_802D6A9C(), self->unk_0x4, 0, 4.0f, 0.0f);
            fn_801F0D20(self, 0x50);
            if (self->mTimer == 1) {
                self->unkVirtual_0x30(0xFF, 1);
            }
        } else if (self->unkVirtual_0x34()) {
            self->mState = 9;
        }
        break;
    case 9:
        break;
    case 10:
        break;
    }
}
#pragma cplusplus reset
