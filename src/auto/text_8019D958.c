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
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230; // step of the sequence
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C; // frames since step 2 started
} UnkActor;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ u8 unk_0x14[0x20 - 0x14];
    /* 0x20 */ f32 unk_0x20;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern u8 lbl_8053ABB0;
extern void* lbl_8053AD70;
extern const f32 lbl_8053E440; /* 0.0f */
extern const f32 lbl_8053E444;
extern const f32 lbl_8053E448;

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_80134FC4(void* self, u8 arg1);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8019DC5C(UnkActor* self);
void fn_801F0D20(UnkActor* self, u32 soundId);
void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
void fn_8022ADCC(void);
void fn_8022ADE4(void);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
void fn_8037AE30(void* self);

static inline s32 UnkActor_getLayer(const UnkActor* self) {
    return self->mLayer;
}

void fn_8019D958(UnkActor* self) {
    UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;
    Vec3f pos;
    s32 i;

    pos.x = -camera->unk_0x10;
    pos.y = -camera->unk_0x20;
    pos.z = lbl_8053E440;

    switch (self->unk_0x230) {
        case 1:
            fn_80134FC4(lbl_8053AAF8, 1);
            fn_8022ADE4();
            fn_8013CC50(self->mLayer, &self->mPos, 0x8E, 1, 7, NULL, NULL, 1, lbl_8053E444);
            fn_8013CC50(self->mLayer, &self->mPos, 0x8F, 1, 7, NULL, NULL, 1, lbl_8053E444);
            fn_8013CC50(self->mLayer, &self->mPos, 0x90, 1, 7, NULL, NULL, 1, lbl_8053E444);
            fn_8013CC50(self->mLayer, &self->mPos, 0x421, 1, 7, NULL, NULL, 1, lbl_8053E444);
            fn_8013CC50(self->mLayer, &self->mPos, 0x422, 1, 7, NULL, NULL, 1, lbl_8053E444);
            fn_8013CC50(self->mLayer, &self->mPos, 0x423, 1, 7, NULL, NULL, 1, lbl_8053E444);
            fn_8013CC50(self->mLayer, &pos, 0x425, 1, 7, NULL, NULL, 1, lbl_8053E444);
            fn_801F0E34(self, 0x30001, 0);
            fn_80134DE4(lbl_8053AAF8, 3, 0);
            for (i = 0; i < 4; i++) {
                if (fn_8023F264(i) && UnkActor_getLayer(self) == fn_8023DE58(i)) {
                    fn_8013CC50(self->mLayer, fn_8023E724(i), 0x424, 1, 4, NULL, NULL, 1, lbl_8053E444);
                }
            }
            fn_8013CC50(self->mLayer, &pos, 0x550, 1, 7, NULL, NULL, 1, lbl_8053E444);
            self->unk_0x230 = 2;
            break;
        case 2:
            fn_801F0E34(self, 0x3005B, 0);
            self->unk_0x24C++;
            if (self->unk_0x24C == 190) {
                fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_8053E448, lbl_8053E440);
                fn_801F0E34(self, 0x3005C, 0);
                fn_8019DC5C(self);
            } else {
                fn_801F0D20(self, 0x4F);
                if (self->unk_0x24C >= 260) {
                    self->unk_0x11C = 0;
                    fn_80134FC4(lbl_8053AAF8, 0);
                    fn_8022ADCC();
                    fn_8037AE30(lbl_8053AD70);
                    self->unk_0x248 = 0;
                    lbl_8053ABB0 = 0;
                }
            }
            break;
    }
}
