// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

typedef f32 Mtx[3][4];

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    void grow(f32 amount) {
        left -= amount;
        top -= amount;
        right += amount;
        bottom += amount;
    }
    bool contains(const Vec3f& pos) const {
        if (pos.x < left || pos.y < top || pos.x >= right || pos.y >= bottom) {
            return false;
        }
        return true;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    const UnkBox& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
};

struct JPABaseEmitter {
    void becomeInvalidEmitter() {
        mFlags |= 1;
        mMaxFrame = 1;
    }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0x68 - 0x28];
    /* 0x68 */ Mtx mGlobalRot;
    /* 0x98 */ u8 unk_0x98[0xF4 - 0x98];
    /* 0xF4 */ u32 mFlags;
};

struct UnkEmitterCallback {
    /* 0x0 */ void* vtable;
    /* 0x4 */ Vec3f mPos;
}; // size 0x10

/* same object as in text_80277220.c, text_802791B0.c and text_80279CFC.c */
struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x350 - 0x14];
    /* 0x0350 */ Vec3f unk_0x350; // velocity
    /* 0x035C */ u8 unk_0x35C[0x3B4 - 0x35C];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x3FA - 0x3E0];
    /* 0x03FA */ u8 unk_0x3FA; // frame counter
    /* 0x03FB */ u8 unk_0x3FB[0x3FD - 0x3FB];
    /* 0x03FD */ u8 unk_0x3FD; // animation frame
    /* 0x03FE */ u8 unk_0x3FE[0x488 - 0x3FE];
    /* 0x0488 */ s32 unk_0x488;
    /* 0x048C */ u8 unk_0x48C[0x11E4 - 0x48C];
    /* 0x11E4 */ s32 unk_0x11E4;
    /* 0x11E8 */ u8 unk_0x11E8;
    /* 0x11E9 */ u8 unk_0x11E9;
    /* 0x11EA */ u8 unk_0x11EA[0x1248 - 0x11EA];
    /* 0x1248 */ s32 unk_0x1248; // state
    /* 0x124C */ u8 unk_0x124C[0x132C - 0x124C];
    /* 0x132C */ JPABaseEmitter* unk_0x132C;
    /* 0x1330 */ UnkEmitterCallback unk_0x1330; // of the unk_0x132C emitter
    /* 0x1340 */ u8 unk_0x1340[0x1344 - 0x1340];
    /* 0x1344 */ Vec3f unk_0x1344; // position of the unk_0x132C emitter
    /* 0x1350 */ u8 unk_0x1350[0x135C - 0x1350];
    /* 0x135C */ JPABaseEmitter* unk_0x135C;
    /* 0x1360 */ u8 unk_0x1360[0x136C - 0x1360];
    /* 0x136C */ JPABaseEmitter* unk_0x136C;
    /* 0x1370 */ JPABaseEmitter* unk_0x1370; // on tile type 0x39
    /* 0x1374 */ u8 unk_0x1374[0x1398 - 0x1374];
    /* 0x1398 */ UnkEmitterCallback unk_0x1398;
    /* 0x13A8 */ UnkEmitterCallback unk_0x13A8;
};

extern "C" {
extern const s32 lbl_8046BC98[4]; // emitter angles by direction
extern const f32 lbl_80540288;    // 1.0f
extern const f32 lbl_8054028C;    // 0.0f
extern const f32 lbl_805402A0;    // 3.0f
extern const f32 lbl_805402A4;

void fn_800EF008(s16 x, s16 y, s16 z, Mtx dst); // JPAGetXYZRotateMtx
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);
u16 fn_8022461C(const Vec3f* pos, s32 layer); // the tile type at a position
s32 fn_8024189C(UnkPlayer* player);           // health
u8 fn_80251AEC(UnkPlayer* player, s32 state); // requests a state change
void fn_802685D4(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);
void fn_802808E8(UnkPlayer* player, f32 speed);
UnkScene* fn_802D6A9C(void);
}

static inline void Vec3f_addTo(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void JPABaseEmitter_setGlobalRotation(JPABaseEmitter* emitter, s16 x, s16 y, s16 z) {
    fn_800EF008(x, y, z, emitter->mGlobalRot);
}

static inline void UnkPlayer_land(UnkPlayer* self) {
    if (self->unk_0x3FA >= 20 && self->mPos.z <= lbl_8054028C) {
        if (fn_8024189C(self) <= 0) {
            fn_80251AEC(self, 0x33);
        } else if (self->unk_0x1248 == 0x4A || self->unk_0x1248 == 0x4B) {
            fn_80251AEC(self, self->unk_0x1248);
        } else {
            fn_80251AEC(self, 0);
        }
    }
}

extern "C" void fn_80279824(UnkPlayer* self) {
    Vec3f_addTo(&self->mPos, &self->unk_0x350);
    if (self->mPos.z < 0.0f) {
        self->mPos.z = 0.0f;
    }
    if (self->unk_0x350.z >= -4.0f) {
        self->unk_0x350.z -= 0.25f;
        if (self->unk_0x350.z < -4.0f) {
            self->unk_0x350.z = -4.0f;
        }
    }

    self->unk_0x3FA++;
    if (self->unk_0x3FA < 10) {
        if (self->unk_0x488 > 0) {
            self->unk_0x3FD = 0;
        } else {
            self->unk_0x3FD = 1;
        }
    } else if (self->unk_0x3FA < 14) {
        self->unk_0x3FD = 2;
    } else {
        self->unk_0x3FD = 3;
    }

    if (self->unk_0x11E4 == 3) {
        self->unk_0x11E9 = 1;

        int layer = self->mLayer;
        UnkBox box = fn_802D6A9C()->getLayerBox(layer);
        box.grow(-16.0f);
        if (!box.contains(self->mPos)) {
            // nothing happens outside of the area
        }
        UnkPlayer_land(self);
    } else {
        if (self->mPos.z <= lbl_8054028C) {
            fn_802808E8(self, lbl_805402A4);
        }
        UnkPlayer_land(self);
    }

    if (self->unk_0x135C != 0) {
        switch (self->mDirection) {
            case 0:
            case 1:
            case 3:
                fn_8013CB44(self->unk_0x135C, &self->mPos, 0, 0, 1);
                break;
            case 2:
                fn_8013CB44(self->unk_0x135C, &self->mPos, 0, -1, 1);
                break;
        }
        s32 angle = lbl_8046BC98[self->mDirection];
        JPABaseEmitter_setGlobalRotation(self->unk_0x135C, 0, angle, 0);
    }

    if (self->unk_0x132C != 0) {
        self->unk_0x1344.x = self->mPos.x;
        self->unk_0x1344.y = self->mPos.y;
        self->unk_0x1344.z = self->mPos.z;
        if (self->mDirection == 2) {
            self->unk_0x1344.y -= lbl_805402A0;
        } else if (self->mDirection == 3) {
            self->unk_0x1344.y += lbl_805402A0;
        }
        self->unk_0x1330.mPos.x = self->unk_0x1344.x;
        self->unk_0x1330.mPos.y = self->unk_0x1344.y;
        self->unk_0x1330.mPos.z = self->unk_0x1344.z;
        s32 angle = lbl_8046BC98[self->mDirection];
        JPABaseEmitter_setGlobalRotation(self->unk_0x132C, 0, angle, 0);
    }

    if (self->mPos.z <= lbl_8054028C) {
        if (fn_8022461C(&self->mPos, self->mLayer) == 0x39) {
            if (self->unk_0x1370 == 0) {
                self->unk_0x1370 =
                    fn_8013CC50(self->mLayer, &self->mPos, 0x3D4, 0, -1, &self->unk_0x13A8, 0, 1, lbl_80540288);
            } else {
                fn_8013CB44(self->unk_0x1370, &self->mPos, 0, -1, 1);
            }
            if (self->unk_0x136C != 0) {
                self->unk_0x136C->becomeInvalidEmitter();
                self->unk_0x136C = 0;
            }
        } else {
            if (self->unk_0x136C == 0) {
                self->unk_0x136C =
                    fn_8013CC50(self->mLayer, &self->mPos, 0x3D3, 0, -1, &self->unk_0x1398, 0, 1, lbl_80540288);
            } else {
                fn_8013CB44(self->unk_0x136C, &self->mPos, 0, -1, 1);
            }
            if (self->unk_0x1370 != 0) {
                self->unk_0x1370->becomeInvalidEmitter();
                self->unk_0x1370 = 0;
            }
        }
    }

    if (self->unk_0x11E4 == 0x17 || self->unk_0x11E4 == 0x19) {
        fn_802685D4(self);
    } else {
        fn_80268B3C(self);
    }
}
