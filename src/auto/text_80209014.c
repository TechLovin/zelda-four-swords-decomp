// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // other layers
};

struct UnkChild_80209014 {
    /* 0x00 */ s32 mId;
    /* 0x04 */ u8 unk_0x04[0x24 - 0x4];
}; // size 0x24

struct UnkTarget_80209014 {
    void setActive(u8 active) { unk_0x11C = active; }

    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C; // active
};

class UnkActor_80209014 {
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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    void setActive(u8 active) { unk_0x11C = active; }

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x248 - 0x11D];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x2B0 - 0x254];
    /* 0x2B0 */ UnkChild_80209014 mChildren[4];
    /* 0x340 */ u8 unk_0x340[0x348 - 0x340];
    /* 0x348 */ s32 unk_0x348;
};

extern "C" {
extern const f32 lbl_8053F924;

UnkScene* fn_802D6A9C(void);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80207A60(UnkActor_80209014* self);
void fn_8020B500(UnkTarget_80209014* self);
void fn_80209014(UnkActor_80209014* self);
}

static inline UnkTarget_80209014* getChild(UnkActor_80209014* self, s32 index) {
    return (UnkTarget_80209014*)fn_801F666C(fn_801F856C(), self->mChildren[index].mId);
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    }
    return &scene->unk_0xDC;
}

static inline void updateState(UnkActor_80209014* self) {
    s32 i;

    switch (self->mState) {
    case 2:
        break;
    case 0:
        if ((self->unk_0x348 == 0 && self->mTimer >= self->unk_0x250) || self->unkVirtual_0x34()) {
            for (i = 0; i < 4; i++) {
                UnkTarget_80209014* child = getChild(self, i);
                if (child != NULL) {
                    fn_8020B500(child);
                }
            }
            self->mTimer = 0;
            self->mState = 1;
        }
        break;
    case 1: {
        const UnkBox* box = getLayerBox(self->mLayer);

        if (self->mPos.x < box->left - lbl_8053F924 || self->mPos.x > lbl_8053F924 + box->right) {
            self->setActive(FALSE);
            for (i = 0; i < 4; i++) {
                UnkTarget_80209014* child = getChild(self, i);
                if (child != NULL) {
                    child->setActive(FALSE);
                }
            }
        }
        break;
    }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80209014(UnkActor_80209014* self) {
    s32 i;
    s32 layer;
    UnkScene* scene;
    const UnkBox* box;
    UnkTarget_80209014* child;

    fn_80207A60(self);
    switch (self->mState) {
    case 2:
        break;
    case 0:
        if ((self->unk_0x348 == 0 && self->mTimer >= self->unk_0x250) || self->unkVirtual_0x34()) {
            for (s32 j = 0; j < 4; j++) {
                child = getChild(self, j);
                if (child != NULL) {
                    fn_8020B500(child);
                }
            }
            self->mTimer = 0;
            self->mState = 1;
        }
        break;
    case 1:
        layer = self->mLayer;
        scene = fn_802D6A9C();
        if (layer < 8) {
            box = &scene->unk_0xCC;
        } else {
            box = &scene->unk_0xDC;
        }
        if (self->mPos.x < box->left - lbl_8053F924 || self->mPos.x > lbl_8053F924 + box->right) {
            self->setActive(FALSE);
            for (i = 0; i < 4; i++) {
                child = getChild(self, i);
                if (child != NULL) {
                    child->setActive(FALSE);
                }
            }
        }
        break;
    }
}
#pragma cplusplus reset
