// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; // size 0x38

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

typedef struct UnkActor_80206538 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060;
    /* 0x070 */ Rect unk_0x070;
    /* 0x080 */ Rect unk_0x080;
    /* 0x090 */ u32 unk_0x090; // spawn parameters
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x11C - 0x10C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; // countdown
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x32C - 0x2A8];
    /* 0x32C */ Vec3f unk_0x32C; // spawn position
    /* 0x338 */ u8 unk_0x338[0x33C - 0x338];
    /* 0x33C */ u16 mAngle;
    /* 0x33E */ u8 unk_0x33E[0x34A - 0x33E];
    /* 0x34A */ u8 unk_0x34A; // pair index in the fn_80204638 table, 0-9
    /* 0x34B */ u8 unk_0x34B; // at least 3
    /* 0x34C */ u8 unk_0x34C; // greater than unk_0x34B
    /* 0x350 */ s32 unk_0x350; // animation set, 0-3
    /* 0x354 */ s32 unk_0x354; // argument of fn_802D7F40, 0 if none
} UnkActor_80206538;

typedef struct SlotTable SlotTable;

extern const AnimFrame* lbl_804A59B0[4][8]; // animations by set and direction
extern const f32 lbl_8053F860; // 0.0f
extern const f32 lbl_8053F870; // 1.0f
extern const f32 lbl_8053F89C; // -8.0f
extern const f32 lbl_8053F8A0; // 8.0f
extern const f32 lbl_8053F8A4; // -1.0f

void fn_801D0ED0(UnkActor_80206538* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
u16 fn_801F6874(s32 direction); // direction to angle
SlotTable* fn_80204638(void);
void fn_80204834(SlotTable* table); // deactivates every actor of the table
void fn_80204A20(SlotTable* table, UnkActor_80206538* actor);
void fn_802072E4(UnkActor_80206538* self);
void* fn_802D6A9C(void);
u8 fn_802D7F40(void* self, s32 arg1);

static inline u32 minU32(u32 a, u32 b) {
    return b < a ? b : a;
}

static inline u32 maxU32(u32 a, u32 b) {
    return a < b ? b : a;
}

static inline s32 minS32(s32 a, s32 b) {
    return a < b ? a : b;
}

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Rect_copy(Rect* self, const Rect* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

// fn_802064E0
static inline u8 isUnk354Set(UnkActor_80206538* self) {
    s32 value = self->unk_0x354;
    u8 result = FALSE;

    if (value != 0 && fn_802D7F40(fn_802D6A9C(), value)) {
        result = TRUE;
    }
    return result;
}

void fn_80206538(UnkActor_80206538* self) {
    fn_801D0ED0(self);
    self->unk_0x34A = minU32(self->unk_0x090 & 0xF, 9);
    self->unk_0x34B = maxU32(3, (self->unk_0x090 >> 8) & 0xFF);
    self->unk_0x34C = maxU32(3, (self->unk_0x090 >> 16) & 0xFF);
    if (self->unk_0x34C <= self->unk_0x34B) {
        self->unk_0x34C = self->unk_0x34B + 1;
    }
    self->unk_0x350 = minS32((self->unk_0x090 >> 24) & 3, 3);
    self->unk_0x354 = self->unk_0x090 >> 27;
    fn_802072E4(self);
    Rect_set(&self->unk_0x080, lbl_8053F89C, lbl_8053F89C, lbl_8053F8A0, lbl_8053F8A0);
    self->unk_0x0B0 = 0x51303;
    self->unk_0x230 |= 0x200;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x32C.x = self->mPos.x;
    self->unk_0x32C.y = self->mPos.y;
    self->unk_0x32C.z = self->mPos.z;
    self->mAngle = fn_801F6874(self->mDirection);
    self->mState = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F860;
    self->unk_0x258 = lbl_8053F860;
    fn_801D2608(&self->mAnim, lbl_804A59B0[self->unk_0x350], 8);
    fn_801D22DC(&self->mAnim, self->mDirection, 2, 0);
    fn_801D1D60(&self->mAnim);
    fn_80204A20(fn_80204638(), self);
    if (isUnk354Set(self)) {
        Rect_set(&self->unk_0x060, lbl_8053F870, lbl_8053F870, lbl_8053F8A4, lbl_8053F8A4);
        Rect_copy(&self->unk_0x070, &self->unk_0x060);
        self->unk_0x0B0 = 0;
        self->unk_0x11C = 0;
        fn_80204834(fn_80204638());
    }
}
