// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
    }

    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x190];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x8];
    /* 0x23C */ s32 mTimer;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x150];
    /* 0x394 */ s32 mMessage;
    /* 0x398 */ u8 unk_0x398;
} UnkActor;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern const s32 lbl_80474F30[4];
extern const s32 lbl_80474F40[3]; /* message ids */
extern const f32 lbl_80542DC4; /* 0.0f */
extern const f32 lbl_80542DE8; /* 2232.0f */
extern const f32 lbl_80542DEC;
extern const f32 lbl_80542DF0;
extern const f32 lbl_80542E04; /* 0.5f */

extern "C" {
f32 fn_80047090(const Vec3f* vec); /* PSVECMag */
void fn_8022CA6C(s32 player, s32 arg1, u8 arg2);
s32 fn_8022CAF8(s32 player);
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_802300EC(s32 player);
u8 fn_8023077C(void);
void fn_80230C6C(s32 player);
u8 fn_802341D0(s32 player);
void fn_8023DFF4(s32 player, const Vec3f* velocity);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023E854(s32 player);
u8 fn_8023ED8C(s32 player);
void fn_803703C8(UnkActor* self);
void fn_803721F4(UnkActor* self);
u8 fn_8038BD08(s32 player, s32 message, s32 layer, Vec3f pos, s32 arg4);
}

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f result(a);

    result -= b;
    return result;
}

/* Walks the first player to the middle of the scene while any player is active. */
static inline void movePlayer(void) {
    for (s32 i = 0; i < 4; i++) {
        if (fn_8023E854(i)) {
            Vec3f delta(Vec3f(lbl_80542DE8, lbl_80542DEC, lbl_80542DC4) - *fn_8023E724(0));

            if (fn_80047090(&delta) > lbl_80542DF0) {
                fn_8023DFF4(0, &delta);
            }
            return;
        }
    }
    if (fn_8022CAF8(0) == 4) {
        fn_8022CA6C(0, 5, 0);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80370764(UnkActor* self) {
    fn_803703C8(self);

    for (s32 i = 0; i < 4; i++) {
        if (fn_8023ED8C(i)) {
            fn_80230C6C(i);
        }
    }

    movePlayer();

    self->mTimer++;
    fn_803721F4(self);

    Vec3f pos(Vec3f(lbl_80542DE8, lbl_80542DEC, lbl_80542DC4) - *fn_8023E724(0));
    if (fn_80047090(&pos) > lbl_80542DF0) {
        fn_8023DFF4(0, &pos);
    }

    if (!fn_802341D0(0)) {
        self->unk_0x240 = 2;
        return;
    }

    if (self->unk_0x398 && self->unk_0x240 == 0 && lbl_80474F30[self->mMessage] == fn_8022CAF8(0) && fn_802300EC(0)) {
        s32 message;

        pos.set(getFbWidth(lbl_8053A980) / 2.0f, getEfbHeight(lbl_8053A980) / 2.0f, lbl_80542DC4);
        fn_8022FE80(0, self->mLayer, self->mId, 1, 0);
        if (self->mMessage < 3) {
            message = lbl_80474F40[self->mMessage];
            self->mMessage++;
        } else if (self->mTimer < 360) {
            self->mMessage = 4;
            message = 0x509;
        } else {
            self->mMessage = 5;
            message = 0x50A;
        }
        if (fn_8038BD08(0, message, self->mLayer, pos, 0x22)) {
            fn_8023077C();
            self->unk_0x230 = 8;
        }
    }
}
#pragma cplusplus reset
