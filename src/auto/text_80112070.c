// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3_80112070 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3_80112070;

/* See fn_80111F74 (the destructor) for the resources at the end. */
typedef struct UnkActor_80112070 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_8010E074 */
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ f32 unk_0x274;
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ u8 unk_0x27C[0xC];
    /* 0x288 */ Vec3_80112070 unk_0x288[7];
    /* 0x2DC */ u8 unk_0x2DC[0x18];
    /* 0x2F4 */ u8 unk_0x2F4[0x38]; /* AnimPlayer, constructed by fn_801D267C */
    /* 0x32C */ u8 unk_0x32C[0x38]; /* AnimPlayer, constructed by fn_801D267C */
    /* 0x364 */ void* unk_0x364;
    /* 0x368 */ void* unk_0x368;
    /* 0x36C */ void* unk_0x36C;
    /* 0x370 */ void* unk_0x370[4];
    /* 0x380 */ void* unk_0x380[2];
} UnkActor_80112070;

extern u8 lbl_8049D208[]; /* vtable */
extern const f32 lbl_8053C55C; /* 0.0f */
extern const f32 lbl_8053C598; /* 96.0f */
extern const f32 lbl_8053C5FC; /* 0.37f */

void fn_8003B2CC(void); /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_8010E074(void* self); /* base class constructor */
void* fn_801D267C(void* self);

UnkActor_80112070* fn_80112070(UnkActor_80112070* self) {
    s32 i;

    fn_8010E074(self);
    self->vtable = lbl_8049D208;
    self->unk_0x230 = 0;
    self->unk_0x231 = 0;
    self->unk_0x234 = 4;
    self->unk_0x238 = 1;
    self->unk_0x23C = -1;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = -1;
    self->unk_0x260 = 0;
    self->unk_0x264 = 0;
    self->unk_0x268 = lbl_8053C55C;
    self->unk_0x26C = lbl_8053C55C;
    self->unk_0x270 = lbl_8053C5FC;
    self->unk_0x274 = lbl_8053C598;
    self->unk_0x278 = lbl_8053C55C;
    fn_80066FFC(self->unk_0x288, fn_8003B2CC, NULL, sizeof(Vec3_80112070), 7);
    fn_801D267C(self->unk_0x2F4);
    fn_801D267C(self->unk_0x32C);
    self->unk_0x364 = NULL;
    self->unk_0x368 = NULL;
    self->unk_0x36C = NULL;
    for (i = 0; i < 4; i++) {
        self->unk_0x370[i] = NULL;
        if (i < 2) {
            self->unk_0x380[i] = NULL;
        }
    }
    return self;
}
