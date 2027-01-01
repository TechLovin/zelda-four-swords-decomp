/* Functions from 0x8008CAEC to 0x8008E594, found by decomp-toolkit. */
#include "common.h"
typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;


/* JSystem's JUTGamePad. */

#pragma cplusplus on
/* JUTGamePad::CButton */
typedef struct CButton {
    CButton();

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
    CStick();

    /* 0x0 */ f32 mPosX;
    /* 0x4 */ f32 mPosY;
    /* 0x8 */ f32 mValue;
    /* 0xC */ s16 mAngle;
    /* 0xE */ s8 unk_0xE; /* raw x */
    /* 0xF */ s8 unk_0xF; /* raw y */
} CStick; // size 0x10
#pragma cplusplus reset

/* JUTGamePad::CRumble */
typedef struct CRumble {
    /* 0x00 */ u32 mFrame;
    /* 0x04 */ u32 mLength;
    /* 0x08 */ u8* mData;
    /* 0x0C */ u32 mFrameCount;
    /* 0x10 */ u8* unk_0x10; /* pattern of the frames that stop hard */
} CRumble; // size 0x14

/* JUTGamePad::CRumble::ERumble */
typedef enum ERumble {
    RUMBLE_ONCE,    /* play the pattern once */
    RUMBLE_FOREVER, /* repeat it until stopped */
    RUMBLE_LENGTH   /* play it for a given number of frames */
} ERumble;

#define PAD_MOTOR_STOP 0
#define PAD_MOTOR_RUMBLE 1
#define PAD_MOTOR_STOP_HARD 2

extern u32 lbl_80499470[4]; /* channel_mask */
extern u8 lbl_8053A934[4];  /* JUTGamePad::CRumble::mStatus */
extern u32 lbl_8053A938;    /* JUTGamePad::CRumble::mEnabled */

void fn_8004EA24(s32 chan, u32 command);  /* PADControlMotor */
void fn_8008DF30(s32 port, u8 stopHard);  /* JUTGamePad::CRumble::stopMotor */

/* JUTGamePad::CRumble::isEnabled */
#pragma cplusplus on
static inline bool CRumble_isEnabled(u32 mask) {
    return (lbl_8053A938 & mask) ? TRUE : FALSE;
}

static inline u8 CRumble_getStatus(int port) {
    return lbl_8053A934[port];
}

/* Bit `index` of a rumble pattern, most significant bit first */
static inline bool getNumBit(u8* data, int index) {
    u8 bit = (0x80 >> (index & 7)) & data[index >> 3];
    return bit;
}
#pragma cplusplus reset

/* JUTGamePad::CRumble::triggerPatternedRumble */
static inline void triggerPatternedRumble(CRumble* self, u32 length) {
    if (self->mData != NULL && self->mFrameCount != 0) {
        self->mLength = length;
        self->mFrame = 0;
    }
}

typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ struct JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JKRDisposer {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ struct JKRHeap* mHeap;
    /* 0x08 */ JSUPtrLink mLink;
} JKRDisposer; // size 0x18

#pragma cplusplus on
struct JUTGamePadRecordBase;
#pragma cplusplus reset

typedef struct JUTGamePad {
    /* 0x00 */ JKRDisposer mDisposer;
    /* 0x18 */ CButton mButton;
    /* 0x48 */ CStick mMainStick;
    /* 0x58 */ CStick mSubStick;
    /* 0x68 */ CRumble mRumble;
    /* 0x7C */ s16 mPortNum;
    /* 0x7E */ u8 mErrorStatus;
    /* 0x80 */ JSUPtrLink mLink;
    /* 0x90 */ struct JUTGamePadRecordBase* mPadRecord;
    /* 0x94 */ struct JUTGamePadRecordBase* mPadReplay;
    /* 0x98 */ u8 mResetHeld; /* the reset buttons are being held since mResetTime */
    /* 0xA0 */ s64 mResetTime;
    /* 0xA8 */ u8 unk_0xA8;
} JUTGamePad; // size 0xB0

JKRDisposer* fn_8007E6F4(JKRDisposer* self);               /* JKRDisposer::JKRDisposer */
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object);   /* JSUPtrLink::JSUPtrLink */
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);        /* JSUPtrList::append */
void fn_8008D0D4(JUTGamePad* self);                        /* JUTGamePad::initList */
void fn_8008D148(JUTGamePad* self);                        /* JUTGamePad::clearForReset */
void fn_8008D538(JUTGamePad* self);                        /* JUTGamePad::update */
void fn_8008D910(CButton* self);                           /* JUTGamePad::CButton::clear */
void fn_8008DADC(CStick* self);                            /* JUTGamePad::CStick::clear */
void fn_8008DE64(CRumble* self, JUTGamePad* pad);          /* JUTGamePad::CRumble::clear */

extern u8 lbl_80499428[];       /* JUTFont's vtable */
extern u8 lbl_80499490[];       /* JUTGamePad's vtable */
extern JSUPtrList lbl_8052E8A0; /* JUTGamePad::mPadList */
extern u8 lbl_8053A920;         /* JUTGamePad::mListInitialized */
extern u8 lbl_8053A924[4];      /* JUTGamePad::mPadAssign */
extern u32 lbl_8053A92C;        /* JUTGamePad::sAnalogMode */

extern u32 lbl_80499480[4]; /* channel_mask */
extern u32 lbl_8053A928;    /* JUTGamePad::sSuppressPadReset */

typedef void (*LongPressCallback)(s32 port, struct JUTGamePadLongPress* longPress, void* arg);

typedef struct JUTGamePadLongPress {
    /* 0x00 */ JSUPtrLink mLink;
    /* 0x10 */ u8 mValid;
    /* 0x11 */ u8 unk_0x11;
    /* 0x14 */ u32 mPattern;
    /* 0x18 */ u32 mMaskPattern;
    /* 0x1C */ u32 mThreshold;
    /* 0x20 */ u8 mHeld[4];      /* the pattern is being held since mHoldStart */
    /* 0x28 */ s64 mHoldStart[4];
    /* 0x48 */ u8 unk_0x48[4];
    /* 0x4C */ LongPressCallback mCallback;
    /* 0x50 */ void* mCallbackArg;
} JUTGamePadLongPress; // size 0x54

BOOL fn_8004E4C0(u32 mask);                            /* PADRecalibrate */
JKRDisposer* fn_8007E75C(JKRDisposer* self, s16 flag); /* JKRDisposer::~JKRDisposer */
JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 flag);   /* JSUPtrLink::~JSUPtrLink */
void fn_80086F44(JSUPtrList* self);                    /* JSUPtrList::initiate */
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);    /* JSUPtrList::remove */
void fn_8004EADC(u32 spec);                            /* PADSetSpec */
void fn_8004F294(u32 mode);                            /* PADSetAnalogMode */
BOOL fn_8004E5D4(void);                                /* PADInit */

#pragma cplusplus on
struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

/* JUtility::TColor */
struct JUTColor : public GXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }

    void set(u32 color) { *(u32*)&r = color; }
};

class JUTFader {
public:
    enum EStatus {
        Status_Out,
        Status_In,
        Status_FadeIn,
        Status_FadeOut
    };

    /* 0x08 */ virtual ~JUTFader();
    /* 0x0C */ virtual void control();
    /* 0x10 */ virtual void setStatus(EStatus status, int timer);
    /* 0x14 */ virtual void draw();

    /* 0x04 */ s32 mStatus;
    /* 0x08 */ u16 mDuration;
    /* 0x0A */ u16 mTimer;
    /* 0x0C */ JUTColor mColor;
    /* 0x10 */ f32 mBox[4];
    /* 0x20 */ s32 mStatusTimer; /* frames until mNextStatus is applied */
    /* 0x24 */ s32 mNextStatus;
}; // size 0x28

class JUTFont {
public:
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void setGX();
    /* 0x10 */ virtual void setGX(const void* color1, const void* color2);
    /* 0x14 */ virtual f32 drawChar_scale(f32 x, f32 y, f32 width, f32 height, int chr, bool flag);
    /* 0x18 */ virtual int getLeading() const;
    /* 0x1C */ virtual int getAscent() const;
    /* 0x20 */ virtual int getDescent() const;
    /* 0x24 */ virtual int getHeight() const;
    /* 0x28 */ virtual int getWidth() const;
    /* 0x2C */ virtual void getWidthEntry(int chr, struct JUTFontWidth* width) const;
    /* 0x30 */ virtual int getCellWidth() const;
    /* 0x34 */ virtual int getCellHeight() const;
    /* 0x38 */ virtual int getFontType() const;
    /* 0x3C */ virtual void* getResFont() const;
    /* 0x40 */ virtual bool isLeadByte(int chr) const;

    /* 0x04 */ u8 mValid;
    /* 0x05 */ u8 mFixed;
    /* 0x08 */ s32 mFixedWidth;
    /* 0x0C */ JUTColor mColor1;
    /* 0x10 */ JUTColor mColor2;
    /* 0x14 */ JUTColor mColor3;
    /* 0x18 */ JUTColor mColor4;
}; // size 0x1C
#pragma cplusplus reset

typedef void (*ResetCallback)(s32 port, void* arg);

extern ResetCallback lbl_8053A93C; /* C3ButtonReset::sCallback */
extern void* lbl_8053A940;         /* C3ButtonReset::sCallbackArg */
extern u8 lbl_8053A950;            /* C3ButtonReset::sResetSwitchPushing */
extern u8 lbl_8053A951;            /* C3ButtonReset::sResetOccurred */
extern s32 lbl_8053A954;           /* C3ButtonReset::sResetOccurredPort */
extern const f32 lbl_8053B8A0;     /* 0.0f */

/* Dolphin SDK */
typedef struct PADStatus {
    /* 0x0 */ u16 button;
    /* 0x2 */ s8 stickX;
    /* 0x3 */ s8 stickY;
    /* 0x4 */ s8 substickX;
    /* 0x5 */ s8 substickY;
    /* 0x6 */ u8 triggerLeft;
    /* 0x7 */ u8 triggerRight;
    /* 0x8 */ u8 analogA;
    /* 0x9 */ u8 analogB;
    /* 0xA */ s8 err;
} PADStatus; // size 0xC

extern PADStatus lbl_8052EA28[4]; /* JUTGamePad::mPadStatus */
extern CButton lbl_8052EA58[4];   /* JUTGamePad::mPadButton */
extern f32 lbl_80539DA0;          /* JUTGamePad::CStick::sPressPoint */
extern f32 lbl_80539DA4;          /* JUTGamePad::CStick::sReleasePoint */
extern s64 lbl_8053A948;          /* C3ButtonReset::sThreshold */

void fn_8008E488(CButton* self, u32 mask, u32 delay, u32 rate); /* JUTGamePad::CButton::setRepeat */

/* JUTGamePad::EStickMode */
typedef enum EStickMode {
    STICK_MODE_0,
    STICK_MODE_1 /* keep the position inside the unit circle */
} EStickMode;

/* JUTGamePad::EWhichStick */
typedef enum EWhichStick {
    WHICH_MAIN_STICK,
    WHICH_SUB_STICK
} EWhichStick;

/* JUTGamePad::EClampMode */
typedef enum EClampMode {
    CLAMP_NONE,
    CLAMP_STICK,
    CLAMP_STICK_CIRCLE
} EClampMode;

extern CStick lbl_8052EB18[4];  /* JUTGamePad::mPadMStick */
extern CStick lbl_8052EB58[4];  /* JUTGamePad::mPadSStick */
extern EStickMode lbl_80539D98; /* JUTGamePad::sStickMode */
extern s32 lbl_80539D9C;        /* JUTGamePad::sClampMode */
extern u32 lbl_8053A930;        /* JUTGamePad::sRumbleSupported */

u32 fn_8004E724(PADStatus* status);  /* PADRead */
void fn_8004D918(PADStatus* status); /* PADClamp */
void fn_8004DA2C(PADStatus* status); /* PADClampCircle */
BOOL fn_8004E3B0(u32 mask);          /* PADReset */
void fn_8008D424(JUTGamePad* self);  /* JUTGamePad::assign */
void fn_8008D864(void);              /* JUTGamePad::checkResetSwitch */
void fn_8008D94C(CButton* self, const PADStatus* status, u32 stickButton); /* JUTGamePad::CButton::update */
/* JUTGamePad::CStick::update */
u32 fn_8008DAF8(CStick* self, s8 x, s8 y, EStickMode mode, EWhichStick which, u32 button);

#pragma cplusplus on
struct JUTGamePadRecordBase {
    /* 0x08 */ virtual ~JUTGamePadRecordBase();
    /* 0x0C */ virtual void read(PADStatus* status);
    /* 0x10 */ virtual void write(PADStatus* status);

    bool isActive() const { return mActive; }

    /* 0x04 */ bool mActive;
};

/* JSUListIterator<JUTGamePad>::getObject */
static inline JUTGamePad* getPadObject(JSUPtrLink* link) {
    return (JUTGamePad*)link->mObject;
}

/* JSUListIterator<JUTGamePadLongPress>::getObject */
static inline JUTGamePadLongPress* getLongPressObject(JSUPtrLink* link) {
    return (JUTGamePadLongPress*)link->mObject;
}
#pragma cplusplus reset

extern JSUPtrList lbl_8052EB98; /* JUTGamePadLongPress::sPatternList */
extern u32 lbl_80539DA8;        /* C3ButtonReset::sResetPattern */
extern u32 lbl_80539DAC;        /* C3ButtonReset::sResetMaskPattern */

s64 OSGetTime(void);
void fn_8008DFA0(CRumble* self, s16 port);                               /* JUTGamePad::CRumble::update */
void fn_8008E530(JUTGamePadLongPress* self, s32 port, u32 holdTime);     /* JUTGamePadLongPress::checkCallback */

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

#pragma cplusplus on
/* JUTFader::control */
extern "C" void fn_8008CB40(JUTFader* self) {
    if (self->mStatusTimer >= 0 && self->mStatusTimer-- == 0) {
        self->mStatus = self->mNextStatus;
    }
    if (self->mStatus == JUTFader::Status_In) {
        return;
    }
    switch (self->mStatus) {
        case JUTFader::Status_Out:
            self->mColor.a = 0xFF;
            break;
        case JUTFader::Status_FadeIn:
            self->mColor.a = 0xFF - (++self->mTimer * 0xFF) / self->mDuration;
            if (self->mTimer >= self->mDuration) {
                self->mStatus = JUTFader::Status_In;
            }
            break;
        case JUTFader::Status_FadeOut:
            self->mColor.a = (++self->mTimer * 0xFF) / self->mDuration;
            if (self->mTimer >= self->mDuration) {
                self->mStatus = JUTFader::Status_Out;
            }
            break;
    }
    self->draw();
}

/* JUTFont::JUTFont */
extern "C" JUTFont* fn_8008CC40(JUTFont* self) {
    *(void**)self = lbl_80499428;
    self->mColor1.set(0xFFFFFFFF);
    self->mColor2.set(0xFFFFFFFF);
    self->mColor3.set(0xFFFFFFFF);
    self->mColor4.set(0xFFFFFFFF);
    self->mValid = false;
    return self;
}

extern "C" void fn_8008CCB8(JUTFont* self, JUTColor color); /* JUTFont::setCharColor */
extern "C" void fn_8008CC6C(JUTFont* self) {
    fn_8008CCB8(self, JUTColor(0xFFFFFFFF));
    self->mFixed = false;
    self->mFixedWidth = 0;
    self->mValid = false;
}

/* JUTFont::setCharColor */
extern "C" void fn_8008CCB8(JUTFont* __restrict self, JUTColor color) {
    self->mColor1 = color;
    self->mColor2 = color;
    self->mColor3 = color;
    self->mColor4 = color;
}

/* JUTFont::setGradColor */
extern "C" void fn_8008CD0C(JUTFont* __restrict self, JUTColor color1, JUTColor color2) {
    self->mColor1 = color1;
    self->mColor2 = color1;
    self->mColor3 = color2;
    self->mColor4 = color2;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" f32 fn_8008CD70(JUTFont* self, f32 x, f32 y, f32 width, f32 height, const char* string, u32 length,
                           bool flag) {
    f32 startX = x;

    for (; length > 0; length--, string++) {
        u8 c = *string;
        int chr = c;
        if (self->isLeadByte(c)) {
            string++;
            chr <<= 8;
            chr |= *(u8*)string;
            length--;
        }
        x += self->drawChar_scale(x, y, width, height, chr, flag);
        flag = true;
    }
    return x - startX;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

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

#pragma cplusplus on
/* JUTFont::setGX(JUTColor, JUTColor) */
extern "C" void fn_8008CED0(JUTFont* self, const void* color1, const void* color2) {
    self->setGX();
}

/* JUTFont::getCellWidth */
extern "C" int fn_8008CEFC(const JUTFont* self) {
    return self->getWidth();
}

/* JUTFont::getCellHeight */
extern "C" int fn_8008CF28(const JUTFont* self) {
    return self->getHeight();
}
#pragma cplusplus reset

/* JUTGamePad::JUTGamePad */
JUTGamePad* fn_8008CF54(JUTGamePad* self, s32 port) {
    fn_8007E6F4(&self->mDisposer);
    self->mDisposer.vtbl = lbl_80499490;
    fn_8008D910(&self->mButton);
    fn_8008DADC(&self->mMainStick);
    fn_8008DADC(&self->mSubStick);
    fn_8008DE64(&self->mRumble, self);
    fn_80086E2C(&self->mLink, self);
    self->mResetHeld = FALSE;
    self->mPortNum = port;
    if (self->mPortNum >= 0) {
        lbl_8053A924[port]++;
    }
    fn_8008D0D4(self);
    fn_80086F58(&lbl_8052E8A0, &self->mLink);
    fn_8008D538(self);
    self->mPadRecord = NULL;
    self->mPadReplay = NULL;
    fn_8008D148(self);
    return self;
}

JUTGamePad* dtor_8008D028(JUTGamePad* self, s16 flag) {
    if (self != NULL) {
        self->mDisposer.vtbl = lbl_80499490;
        if (self->mPortNum >= 0) {
            lbl_8053A924[self->mPortNum]--;
            self->mPortNum = -1;
        }
        fn_80087298(&lbl_8052E8A0, &self->mLink);
        if (&self->mLink != NULL) {
            fn_80086E44(&self->mLink, 0);
        }
        fn_8007E75C(&self->mDisposer, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8008D0D4(JUTGamePad* self) {
    if (!lbl_8053A920) {
        fn_80086F44(&lbl_8052E8A0);
        lbl_8053A920 = TRUE;
    }
}

BOOL fn_8008D110(void) {
    fn_8004EADC(5);
    lbl_8053A92C = 3;
    fn_8004F294(3);
    return fn_8004E5D4();
}

JKRDisposer* fn_8007E75C(JKRDisposer* self, s16 flag);   /* JKRDisposer::~JKRDisposer */
JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 flag);     /* JSUPtrLink::~JSUPtrLink */
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);      /* JSUPtrList::remove */
void fn_80086F44(JSUPtrList* self); /* JSUPtrList::initiate */
extern u8 lbl_8053A920;             /* JUTGamePad::mListInitialized */
void fn_8004EADC(u32 spec);  /* PADSetSpec */
void fn_8004F294(u32 mode);  /* PADSetAnalogMode */
BOOL fn_8004E5D4(void);      /* PADInit */
extern u32 lbl_8053A92C;     /* JUTGamePad::sAnalogMode */
void fn_8008D148(JUTGamePad* self) {
    self->mResetHeld = FALSE;
    self->unk_0xA8 = 1;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" u32 fn_8008D15C(void) {
    lbl_8053A930 = fn_8004E724(lbl_8052EA28);

    switch (lbl_80539D9C) {
        case CLAMP_STICK:
            fn_8004D918(lbl_8052EA28);
            break;
        case CLAMP_STICK_CIRCLE:
            fn_8004DA2C(lbl_8052EA28);
            break;
    }

    u32 resetMask = 0;
    u32 portMask;
    u32 stick;
    for (int i = 0; i < 4; i++) {
        portMask = 0x80000000 >> i;

        if (lbl_8052EA28[i].err == 0) {
            stick = fn_8008DAF8(&lbl_8052EB18[i], lbl_8052EA28[i].stickX, lbl_8052EA28[i].stickY, lbl_80539D98,
                                WHICH_MAIN_STICK, lbl_8052EA58[i].mButton) << 24;
            stick |= fn_8008DAF8(&lbl_8052EB58[i], lbl_8052EA28[i].substickX, lbl_8052EA28[i].substickY, lbl_80539D98,
                                 WHICH_SUB_STICK, lbl_8052EA58[i].mButton) << 16;
            fn_8008D94C(&lbl_8052EA58[i], &lbl_8052EA28[i], stick);
        } else if (lbl_8052EA28[i].err == -1) {
            fn_8008DAF8(&lbl_8052EB18[i], 0, 0, lbl_80539D98, WHICH_MAIN_STICK, 0);
            fn_8008DAF8(&lbl_8052EB58[i], 0, 0, lbl_80539D98, WHICH_SUB_STICK, 0);
            fn_8008D94C(&lbl_8052EA58[i], 0, 0);
            if (!(lbl_8053A928 & portMask)) {
                resetMask |= portMask;
            }
        } else {
            lbl_8052EA58[i].mTrigger = 0;
            lbl_8052EA58[i].mRelease = 0;
            lbl_8052EA58[i].mRepeat = 0;
        }
    }

    for (JSUPtrLink* link = lbl_8052E8A0.mHead; link != NULL; link = link->mNext) {
        if (getPadObject(link)->mPadReplay != NULL && getPadObject(link)->mPadReplay->isActive()) {
            PADStatus status;
            getPadObject(link)->mPadReplay->read(&status);

            u32 stick = fn_8008DAF8(&getPadObject(link)->mMainStick, status.stickX, status.stickY, lbl_80539D98,
                                    WHICH_MAIN_STICK, getPadObject(link)->mButton.mButton) << 24;
            stick |= fn_8008DAF8(&getPadObject(link)->mSubStick, status.substickX, status.substickY, lbl_80539D98,
                                 WHICH_SUB_STICK, getPadObject(link)->mButton.mButton) << 16;
            fn_8008D94C(&getPadObject(link)->mButton, &status, stick);
        } else {
            if (getPadObject(link)->mPortNum == -1) {
                fn_8008D424(getPadObject(link));
            }
            fn_8008D538(getPadObject(link));
        }

        if (getPadObject(link)->mPadRecord != NULL && getPadObject(link)->mPadRecord->isActive()) {
            s16 port = getPadObject(link)->mPortNum;
            if (port >= 0 && lbl_8052EA28[port].err == 0) {
                getPadObject(link)->mPadRecord->write(&lbl_8052EA28[port]);
            }
        }
    }

    if (resetMask != 0) {
        fn_8004E3B0(resetMask);
    }
    fn_8008D864();
    return lbl_8053A930;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_8008D424(JUTGamePad* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_8052EA28[i].err == 0 && lbl_8053A924[i] == 0) {
            self->mPortNum = i;
            lbl_8053A924[i] = 1;
            fn_8008E488(&lbl_8052EA58[i], self->mButton.mRepeatMask, self->mButton.mRepeatDelay, self->mButton.mRepeatRate);
            fn_8008DE64(&self->mRumble, self);
            break;
        }
    }
}

void fn_8008D4CC(JUTGamePad* self, s64 holdTime) {
    if (holdTime >= lbl_8053A948) {
        lbl_8053A951 = TRUE;
        lbl_8053A954 = self->mPortNum;
        if (lbl_8053A93C != NULL) {
            lbl_8053A93C(self->mPortNum, lbl_8053A940);
        }
    }
}

#pragma cplusplus on
extern "C" void fn_8008D538(JUTGamePad* self) {
    if (self->mPortNum != -1) {
        if (self->mPortNum >= 0 && self->mPortNum < 4) {
            self->mButton = lbl_8052EA58[self->mPortNum];
            self->mMainStick = lbl_8052EB18[self->mPortNum];
            self->mSubStick = lbl_8052EB58[self->mPortNum];
            self->mErrorStatus = lbl_8052EA28[self->mPortNum].err;
        }

        if (!self->unk_0xA8 || lbl_80539DA8 != (self->mButton.mButton & lbl_80539DAC)) {
            self->mResetHeld = FALSE;
        } else if (!lbl_8053A951) {
            if (self->mResetHeld == TRUE) {
                fn_8008D4CC(self, OSGetTime() - self->mResetTime);
            } else {
                self->mResetHeld = TRUE;
                self->mResetTime = OSGetTime();
            }
        }

        for (JSUPtrLink* link = lbl_8052EB98.mHead; link != NULL; link = link->mNext) {
            if (getLongPressObject(link)->mValid && self->mPortNum >= 0 && self->mPortNum < 4) {
                if ((self->mButton.mButton & getLongPressObject(link)->mMaskPattern) ==
                    getLongPressObject(link)->mPattern) {
                    if (getLongPressObject(link)->mHeld[self->mPortNum] == TRUE) {
                        s64 holdTime = OSGetTime() - getLongPressObject(link)->mHoldStart[self->mPortNum];
                        fn_8008E530(getLongPressObject(link), self->mPortNum, holdTime);
                    } else {
                        getLongPressObject(link)->mHeld[self->mPortNum] = TRUE;
                        getLongPressObject(link)->mHoldStart[self->mPortNum] = OSGetTime();
                    }
                } else {
                    getLongPressObject(link)->mHeld[self->mPortNum] = FALSE;
                }
            }
        }

        if (self->mPortNum >= 0 && self->mPortNum < 4) {
            fn_8008DFA0(&self->mRumble, self->mPortNum);
        }
    }
}
#pragma cplusplus reset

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

void fn_8008D94C(CButton* self, const PADStatus* status, u32 stickButton) {
    u32 button = stickButton | (status != NULL ? status->button : 0);

    self->mRepeat = 0;
    if (self->mRepeatDelay != 0 && self->mRepeatMask != 0) {
        u32 repeatButton = button & self->mRepeatMask;

        self->mRepeat = 0;
        if (repeatButton == 0) {
            self->mRepeatCount = 0;
            self->mRepeatTimer = 0;
        } else if (self->mRepeatCount == repeatButton) {
            self->mRepeatTimer++;
            if (self->mRepeatTimer == self->mRepeatDelay ||
                (self->mRepeatTimer > self->mRepeatDelay &&
                 (self->mRepeatTimer - self->mRepeatDelay) % self->mRepeatRate == 0)) {
                self->mRepeat = repeatButton;
            }
        } else {
            self->mRepeat = repeatButton & (self->mRepeatCount ^ 0xFFFFFFFFLL);
            self->mRepeatCount = repeatButton;
            self->mRepeatTimer = 0;
        }
    }

    self->mTrigger = button & (button ^ self->mButton);
    self->mRelease = self->mButton & (button ^ self->mButton);
    self->mButton = button;
    self->mRepeat |= (self->mRepeatMask ^ 0xFFFFFFFFLL) & self->mTrigger;

    if (status != NULL) {
        self->mAnalogA = status->analogA;
        self->mAnalogB = status->analogB;
        self->mTriggerLeft = status->triggerLeft;
        self->mTriggerRight = status->triggerRight;
    } else {
        self->mAnalogA = 0;
        self->mAnalogB = 0;
        self->mTriggerLeft = 0;
        self->mTriggerRight = 0;
    }
    self->mAnalogL = (s32)self->mTriggerLeft / 150.0f;
    self->mAnalogR = (s32)self->mTriggerRight / 150.0f;
}

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

extern f32 lbl_80539D38[]; /* __float_nan */
extern s32 lbl_80539D9C;   /* JUTGamePad::sClampMode */

f64 fn_80070334(f64 y, f64 x); /* atan2 */

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
        case 0x7F800000:
            if (*(s32*)&x & 0x007FFFFF) {
                return FP_NAN;
            } else {
                return FP_INFINITE;
            }
            break;
        case 0:
            if (*(s32*)&x & 0x007FFFFF) {
                return FP_SUBNORMAL;
            } else {
                return FP_ZERO;
            }
            break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

static inline f32 atan2f(f32 y, f32 x) {
    return fn_80070334(y, x);
}

void fn_8008DADC(CStick* self) {
    self->mPosX = lbl_8053B8A0;
    self->mPosY = lbl_8053B8A0;
    self->mValue = lbl_8053B8A0;
    self->mAngle = 0;
}

u32 fn_8008DDB0(CStick* self, u32 button); /* JUTGamePad::CStick::getButton */
#pragma cplusplus on
extern "C" u32 fn_8008DAF8(CStick* self, s8 x, s8 y, EStickMode mode, EWhichStick which, u32 button) {
    s32 clamp;

    switch (lbl_80539D9C) {
        case 1:
            clamp = which == WHICH_MAIN_STICK ? 54 : 42;
            break;
        case 2:
            clamp = which == WHICH_MAIN_STICK ? 38 : 29;
            break;
        default:
            clamp = which == WHICH_MAIN_STICK ? 69 : 57;
            break;
    }

    self->unk_0xE = x;
    self->unk_0xF = y;
    self->mPosX = (f32)x / (f32)clamp;
    self->mPosY = (f32)y / (f32)clamp;
    self->mValue = sqrtf(self->mPosX * self->mPosX + self->mPosY * self->mPosY);

    if (self->mValue > 1.0f) {
        if (mode == STICK_MODE_1) {
            self->mPosX /= self->mValue;
            self->mPosY /= self->mValue;
        }
        self->mValue = 1.0f;
    }

    if (self->mValue > 0.0f) {
        if (self->mPosY == 0.0f) {
            if (self->mPosX > 0.0f) {
                self->mAngle = 0x4000;
            } else {
                self->mAngle = -0x4000;
            }
        } else {
            self->mAngle = 10430.379f * atan2f(self->mPosX, -self->mPosY);
        }
    }

    return fn_8008DDB0(self, button >> (which == WHICH_MAIN_STICK ? 24 : 16));
}
#pragma cplusplus reset
u32 fn_8008DDB0(CStick* self, u32 button) {
    button &= 0xF;

    if (-lbl_80539DA4 < self->mPosX && self->mPosX < lbl_80539DA4) {
        button &= ~0x3;
    } else if (self->mPosX <= -lbl_80539DA0) {
        button &= ~0x2;
        button |= 0x1;
    } else if (self->mPosX >= lbl_80539DA0) {
        button &= ~0x1;
        button |= 0x2;
    }

    if (-lbl_80539DA4 < self->mPosY && self->mPosY < lbl_80539DA4) {
        button &= ~0xC;
    } else if (self->mPosY <= -lbl_80539DA0) {
        button &= ~0x8;
        button |= 0x4;
    } else if (self->mPosY >= lbl_80539DA0) {
        button &= ~0x4;
        button |= 0x8;
    }

    return button;
}

void fn_8008DE64(CRumble* self, JUTGamePad* pad) {
    if (pad->mPortNum >= 0 && pad->mPortNum < 4) {
        lbl_8053A934[pad->mPortNum] = FALSE;
        fn_8008DF30(pad->mPortNum, TRUE);
    }
    self->mFrame = 0;
    self->mLength = 0;
    self->mData = NULL;
    self->mFrameCount = 0;
    self->unk_0x10 = 0;
    lbl_8053A938 = 0xF0000000;
}

void fn_8008DED8(s32 port) {
    if (lbl_8053A938 & lbl_80499470[port]) {
        fn_8004EA24(port, PAD_MOTOR_RUMBLE);
        lbl_8053A934[port] = TRUE;
    }
}

void fn_8008DF30(s32 port, u8 stopHard) {
    if (lbl_8053A938 & lbl_80499470[port]) {
        u8 command = stopHard ? PAD_MOTOR_STOP_HARD : PAD_MOTOR_STOP;

        fn_8004EA24(port, command);
        lbl_8053A934[port] = FALSE;
    }
}

#pragma cplusplus on
extern "C" void fn_8008DFA0(CRumble* self, s16 port) {
    if (!CRumble_isEnabled(lbl_80499470[port])) {
        self->mFrame = 0;
        self->mLength = 0;
        self->mData = 0;
        self->mFrameCount = 0;
        self->unk_0x10 = 0;
    }

    if (self->mLength == 0) {
        return;
    }

    if (self->mFrame >= self->mLength) {
        fn_8008DF30(port, TRUE);
        self->mLength = 0;
    } else if (self->mFrameCount == 0) {
        if (!CRumble_getStatus(port)) {
            fn_8008DED8(port);
        }
        return;
    } else {
        bool isOn = getNumBit(self->mData, self->mFrame % self->mFrameCount);
        bool isRumbling = CRumble_getStatus(port);

        if (isOn && !isRumbling) {
            fn_8008DED8(port);
        } else if (!isOn) {
            bool stopHard = false;

            if (self->unk_0x10 != 0) {
                stopHard = getNumBit(self->unk_0x10, self->mFrame % self->mFrameCount);
            }
            if (isRumbling) {
                fn_8008DF30(port, stopHard);
            } else if (stopHard) {
                fn_8008DF30(port, TRUE);
            }
        }
    }
    self->mFrame++;
}
#pragma cplusplus reset

void fn_8008E1FC(CRumble* self, u8* data, ERumble rumble, u32 length) {
    self->mFrameCount = (data[0] << 8) + data[1];
    self->mData = data + 2;

    switch (rumble) {
        case RUMBLE_ONCE:
            triggerPatternedRumble(self, self->mFrameCount);
            break;
        case RUMBLE_FOREVER:
            triggerPatternedRumble(self, -1);
            break;
        case RUMBLE_LENGTH:
            triggerPatternedRumble(self, length);
            break;
    }
}

#pragma cplusplus on
extern "C" void fn_8008E2B8(CRumble* self, s16 port) {
    self->mLength = 0;
    if (CRumble_isEnabled(lbl_80499470[port])) {
        fn_8004EA24(port, PAD_MOTOR_STOP_HARD);
        lbl_8053A934[port] = FALSE;
    }
}
#pragma cplusplus reset
JUTGamePad* fn_8008E328(s32 port) {
    JSUPtrLink* link;

    for (link = lbl_8052E8A0.mHead; link != NULL; link = link->mNext) {
        JUTGamePad* pad = link->mObject;
        if (port == pad->mPortNum) {
            return pad;
        }
    }
    return NULL;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8008E364(u32 mask) {
    for (int i = 0; i < 4; i++) {
        if (!(lbl_8053A938 & lbl_80499480[i])) {
            if (lbl_8053A934[i] && (lbl_8053A938 & lbl_80499470[i])) {
                fn_8004EA24(i, PAD_MOTOR_STOP);
                lbl_8053A934[i] = FALSE;
            }
            JUTGamePad* pad = fn_8008E328(i);
            if (pad != NULL) {
                fn_8008E2B8(&pad->mRumble, pad->mPortNum);
            }
        }
    }
    lbl_8053A938 = mask & 0xF0000000;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_8008E488(CButton* self, u32 mask, u32 delay, u32 rate) {
    self->mRepeatCount = 0;
    self->mRepeatTimer = 0;
    self->mRepeatMask = mask;
    self->mRepeatDelay = delay;
    self->mRepeatRate = rate;
}

#pragma cplusplus on
BOOL fn_8008E4A4(u32 mask) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u32 channelMask = lbl_80499480[i];
        if (lbl_8053A928 & channelMask) {
            mask &= channelMask ^ 0xFFFFFFFFLL;
        }
    }
    return fn_8004E4C0(mask) != 0;
}
#pragma cplusplus reset
void fn_8008E530(JUTGamePadLongPress* self, s32 port, u32 holdTime) {
    if (port >= 0 && holdTime >= self->mThreshold) {
        self->unk_0x11 = TRUE;
        self->unk_0x48[port] = TRUE;
        if (self->mCallback != NULL) {
            self->mCallback(port, self, self->mCallbackArg);
        }
    }
}

