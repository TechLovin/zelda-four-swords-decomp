// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x268 - 0x11D];
    /* 0x268 */ s32 mState;
    /* 0x26C */ s32 unk_0x26C; // player index
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ u8 unk_0x280[0x290 - 0x280];
    /* 0x290 */ Vec3f unk_0x290; // position of player 0 when state 3 starts
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AD70;
extern const f32 lbl_8053CCA0; /* 0.0f */
extern const f32 lbl_8053CCA8;
extern const f32 lbl_8053CCB4;
extern const f32 lbl_8053CCCC;
extern const f32 lbl_8053CCDC;
extern const f32 lbl_8053CCE0;

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_80136798(void* self, s32 arg1, s32 arg2);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_80230360(s32 index);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_80230534(u8 arg0);
u8 fn_8023077C(void);
void fn_80230FD0(s32 index, s32 arg1);
u16 fn_8023CBC0(s32 player);
Vec3f* fn_8023E32C(s32 index);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_802D6A9C(void);
void fn_802D9FF4(void* self, s32 arg1, s32 arg2);
void fn_802F601C(void* self, Vec3f* pos, s32 type, Vec3f* direction, f32 arg4, f32 arg5);
void fn_8037AE00(void* self);
void fn_8037AE30(void* self);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

/* clears unk_0x278 once fn_80230360 holds for every player */
static inline void clear278IfAllReady(UnkActor* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!fn_80230360(i)) {
            return;
        }
    }
    self->unk_0x278 = 0;
}

/* redraws every player at its own position, at a fixed height */
static inline void setPlayersAtFixedHeight(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Vec3f pos;

        Vec3f_copy(&pos, fn_8023E724(i));
        pos.z = lbl_8053CCCC;
        fn_80230498(i, &pos, 0xB0, 0xFF, -0x80, -0x80, 1);
    }
}

static inline BOOL areAllPlayersReady(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!fn_80230360(i)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma cplusplus on
extern "C" void fn_80130FAC(UnkActor* self, s32 state) {
    self->mState = state;
    switch (self->mState) {
        case 0:
            break;
        case 1:
            fn_80230FD0(self->unk_0x26C, 0x20035);
            break;
        case 2:
            self->unk_0x27C = lbl_8053CCDC;
            fn_80230FD0(0, 0x20036);
            fn_80134DE4(lbl_8053AAF8, 1, 0);
            fn_8037AE00(lbl_8053AD70);
            break;
        case 3:
            Vec3f_copy(&self->unk_0x290, fn_8023E32C(0));
            clear278IfAllReady(self);
            for (s32 i = 0; i < 4; i++) {
                fn_80230498(i, &self->unk_0x290, 0xB0, 0, -0x80, -0x80, 1);
            }
            break;
        case 4:
            for (s32 i = 0; i < 4; i++) {
                fn_80230498(i, fn_8023E724(i), fn_8023CBC0(i), 0xFF, -0x80, -0x80, 1);
            }
            for (s32 i = 0; i < 4; i++) {
                fn_80230FD0(i, 0x10003);
            }
            self->unk_0x27C = lbl_8053CCB4;
            fn_802F601C(lbl_8053AB10->unk_0x20, &self->unk_0x290, 1, 0, lbl_8053CCA8, lbl_8053CCE0);
            fn_8013CC50(0, &self->unk_0x290, 0x17D, 1, 0, 0, 0, 1, lbl_8053CCA8);
            break;
        case 5:
            break;
        case 6:
            fn_80230534(0);
            fn_802D9FF4(fn_802D6A9C(), self->unk_0x270, self->unk_0x274);
            fn_80136798(lbl_8053AAF8, 0xD, 0);
            fn_8037AE30(lbl_8053AD70);
            break;
        case 7:
            fn_8023077C();
            self->unk_0x278 = 0;
            for (s32 i = 0; i < 4; i++) {
                Vec3f pos;

                Vec3f_copy(&pos, fn_8023E724(i));
                pos.z = lbl_8053CCCC;
                fn_80230498(i, &pos, 0xB0, 0xFF, -0x80, -0x80, 1);
            }
            self->unk_0x27C = lbl_8053CCA0;
            break;
        case 8:
            fn_80230534(0);
            break;
    }
    self->unk_0x11C = 0;
}
#pragma cplusplus reset
