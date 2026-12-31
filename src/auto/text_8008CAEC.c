/* Functions from 0x8008CAEC to 0x8008E594, found by decomp-toolkit. */
#include "common.h"
typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;


/* JSystem's JUTGamePad. */

/* JUTGamePad::CButton */
typedef struct CButton {
    /* 0x00 */ u32 mButton;
    /* 0x04 */ u32 mTrigger;
    /* 0x08 */ u32 mRelease;
    /* 0x0C */ u8 mAnalogA;
    /* 0x0D */ u8 mAnalogB;
    /* 0x0E */ u8 mTriggerLeft;
    /* 0x0F */ u8 mTriggerRight;
    /* 0x10 */ f32 mAnalogL;
    /* 0x14 */ f32 mAnalogR;
    /* 0x18 */ u32 mRepeat;
    /* 0x1C */ u32 mRepeatTimer;
    /* 0x20 */ u32 mRepeatCount;
    /* 0x24 */ u32 mRepeatMask;
    /* 0x28 */ u32 mRepeatDelay;
    /* 0x2C */ u32 mRepeatRate;
} CButton;

/* JUTGamePad::CStick */
typedef struct CStick {
    /* 0x0 */ f32 mPosX;
    /* 0x4 */ f32 mPosY;
    /* 0x8 */ f32 mValue;
    /* 0xC */ s16 mAngle;
} CStick;

typedef void (*ResetCallback)(s32 port, void* arg);

extern ResetCallback lbl_8053A93C; /* C3ButtonReset::sCallback */
extern void* lbl_8053A940;         /* C3ButtonReset::sCallbackArg */
extern u8 lbl_8053A950;            /* C3ButtonReset::sResetSwitchPushing */
extern u8 lbl_8053A951;            /* C3ButtonReset::sResetOccurred */
extern s32 lbl_8053A954;           /* C3ButtonReset::sResetOccurredPort */
extern const f32 lbl_8053B8A0;     /* 0.0f */

BOOL fn_80044474(void);     /* OSGetResetSwitchState */
void fn_8008E364(u32 mask); /* JUTGamePad::CRumble::setEnabled */
BOOL fn_8008E4A4(u32 mask); /* JUTGamePad::recalibrate */

extern void* fn_80086EDC(GlobalObject* object, s16 flag);
extern void dtor_80084580(void* ptr);
void* fn_8008CAEC(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_80086EDC(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

extern u8 lbl_80499428[];
void* fn_8008CE88(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80499428;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8008D864(void) {
    if (!lbl_8053A951) {
        if (fn_80044474()) {
            lbl_8053A950 = TRUE;
        } else {
            if (lbl_8053A950 == TRUE) {
                lbl_8053A951 = TRUE;
                lbl_8053A954 = -1;
                if (lbl_8053A93C != NULL) {
                    lbl_8053A93C(-1, lbl_8053A940);
                }
            }
            lbl_8053A950 = FALSE;
        }
    }
}

void fn_8008D8E4(void) {
    fn_8008E364(0);
    fn_8008E4A4(0xF0000000);
}

void fn_8008D910(CButton* self) {
    self->mButton = 0;
    self->mTrigger = 0;
    self->mRelease = 0;
    self->mRepeat = 0;
    self->mAnalogA = 0;
    self->mAnalogB = 0;
    self->mTriggerLeft = 0;
    self->mTriggerRight = 0;
    self->mRepeatTimer = 0;
    self->mRepeatCount = 0;
    self->mRepeatMask = 0;
    self->mRepeatDelay = 0;
    self->mRepeatRate = 0;
}

void fn_8008DADC(CStick* self) {
    self->mPosX = lbl_8053B8A0;
    self->mPosY = lbl_8053B8A0;
    self->mValue = lbl_8053B8A0;
    self->mAngle = 0;
}
