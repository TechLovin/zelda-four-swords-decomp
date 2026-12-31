// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct JSUPtrLink JSUPtrLink;

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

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
} CButton; // size 0x30

/* JUTGamePad::CStick */
typedef struct CStick {
    /* 0x0 */ f32 mPosX;
    /* 0x4 */ f32 mPosY;
    /* 0x8 */ f32 mValue;
    /* 0xC */ s16 mAngle;
    /* 0xE */ u8 unk_0xE;
    /* 0xF */ u8 unk_0xF;
} CStick; // size 0x10

#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern JSUPtrList* fn_80086EA4(JSUPtrList* self, u8 shouldInitiate);         /* JSUPtrList::JSUPtrList */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
extern void* fn_8008E6A4(void* self, s16 flag);
extern void fn_8008E6F8(CStick* self);  /* JUTGamePad::CStick::CStick */
extern void fn_8008E714(CButton* self); /* JUTGamePad::CButton::CButton */
extern void* fn_8008E750(void* self, s16 flag);

extern DestructorChain lbl_804BA498;
extern DestructorChain lbl_804BA4A4;
extern JSUPtrList lbl_8052E8A0; /* JUTGamePad::mPadList */
extern CButton lbl_8052EA58[4]; /* JUTGamePad::mPadButton */
extern CStick lbl_8052EB18[4];  /* JUTGamePad::mPadMStick */
extern CStick lbl_8052EB58[4];  /* JUTGamePad::mPadSStick */
extern JSUPtrList lbl_8052EB98; /* JUTGamePadLongPress::sPatternList */
extern s64 lbl_8053A948;        /* C3ButtonReset::sThreshold */

void fn_8008E594(void) {
    fn_80086EA4(&lbl_8052E8A0, FALSE);
    __register_global_object(&lbl_8052E8A0, fn_8008E750, &lbl_804BA498);
    fn_80066FFC(lbl_8052EA58, fn_8008E714, NULL, sizeof(CButton), 4);
    fn_80066FFC(lbl_8052EB18, fn_8008E6F8, NULL, sizeof(CStick), 4);
    fn_80066FFC(lbl_8052EB58, fn_8008E6F8, NULL, sizeof(CStick), 4);
    lbl_8053A948 = (s64)(OS_TIMER_CLOCK / 60) * 30;
    fn_80086EA4(&lbl_8052EB98, FALSE);
    __register_global_object(&lbl_8052EB98, fn_8008E6A4, &lbl_804BA4A4);
}
__declspec(section ".ctors") extern void (*const fn_8008E594_reference)(void) = fn_8008E594;
