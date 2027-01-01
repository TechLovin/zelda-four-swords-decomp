// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 mParams; /* four scene flags, 5 bits each from bit 7 */
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mFrame;
    /* 0x238 */ s32 mTimer;
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24; /* camera */
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_801F0D20(UnkActor* self, u32 soundId);
void fn_801F3668(UnkActor* self);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_80230534(s32 index);
u8 fn_8023077C(void);
void fn_80230FD0(s32 index, s32 arg1);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_802D6A9C(void);
u8 fn_802D7F40(void* self, s32 flag);
void fn_802D7F84(void* self, s32 flag, u8 set);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline Vec3f* Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
    return dst;
}

static inline void startAnimation(UnkActor* self) {
    self->mState = 2;
    self->mFrame = 0;
    self->mTimer = 30;
}

void fn_802F4B50(UnkActor* self) {
    u32 params = self->mParams;
    s32 doneFlag = (params >> 7) & 0x1F;

    switch (self->mState) {
        case 0: {
            s32 flag0 = (params >> 22) & 0x1F;
            s32 flag1 = (params >> 17) & 0x1F;
            s32 flag2 = (params >> 12) & 0x1F;

            if (fn_802D7F40(fn_802D6A9C(), flag0) && fn_802D7F40(fn_802D6A9C(), flag1) &&
                fn_802D7F40(fn_802D6A9C(), flag2)) {
                if (!fn_802D7F40(fn_802D6A9C(), doneFlag)) {
                    if (fn_8023077C()) {
                        startAnimation(self);
                    } else {
                        self->mState = 1;
                    }
                } else {
                    fn_801F3668(self);
                }
            }
            break;
        }
        case 1:
            if (fn_8023077C()) {
                startAnimation(self);
            }
            break;
        case 2: {
            s32 i;

            for (i = 0; i < 4; i++) {
                Vec3f pos;

                Vec3f_copy(&pos, fn_8023E724(i));
                fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
            }
            self->mTimer--;
            if (self->mTimer == 0) {
                s32 j;

                self->mFrame++;
                for (j = 0; j < 4; j++) {
                    Vec3f pos;

                    Vec3f_copy(&pos, fn_8023E724(j));
                    fn_80230498(j, &pos, self->mFrame + 0xDB, 0xFF, -0x80, -0x80, 1);
                    if (self->mFrame == 1) {
                        fn_80230FD0(j, 0x10001);
                    }
                }
                self->mTimer = 2;
                if (self->mFrame == 13) {
                    self->mState = 3;
                    self->mTimer = 10;
                }
            }
            break;
        }
        case 3: {
            s32 i;

            for (i = 0; i < 4; i++) {
                Vec3f pos;

                Vec3f_copy(&pos, fn_8023E724(i));
                fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
            }
            if (self->mTimer == 0) {
                if (fn_80230534(0)) {
                    fn_802D7F84(fn_802D6A9C(), doneFlag, 1);
                    fn_801F0D20(self, 3);
                    fn_801F3668(self);
                }
            } else {
                self->mTimer--;
            }
            break;
        }
    }
}
