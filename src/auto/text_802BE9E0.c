// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkVec2 {
    f32 x;
    f32 y;
} UnkVec2;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 unk_0xF4; /* flags */
} UnkEffect;

struct UnkActor_802BE9E0;

typedef struct UnkVtable_802BE9E0 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ void (*unk_0x30)(struct UnkActor_802BE9E0* self, s32 arg1, s32 arg2);
    /* 0x34 */ u8 (*unk_0x34)(struct UnkActor_802BE9E0* self);
} UnkVtable_802BE9E0;

/* Same object as in text_802BE8F8.c and text_802BED00.c */
typedef struct UnkActor_802BE9E0 {
    /* 0x000 */ UnkVtable_802BE9E0* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x94 - 0x70];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ UnkEffect* unk_0x234;
    /* 0x238 */ UnkEffect* unk_0x238;
    /* 0x23C */ UnkEffect* unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
} UnkActor_802BE9E0;

extern const f32 lbl_80540C1C; /* 8.0f */
extern const f32 lbl_80540C20; /* 1.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(void* actor, u32 soundId, s32 arg2);
s32 fn_801F2718(void* actor, u32 kind);
u16 fn_80226998(const Vec3f* pos, s32 layer);
s32 fn_8023AB94(UnkRect* rect, s32 arg1, UnkVec2* outPos);

#pragma cplusplus on
/* Same object as in text_802BE8F8.c and text_802BED00.c */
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x94 - 0x70];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState; /* 0 out, 1 burning */
    /* 0x234 */ UnkEffect* unk_0x234;
    /* 0x238 */ UnkEffect* unk_0x238;
    /* 0x23C */ UnkEffect* unk_0x23C; /* smoke after it went out */
    /* 0x240 */ s32 unk_0x240; /* 1: goes out by itself */
    /* 0x244 */ s32 unk_0x244; /* burning time */
    /* 0x248 */ s32 unk_0x248; /* smoke timer */
    /* 0x24C */ s32 unk_0x24C; /* burning timer */
    /* 0x250 */ s32 unk_0x250;
};
#pragma cplusplus reset

static inline void UnkRect_move(UnkRect* rect, f32 x, f32 y) {
    rect->left += x;
    rect->top += y;
    rect->right += x;
    rect->bottom += y;
}

static inline void Vec2f_set(UnkVec2* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

void fn_802BE9E0(UnkActor_802BE9E0* self) {
    UnkRect rect;
    UnkVec2 pos;
    UnkEffect* effect;

    if (self->unk_0x248 == 0) {
        effect = self->unk_0x23C;
        if (effect != NULL) {
            effect->unk_0xF4 |= 1;
            effect->unk_0x24 = 1;
            self->unk_0x23C = NULL;
        }
    } else {
        self->unk_0x248--;
    }

    rect.left = self->unk_0x060.left;
    rect.top = self->unk_0x060.top;
    rect.right = self->unk_0x060.right;
    rect.bottom = self->unk_0x060.bottom;
    Vec2f_set(&pos, lbl_80540C1C + self->mPos.x, lbl_80540C1C + self->mPos.y);
    rect.left += pos.x;
    rect.top += pos.y;
    rect.right += pos.x;
    rect.bottom += pos.y;

    switch (self->mState) {
        case 0:
            if (self->unk_0x094 != 0 || fn_8023AB94(&rect, self->mLayer, &pos) >= 0 || fn_801F2718(self, 'FIRE') >= 0) {
                if (fn_80226998(&self->mPos, self->mLayer) == 0x3D || fn_80226998(&self->mPos, self->mLayer) == 0x1DE) {
                    self->unk_0x234 = fn_8013CC50(self->mLayer, &self->mPos, 0xBD, 0, 0, NULL, NULL, 1, lbl_80540C20);
                    self->unk_0x238 = fn_8013CC50(self->mLayer, &self->mPos, 0x54A, 0, 0, NULL, NULL, 1, lbl_80540C20);
                    self->vtable->unk_0x30(self, 0xFF, 1);
                    fn_801F0E34(self, 0x30005, 0);
                    self->unk_0x0B0 = 0xC;
                    effect = self->unk_0x23C;
                    if (effect != NULL) {
                        effect->unk_0xF4 |= 1;
                        effect->unk_0x24 = 1;
                        self->unk_0x23C = NULL;
                    }
                    self->mState = 1;
                    self->unk_0x24C = self->unk_0x244;
                    self->unk_0x250 = 1;
                    self->unk_0x094 = 0;
                }
            }
            break;
        case 1:
            if (self->unk_0x24C != 0) {
                self->unk_0x24C--;
            }
            if (!self->vtable->unk_0x34(self) || (self->unk_0x240 == 1 && self->unk_0x24C == 0)) {
                self->unk_0x23C = fn_8013CC50(self->mLayer, &self->mPos, 0x57, 1, 0, NULL, NULL, 1, lbl_80540C20);
                self->unk_0x248 = 0x28;
                effect = self->unk_0x234;
                if (effect != NULL) {
                    effect->unk_0xF4 |= 1;
                    effect->unk_0x24 = 1;
                    self->unk_0x234 = NULL;
                }
                effect = self->unk_0x238;
                if (effect != NULL) {
                    effect->unk_0xF4 |= 1;
                    effect->unk_0x24 = 1;
                    self->unk_0x238 = NULL;
                }
                self->vtable->unk_0x30(self, 0xFF, 0);
                self->unk_0x0B0 = 0xD;
                self->mState = 0;
                self->unk_0x250 = 0;
            }
            break;
    }
}
