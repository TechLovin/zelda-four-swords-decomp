// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect {
    u8 unk_0x00[0x24];
    s32 unk_0x24;
    u8 unk_0x28[0xF4 - 0x28];
    u32 unk_0xF4;
} UnkEffect;

typedef struct UnkStruct_80196CF4 {
    u8 unk_0x00[0x98];
    Vec3f unk_0x98;
    u8 unk_0xA4[0xB0 - 0xA4];
    Vec2f unk_0xB0;
} UnkStruct_80196CF4;

typedef struct UnkActor {
    void* vtable;
    void* unk_0x004;
    u8 unk_0x008[0x98 - 0x8];
    Vec3f unk_0x098;
    u8 unk_0x0A4[0xB0 - 0xA4];
    Vec2f unk_0x0B0;
    u8 unk_0x0B8[0x230 - 0xB8];
    s32 unk_0x230;
    s32 unk_0x234;
    u8 unk_0x238[0x268 - 0x238];
    s32 unk_0x268;
    u8 unk_0x26C[0x2A8 - 0x26C];
    f32 unk_0x2A8;
    u8 unk_0x2AC[0x328 - 0x2AC];
    UnkEffect* unk_0x328[5];
} UnkActor;

extern void* lbl_8053AAF8;
extern u8 lbl_804A25F0[];
extern s32 lbl_804C1BC0[4];
extern Vec3f lbl_804C1BD0[4];
extern const f32 lbl_8053E298;

void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* ptr); /* operator delete */
void fn_801EE434(void* arg0);
void fn_80134DE4(void* arg0, void* arg1, void* arg2);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
UnkEffect* fn_8013CC50(void* self, Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
Vec3f* fn_8023E724(s32 player); /* the player's position */
s32 fn_8022F3DC(s32 player);    /* leader of a player, -1 if none */
void fn_8022CA6C(s32 player, s32 arg1, s32 arg2);
u8 fn_802317F0(s32 player, s32 arg1, Vec3f* pos, Vec3f* arg3, s32 arg4);

void fn_80196020(UnkActor* self, s32 player) {
    s32 i;

    if (player >= 0) {
        if (self->unk_0x268 < 0) {
            for (i = 0; i < 5; i++) {
                UnkEffect* effect = self->unk_0x328[i];
                if (effect != NULL) {
                    effect->unk_0xF4 |= 1;
                    effect->unk_0x24 = 1;
                    self->unk_0x328[i] = NULL;
                }
            }
            self->unk_0x328[0] = fn_8013CC50(self->unk_0x004, fn_8023E724(player), 0x2A6, 0, 0, 0, 0, 1, lbl_8053E298);
            self->unk_0x328[1] = fn_8013CC50(self->unk_0x004, fn_8023E724(player), 0x2A7, 0, 0, 0, 0, 1, lbl_8053E298);
        }
        if (fn_8022F3DC(player) >= 0) {
            player = fn_8022F3DC(player);
        }
        fn_8022CA6C(player, 5, 0);
        if (fn_802317F0(player, lbl_804C1BC0[player], fn_8023E724(player), &lbl_804C1BD0[player], 6)) {
            self->unk_0x2A8 = lbl_8053E298;
            self->unk_0x234 = 100;
            self->unk_0x230 = 0x22;
        } else {
            self->unk_0x230 = 0x21;
        }
    }
}

UnkActor* fn_80196834(UnkActor* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A25F0;
        for (i = 0; i < 5; i++) {
            fn_801EE434(self->unk_0x328[i]);
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80196CF4(UnkStruct_80196CF4* __restrict self, const Vec3f* __restrict pos) {
    self->unk_0x98.x = pos->x;
    self->unk_0x98.y = pos->y;
    self->unk_0x98.z = pos->z;
    self->unk_0xB0.x = pos->x;
    self->unk_0xB0.y = pos->y;
}

void fn_80196D18(UnkStruct_80196CF4* self, f32 x, f32 y) {
    self->unk_0xB0.x = x;
    self->unk_0xB0.y = y;
}

void fn_80196D24(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

void fn_80196D30(void* arg0, void* arg1) {
    fn_80134DE4(lbl_8053AAF8, arg0, arg1);
}

void fn_80196D60(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80196D70(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_80196D8C(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    fn_802D79E8(fn_802D6A9C(), arg0, arg1, arg2, arg3);
}

