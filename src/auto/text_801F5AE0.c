// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* same struct as in text_801EAB0C.c */
typedef struct UnkStruct_801EAB0C {
    /* 0x00 */ u8 unk_0x00[4];
    /* 0x04 */ u8 unk_0x04[16];
    /* 0x14 */ s32 unk_0x14[16];
} UnkStruct_801EAB0C; // size 0x54

typedef struct Box2f {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Box2f;

/* base class of the actors */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ s32 unk_0x8;
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f unk_0x18;
    /* 0x024 */ Vec3f unk_0x24;
    /* 0x030 */ Vec3f unk_0x30;
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ Vec3f unk_0x48;
    /* 0x054 */ Vec3f unk_0x54;
    /* 0x060 */ Box2f unk_0x60;
    /* 0x070 */ Box2f unk_0x70;
    /* 0x080 */ Box2f unk_0x80;
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ s16 unk_0x94;
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ s32 unk_0x9C;
    /* 0x0A0 */ s32 unk_0xA0;
    /* 0x0A4 */ s32 unk_0xA4;
    /* 0x0A8 */ s32 unk_0xA8;
    /* 0x0AC */ s32 unk_0xAC;
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ s32 unk_0xB4;
    /* 0x0B8 */ s32 unk_0xB8;
    /* 0x0BC */ s32 unk_0xBC;
    /* 0x0C0 */ s32 unk_0xC0;
    /* 0x0C4 */ u8 unk_0xC4;
    /* 0x0C8 */ s32 unk_0xC8;
    /* 0x0CC */ u8 unk_0xCC;
    /* 0x0D0 */ s32 unk_0xD0;
    /* 0x0D4 */ u8 unk_0xD4;
    /* 0x0D5 */ u8 unk_0xD5;
    /* 0x0D8 */ s32 unk_0xD8;
    /* 0x0DC */ s32 unk_0xDC;
    /* 0x0E0 */ s32 unk_0xE0;
    /* 0x0E4 */ s32 unk_0xE4;
    /* 0x0E8 */ s32 unk_0xE8;
    /* 0x0EC */ Vec3f unk_0xEC;
    /* 0x0F8 */ s32 unk_0xF8;
    /* 0x0FC */ s32 unk_0xFC;
    /* 0x100 */ s32 unk_0x100;
    /* 0x104 */ s32 unk_0x104;
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ s32 unk_0x10C;
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[16];
    /* 0x130 */ s32 unk_0x130;
    /* 0x134 */ s32 unk_0x134;
    /* 0x138 */ s32 unk_0x138;
    /* 0x13C */ u8 unk_0x13C;
    /* 0x13D */ u8 unk_0x13D;
    /* 0x13E */ u8 unk_0x13E;
    /* 0x13F */ u8 unk_0x13F;
    /* 0x140 */ u8 unk_0x140;
    /* 0x141 */ u8 unk_0x141;
    /* 0x142 */ u8 unk_0x142;
    /* 0x143 */ u8 unk_0x143;
    /* 0x144 */ u8 unk_0x144;
    /* 0x145 */ u8 unk_0x145;
    /* 0x146 */ u8 unk_0x146;
    /* 0x148 */ s32 unk_0x148;
    /* 0x14C */ u8 unk_0x14C;
    /* 0x14D */ u8 unk_0x14D;
    /* 0x14E */ u8 unk_0x14E;
    /* 0x150 */ s32 unk_0x150;
    /* 0x154 */ s32 unk_0x154;
    /* 0x158 */ s32 unk_0x158;
    /* 0x15C */ s32 unk_0x15C;
    /* 0x160 */ s32 unk_0x160;
    /* 0x164 */ u8 unk_0x164;
    /* 0x165 */ u8 unk_0x165;
    /* 0x168 */ s32 unk_0x168;
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ s32 unk_0x170; /* not set here */
    /* 0x174 */ s32 unk_0x174;
    /* 0x178 */ s32 unk_0x178;
    /* 0x17C */ u8 unk_0x17C;
    /* 0x17D */ u8 unk_0x17D;
    /* 0x180 */ s32 unk_0x180;
    /* 0x184 */ f32 unk_0x184;
    /* 0x188 */ s32 unk_0x188;
    /* 0x18C */ s32 unk_0x18C;
    /* 0x190 */ s32 unk_0x190;
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195;
    /* 0x196 */ u8 unk_0x196;
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ s32 unk_0x19C;
    /* 0x1A0 */ u32 mType; /* four characters */
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1AC */ Vec3f mPlayerPos[4];
    /* 0x1DC */ UnkStruct_801EAB0C unk_0x1DC;
} UnkActor; // size 0x230

extern void* lbl_804A5770[];   /* vtable */
extern const f32 lbl_8053F740; /* 0.0f */
extern const f32 lbl_8053F774; /* 1.0f */
extern const f32 lbl_8053F7A4; /* 8.0f */
extern const f32 lbl_8053F7F4; /* -8.0f */
extern const f32 lbl_8053F7F8; /* 40.0f */

void fn_8003B2CC(void);                                                    /* Vec3f constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void fn_801EAD68(UnkStruct_801EAB0C* self);                                /* constructor */

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Box2f_set(Box2f* box, f32 left, f32 top, f32 right, f32 bottom) {
    box->left = left;
    box->top = top;
    box->right = right;
    box->bottom = bottom;
}

static inline void UnkActor_reset(UnkActor* self) {
    u8 i;

    for (i = 0; i < 16; i++) {
        self->unk_0x120[i] = i;
    }
    self->unk_0x130 = -1;
    self->unk_0x134 = 0;
    self->unk_0x138 = 0;
    self->unk_0x13C = 0;
    self->unk_0x13D = 0;
    self->unk_0x13E = 0;
    self->unk_0x13F = 1;
    self->unk_0x140 = 1;
    self->unk_0x141 = 0;
    self->unk_0x142 = 0;
    self->unk_0x143 = 0;
    self->unk_0x144 = 0;
    self->unk_0x145 = 0;
    self->unk_0x146 = 1;
    self->unk_0x148 = 3;
    self->unk_0x14C = 1;
    self->unk_0x14D = 0;
    self->unk_0x14E = 0;
    self->unk_0x150 = -1;
    self->unk_0x154 = 0;
    self->unk_0x158 = 2;
}

UnkActor* fn_801F5AE0(UnkActor* self) {
    self->vtable = lbl_804A5770;
    self->mLayer = 0;
    self->unk_0x8 = 0;
    Vec3f_set(&self->mPos, lbl_8053F740, lbl_8053F740, lbl_8053F740);
    Vec3f_set(&self->unk_0x18, lbl_8053F740, lbl_8053F740, lbl_8053F740);
    Vec3f_set(&self->unk_0x24, lbl_8053F740, lbl_8053F740, lbl_8053F740);
    Vec3f_set(&self->unk_0x30, lbl_8053F740, lbl_8053F740, lbl_8053F740);
    Vec3f_set(&self->mVelocity, lbl_8053F740, lbl_8053F740, lbl_8053F740);
    Vec3f_set(&self->unk_0x48, lbl_8053F774, lbl_8053F774, lbl_8053F774);
    Vec3f_set(&self->unk_0x54, lbl_8053F774, lbl_8053F774, lbl_8053F774);
    Box2f_set(&self->unk_0x60, lbl_8053F7F4, lbl_8053F7F4, lbl_8053F7A4, lbl_8053F7A4);
    Box2f_set(&self->unk_0x70, lbl_8053F740, lbl_8053F740, lbl_8053F740, lbl_8053F740);
    Box2f_set(&self->unk_0x80, lbl_8053F740, lbl_8053F740, lbl_8053F740, lbl_8053F740);
    self->unk_0x90 = 0;
    self->unk_0x94 = 0;
    self->unk_0x98 = 0;
    self->unk_0x9C = -1;
    self->unk_0xA0 = -1;
    self->unk_0xA4 = 0;
    self->unk_0xA8 = 0;
    self->unk_0xAC = 0;
    self->unk_0xB0 = 0;
    self->unk_0xB4 = 0;
    self->unk_0xB8 = 0;
    self->unk_0xBC = 1;
    self->unk_0xC0 = 1;
    self->unk_0xC4 = 0;
    self->unk_0xC8 = -1;
    self->unk_0xCC = 0;
    self->unk_0xD0 = -1;
    self->unk_0xD4 = 0;
    self->unk_0xD5 = 0;
    self->unk_0xD8 = 0;
    self->unk_0xDC = 24;
    self->unk_0xE0 = 0;
    self->unk_0xE4 = 0;
    self->unk_0xE8 = 0;
    Vec3f_set(&self->unk_0xEC, lbl_8053F740, lbl_8053F740, lbl_8053F740);
    self->unk_0xF8 = 0;
    self->unk_0xFC = 0;
    self->unk_0x100 = 0;
    self->unk_0x104 = 0;
    self->unk_0x108 = 4;
    self->unk_0x10C = -1;
    self->unk_0x110 = -1;
    self->unk_0x114 = 0;
    self->unk_0x118 = 0;
    self->unk_0x11C = 1;
    self->unk_0x11D = 1;
    self->unk_0x11E = 0;
    self->unk_0x11F = 0;
    self->unk_0x130 = -1;
    self->unk_0x134 = -1;
    UnkActor_reset(self);
    self->unk_0x15C = 0;
    self->unk_0x160 = 0;
    self->unk_0x164 = 0;
    self->unk_0x165 = 0;
    self->unk_0x168 = 0;
    self->unk_0x16C = -1;
    self->unk_0x174 = 0;
    self->unk_0x178 = 0;
    self->unk_0x17C = 0;
    self->unk_0x17D = 0;
    self->unk_0x180 = 20;
    self->unk_0x184 = lbl_8053F7F8;
    self->unk_0x188 = -1;
    self->unk_0x18C = 0;
    self->unk_0x190 = 0;
    self->unk_0x194 = 0;
    self->unk_0x195 = 0;
    self->unk_0x196 = 0;
    self->unk_0x198 = -1;
    self->unk_0x19C = 0;
    self->mType = 'NULL';
    self->unk_0x1A4 = 0;
    self->unk_0x1A8 = 0;
    fn_80066FFC(self->mPlayerPos, fn_8003B2CC, NULL, sizeof(Vec3f), 4);
    fn_801EAD68(&self->unk_0x1DC);
    Vec3f_set(&self->mPlayerPos[0], lbl_8053F740, lbl_8053F740, lbl_8053F740);
    Vec3f_set(&self->mPlayerPos[1], lbl_8053F740, lbl_8053F740, lbl_8053F740);
    Vec3f_set(&self->mPlayerPos[2], lbl_8053F740, lbl_8053F740, lbl_8053F740);
    Vec3f_set(&self->mPlayerPos[3], lbl_8053F740, lbl_8053F740, lbl_8053F740);
    return self;
}
