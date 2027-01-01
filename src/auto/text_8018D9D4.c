// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[4];
    /* 0x83 */ u8 unk_0x83;
} UnkStruct_8053AAF8;


#pragma exceptions on

/* JPABaseEmitter */
typedef struct UnkEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0x7C];
    /* 0xA4 */ Vec3f mGlobalTrans;
    /* 0xB0 */ u8 unk_0xB0[0x44];
    /* 0xF4 */ u32 mStatus;
} UnkEmitter;

static inline void setGlobalTranslation(UnkEmitter* emitter, f32 x, f32 y, f32 z) {
    emitter->mGlobalTrans.x = x;
    emitter->mGlobalTrans.y = y;
    emitter->mGlobalTrans.z = z;
}

static inline void becomeInvalidEmitter(UnkEmitter* emitter) {
    emitter->mStatus |= 1;
    emitter->mMaxFrame = 1;
}

typedef struct UnkStruct_8018D9D4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x1C];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xE2];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x99];
    /* 0x230 */ s32 unk_0x230;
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
    /* 0x264 */ s32 mAnimFrame;
    /* 0x268 */ s32 mAnim;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 mAnimStart; /* first entry of mAnim in lbl_804A1B70 */
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s16 unk_0x278;
    /* 0x27A */ u8 unk_0x27A;
    /* 0x27B */ u8 unk_0x27B;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ f32 unk_0x294;
    /* 0x298 */ f32 unk_0x298;
    /* 0x29C */ u8 unk_0x29C;
    /* 0x2A0 */ Vec3f unk_0x2A0;
    /* 0x2AC */ Vec3f unk_0x2AC;
    /* 0x2B8 */ f32 unk_0x2B8;
    /* 0x2BC */ f32 unk_0x2BC;
    /* 0x2C0 */ f32 unk_0x2C0;
    /* 0x2C4 */ Vec3f unk_0x2C4;
    /* 0x2D0 */ Vec3f unk_0x2D0;
    /* 0x2DC */ Vec3f unk_0x2DC;
    /* 0x2E8 */ s32 unk_0x2E8[4];
    /* 0x2F8 */ Vec3f unk_0x2F8[4];
    /* 0x328 */ UnkEmitter* unk_0x328;
    /* 0x32C */ UnkEmitter* unk_0x32C;
    /* 0x330 */ UnkEmitter* unk_0x330;
} UnkStruct_8018D9D4;

extern u8 lbl_804A1E50[]; /* vtable */

extern const f32 lbl_8053E0F8;
extern const f32 lbl_8053E130;
extern const f32 lbl_8053E140;
extern const f32 lbl_8053E1B4;

extern const f32 lbl_8053E128; /* 60.0f */
extern const f32 lbl_8053E190; /* 4.0f */
extern const f32 lbl_8053E1C4;

extern const f32 lbl_8053E0C8; /* 0.0f */
extern const f32 lbl_8053E0D0; /* 1.0f */
extern const f32 lbl_8053E0E0;
extern const f32 lbl_8053E0E4;
extern const f32 lbl_8053E104;
extern const f32 lbl_8053E124;
extern const f32 lbl_8053E168;
extern const f32 lbl_8053E16C;
extern const f32 lbl_8053E170;
extern const f32 lbl_8053E18C;

extern s32 lbl_804A1B70[]; /* frames of all animations */

UnkEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_8018E30C(UnkStruct_8018D9D4* self, s32 anim); /* starts an animation */
void fn_801F0E34(UnkStruct_8018D9D4* actor, u32 soundId, s32 arg2);
u8 fn_8022F478(s32 player);
u8 fn_80230188(s32 player);
u8 fn_8023061C(s32 index, s32 arg1);
s32 fn_8023DE58(s32 player);
u8 fn_8023F264(s32 player);
u8 fn_802D800C(void* self, s32 bit);
typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_8053E1B0; /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053E1BC; /* 0.03f */
extern const f32 lbl_8053E1C0; /* 0.005f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
s32 fn_801F7818(void* manager, s32 type, s32 layer, void* actors, s32 excludeId);
void* fn_801F856C(void); /* actor manager */
u8 fn_80236BEC(s32 player);
void fn_8023DFF4(s32 player, const Vec3f* velocity);
Vec3f* fn_8023E724(s32 player); /* the player's position */

#pragma cplusplus on
/* 'FIRE' actor */
struct UnkFireActor {
    virtual void unk_vt08();
    virtual void unk_vt0C();
    virtual void unk_vt10();
    virtual void unk_vt14();
    virtual void unk_vt18();
    virtual void unk_vt1C();
    virtual void unk_vt20();
    virtual void unk_vt24();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 mParams;
};

static inline s32 findFires(s32 layer, UnkFireActor** fires) {
    return fn_801F7818(fn_801F856C(), 'FIRE', layer, fires, -1);
}
#pragma cplusplus reset

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053E1B0;
}

static inline f32 sins(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 coss(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline f32 fabsf(f32 x) {
    return __fabs(x);
}

static inline BOOL isPlayerLayer(s32 layer, s32 player) {
    return layer == fn_8023DE58(player);
}

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
void fn_8022ADCC(void);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void fn_802D8050(void* self, s32 arg1, u8 arg2, s8 arg3);

UnkStruct_8018D9D4* fn_8018D9D4(UnkStruct_8018D9D4* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A1E50;
        fn_801EE434(self->unk_0x328);
        fn_801EE434(self->unk_0x32C);
        fn_801EE434(self->unk_0x330);
        if (self->unk_0x26C == 0) {
            fn_802D7440(fn_802D6A9C(), 1);
            fn_8022ADCC();
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_8018DA6C(UnkStruct_8018D9D4* self) {
    s32 i;

    if (self->unk_0x27B == 1) {
        return 0;
    }
    if (fn_802D800C(fn_802D6A9C(), (self->mParams >> 12) & 0x1F) &&
        fn_802D800C(fn_802D6A9C(), (self->mParams >> 17) & 0x1F) &&
        fn_802D800C(fn_802D6A9C(), (self->mParams >> 22) & 0x1F) &&
        fn_802D800C(fn_802D6A9C(), (self->mParams >> 27) & 0x1F)) {
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i) && isPlayerLayer(self->mLayer, i) && !fn_8022F478(i) && fn_80230188(i) &&
                self->unk_0x29C == 1) {
                fn_8023061C(i, 0);
                self->unk_0x29C = 0;
            }
        }
        if (lbl_8053E0F8 != self->unk_0x284) {
            self->unk_0x284 = lbl_8053E0F8;
            self->unk_0x244 = 300;
            fn_801F0E34(self, 0x4001F, 0);
        }
        if (self->unk_0x280 > lbl_8053E1B4) {
            self->unk_0x27C = -1;
            if (self->unk_0x328 != NULL) {
                becomeInvalidEmitter(self->unk_0x328);
                self->unk_0x328 = NULL;
            }
            if (self->unk_0x32C != NULL) {
                becomeInvalidEmitter(self->unk_0x32C);
                self->unk_0x32C = NULL;
            }
            if (self->unk_0x330 != NULL) {
                becomeInvalidEmitter(self->unk_0x330);
                self->unk_0x330 = NULL;
            }
            self->unk_0x294 = lbl_8053E130;
            self->unk_0x230 = 6;
            return 1;
        }
    } else {
        self->unk_0x284 = lbl_8053E140;
    }
    return 0;
}

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_8018DC70(UnkStruct_8018D9D4* self, s32 mode) {
    if (self->unk_0x26C != 1 && self->unk_0x27A == 1) {
        Vec3f velocity;
        s32 i;

        velocity.x = velocity.y = velocity.z = 0.0f;
        if (self->unk_0x254 < 0) {
            for (i = 0; i < 4; i++) {
                if (fn_8023F264(i) && isPlayerLayer(self->mLayer, i) && !fn_80230188(i) &&
                    (mode == 3 || fn_8023E724(i)->y > self->mPos.y)) {
                    f32 x = self->mPos.x;
                    f32 y = self->mPos.y;

                    y -= 32.0f;
                    f32 dx = fn_8023E724(i)->x - x;
                    f32 dy = fn_8023E724(i)->y - y;
                    u16 angle = atan2Angle(dx, dy);

                    if (mode == 1 || angle < 0x2000 || angle >= 0xE000) {
                        switch (mode) {
                        case 3:
                            angle += 0x8000;
                            velocity.x = 3.5f;
                            velocity.y = 3.5f;
                            break;
                        case 1:
                            velocity.x = 2.0f;
                            velocity.y = 2.0f;
                            break;
                        case 0:
                        case 2:
                        default:
                            velocity.x = 3.0f;
                            velocity.y = 3.0f;
                            break;
                        }
                        if (mode == 0 || mode == 1) {
                            UnkFireActor* fires[1024];
                            s32 count = findFires(self->mLayer, fires);

                            for (s32 j = 0; j < count; j++) {
                                UnkFireActor* fire = fires[j];

                                if (fire != NULL && ((fire->mParams >> 6) & 3) == 0 &&
                                    fabsf(fire->mPos.x - self->mPos.x) < 80.0f) {
                                    f32 fireY;
                                    f32 selfY = self->mPos.y;

                                    fireY = fire->mPos.y;
                                    if (selfY - 16.0f < fireY && fabsf(fireY - selfY) < 120.0f) {
                                        fire->unk_vt24();
                                    }
                                }
                            }
                        }
                        /* the further away the player is, the slower */
                        if (mode != 1) {
                            const Vec3f* playerPos;
                            f32 distance;
                            f32 rate;

                            playerPos = fn_8023E724(i);
                            rate = lbl_8053E1BC;
                            distance = fabsf(playerPos->x - x);
                            velocity.x -= rate * distance;
                            if (velocity.x < 0.2f) {
                                velocity.x = 0.2f;
                            }
                            playerPos = fn_8023E724(i);
                            rate = lbl_8053E1C0;
                            distance = fabsf(playerPos->y - y);
                            velocity.y -= rate * distance;
                            if (velocity.y < 0.2f) {
                                velocity.y = 0.2f;
                            }
                        }
                        velocity.x *= sins(angle);
                        velocity.y *= coss(angle);
                        if (!fn_80236BEC(i)) {
                            fn_8023DFF4(i, &velocity);
                        }
                    }
                }
            }
        }
    }
}

extern "C" void fn_8018DFCC(UnkStruct_8018D9D4* self) {
    Vec3f pos;

    pos.x = self->mPos.x;
    pos.y = self->mPos.y;
    pos.z = self->mPos.z;
    pos.x -= lbl_8053E190;
    if (self->unk_0x26C != 1) {
        if (self->mAnim == 4 || self->mAnim == 6 || self->mAnim == 11) {
            fn_801F0E34(self, 0x40049, 0);
        }
        if (self->mAnim == 2) {
            fn_801F0E34(self, 0x4004B, 0);
        }
        if (self->unk_0x234 == 0) {
            switch (self->mAnim) {
            case 0:
                self->mAnimFrame++;
                if (self->mAnimFrame > 5) {
                    self->mAnimFrame = 0;
                }
                break;
            case 3:
            case 5:
            case 11:
                self->mAnimFrame++;
                if (self->mAnimFrame > 7) {
                    if (self->mAnim == 3) {
                        fn_8018E30C(self, 4);
                    } else if (self->mAnim == 5) {
                        fn_8018E30C(self, 6);
                    } else {
                        self->mAnimFrame = 7;
                    }
                    self->unk_0x27A = 1;
                }
                break;
            case 4:
            case 6:
                pos.y += lbl_8053E128;
                if (self->unk_0x328 != NULL) {
                    setGlobalTranslation(self->unk_0x328, pos.x, pos.y, pos.z);
                }
                if (self->unk_0x32C != NULL) {
                    setGlobalTranslation(self->unk_0x32C, pos.x, pos.y, pos.z);
                }
                self->mAnimFrame++;
                self->mAnimFrame &= 3;
                break;
            case 1:
            case 10:
                self->mAnimFrame++;
                if (self->mAnimFrame > 7) {
                    if (self->mAnim == 1) {
                        fn_8018E30C(self, 2);
                    } else {
                        self->mAnimFrame = 7;
                    }
                    self->unk_0x27A = 1;
                }
                break;
            case 2:
                pos.y += lbl_8053E1C4;
                if (self->unk_0x328 != NULL) {
                    setGlobalTranslation(self->unk_0x328, pos.x, pos.y, pos.z);
                }
                if (self->unk_0x32C != NULL) {
                    setGlobalTranslation(self->unk_0x32C, pos.x, pos.y, pos.z);
                }
                self->mAnimFrame++;
                self->mAnimFrame &= 3;
                break;
            case 7:
            case 9:
                self->mAnimFrame++;
                if (self->mAnimFrame > 21) {
                    if (self->mAnim == 7) {
                        fn_8018E30C(self, 8);
                    } else {
                        self->mAnimFrame = 21;
                    }
                    self->unk_0x27A = 1;
                }
                break;
            case 8:
                self->mAnimFrame++;
                if (self->mAnimFrame > 5) {
                    self->mAnimFrame = 0;
                }
                break;
            case 12:
                self->mAnimFrame++;
                if (self->mAnimFrame > 11) {
                    fn_8018E30C(self, 13);
                    self->unk_0x27A = 1;
                }
                break;
            case 13:
                self->mAnimFrame++;
                self->mAnimFrame &= 3;
                break;
            }
            self->unk_0x234 = lbl_804A1B70[self->mAnimStart + self->mAnimFrame];
        }
    }
}

extern "C" void fn_8018E30C(UnkStruct_8018D9D4* self, s32 anim) {
    Vec3f pos;

    pos.x = self->mPos.x;
    pos.y = self->mPos.y;
    pos.z = self->mPos.z;
    pos.x -= lbl_8053E190;
    if (self->unk_0x26C != 1 && anim >= 0) {
        if (self->mAnim != anim) {
            self->mAnim = anim;
            self->unk_0x27A = 0;
            self->unk_0x234 = 0;
            self->mAnimFrame = 0;
        } else {
            return;
        }
        switch (self->mAnim) {
        case 0:
            self->mAnimStart = 0;
            break;
        case 1:
        case 10:
            fn_801F0E34(self, 0x4004C, 0);
            self->mAnimStart = 6;
            break;
        case 2:
            if (self->unk_0x328 != NULL) {
                becomeInvalidEmitter(self->unk_0x328);
            }
            if (self->unk_0x32C != NULL) {
                becomeInvalidEmitter(self->unk_0x32C);
            }
            pos.y += lbl_8053E1C4;
            self->unk_0x328 = fn_8013CC50(self->mLayer, &pos, 0x54, 1, 2, NULL, NULL, 1, lbl_8053E0D0);
            self->unk_0x32C = fn_8013CC50(self->mLayer, &pos, 0x55, 1, 2, NULL, NULL, 1, lbl_8053E0D0);
            self->mAnimStart = 14;
            break;
        case 3:
        case 5:
        case 11:
            self->mAnimStart = 18;
            break;
        case 4:
        case 6:
            if (self->unk_0x328 != NULL) {
                becomeInvalidEmitter(self->unk_0x328);
            }
            if (self->unk_0x32C != NULL) {
                becomeInvalidEmitter(self->unk_0x32C);
            }
            pos.y += lbl_8053E128;
            if (self->mAnim == 4) {
                self->unk_0x328 = fn_8013CC50(self->mLayer, &pos, 0x52, 1, 2, NULL, NULL, 1, lbl_8053E0D0);
                self->unk_0x32C = 0;
            } else {
                self->unk_0x328 = fn_8013CC50(self->mLayer, &pos, 0x50, 1, 2, NULL, NULL, 1, lbl_8053E0D0);
                self->unk_0x32C = fn_8013CC50(self->mLayer, &pos, 0x51, 1, 2, NULL, NULL, 1, lbl_8053E0D0);
            }
            self->mAnimStart = 26;
            break;
        case 7:
        case 9:
            self->mAnimStart = 30;
            break;
        case 8:
            self->mAnimStart = 52;
            break;
        case 12:
            self->mAnimStart = 59;
            break;
        case 13:
            self->mAnimStart = 71;
            break;
        }
        self->unk_0x234 = lbl_804A1B70[self->mAnimStart + self->mAnimFrame];
    }
}

extern Vec3f lbl_804C18B8;  /* position of the last actor set up with unk_0x26C */
extern s32 lbl_80539FC8;    /* its layer */
extern s32 lbl_80539FCC;
extern s32 lbl_80539FD0;
extern void* lbl_8053AF80; /* sound manager */
extern const f32 lbl_8053E0D0;
extern "C" void fn_80458F9C(void* self, u32 fadeCount);
extern "C" void fn_8018E5E4(UnkStruct_8018D9D4* self) {
    self->unk_0x080 = lbl_8053E104;
    self->unk_0x084 = lbl_8053E104;
    self->unk_0x088 = lbl_8053E0E4;
    self->unk_0x08C = lbl_8053E0E4;
    self->unk_0x26C = self->mParams & 1;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    for (int i = 0; i < 4; i++) {
        self->unk_0x2E8[i] = 0;
        self->unk_0x2F8[i].x = self->mPos.x;
        self->unk_0x2F8[i].y = self->mPos.y;
        self->unk_0x2F8[i].z = self->mPos.z;
    }
    lbl_804C18B8.x = lbl_804C18B8.y = lbl_804C18B8.z = lbl_8053E0C8;
    lbl_80539FC8 = -1;
    self->mAnimStart = 0;
    self->mAnimFrame = 0;
    self->unk_0x280 = lbl_8053E0C8;
    self->unk_0x288 = lbl_8053E0C8;
    self->mAnim = 0;
    self->unk_0x27B = 0;
    self->unk_0x29C = 0;
    self->unk_0x2AC.x = self->unk_0x2AC.y = self->unk_0x2AC.z = lbl_8053E0C8;
    self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_8053E0C8;
    self->unk_0x2A0.x = self->mPos.x;
    self->unk_0x2A0.y = self->mPos.y;
    self->unk_0x2A0.z = self->mPos.z;
    self->unk_0x2C4.x = self->mPos.x;
    self->unk_0x2C4.y = self->mPos.y;
    self->unk_0x2C4.z = self->mPos.z;
    self->unk_0x2D0.x = self->mPos.x;
    self->unk_0x2D0.y = self->mPos.y;
    self->unk_0x2D0.z = self->mPos.z;
    self->unk_0x2DC.x = self->mPos.x;
    self->unk_0x2DC.y = self->mPos.y;
    self->unk_0x2DC.z = self->mPos.z;
    self->unk_0x254 = -1;
    self->unk_0x196 = 1;
    self->unk_0x294 = lbl_8053E0D0;
    self->unk_0x298 = lbl_8053E0D0;
    self->unk_0x2B8 = lbl_8053E0D0;
    self->unk_0x2BC = lbl_8053E0D0;
    self->unk_0x2C0 = lbl_8053E18C;
    self->unk_0x27A = 0;
    self->unk_0x28C = lbl_8053E0C8;
    self->unk_0x284 = lbl_8053E140;
    self->unk_0x290 = lbl_8053E0C8;
    self->unk_0x274 = 0x300;
    self->unk_0x328 = 0;
    self->unk_0x32C = 0;
    self->unk_0x330 = 0;
    self->unk_0x27C = -1;
    self->unk_0x278 = 0;
    if (self->unk_0x26C == 0) {
        lbl_80539FCC = -1;
        lbl_80539FD0 = 9;
        self->unk_0x2A0.y += lbl_8053E0E0;
        fn_802D7440(fn_802D6A9C(), 0);
        self->unk_0x060 = lbl_8053E168;
        self->unk_0x064 = lbl_8053E16C;
        self->unk_0x068 = lbl_8053E170;
        self->unk_0x06C = lbl_8053E124;
        fn_80458F9C(lbl_8053AF80, 60);
        self->unk_0x230 = 0;
    } else {
        self->unk_0x060 = lbl_8053E104;
        self->unk_0x064 = lbl_8053E104;
        self->unk_0x068 = lbl_8053E0E4;
        self->unk_0x06C = lbl_8053E0E4;
        self->unk_0x0B0 = 0x05040004;
        lbl_80539FC8 = self->mLayer;
        lbl_804C18B8.x = self->unk_0x2A0.x;
        lbl_804C18B8.y = self->unk_0x2A0.y;
        lbl_804C18B8.z = self->unk_0x2A0.z;
        self->unk_0x230 = 26;
    }
}

#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_8018E890(void) {

}

void fn_8018E894(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x234) = arg1;
}

extern UnkStruct_8053AAF8* lbl_8053AAF8;
void fn_80138A30(void* arg0);
void fn_8018E89C(void) {
    fn_80138A30(lbl_8053AAF8);
}

void fn_8018E8C0(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_8018E8DC(s32 arg0, u8 arg1, s8 arg2) {
    fn_802D8050(fn_802D6A9C(), arg0, arg1, arg2);
}

u8 fn_802D800C(void* self, s32 bit);
u8 fn_8018E930(s32 id) {
    return fn_802D800C(fn_802D6A9C(), id);
}

