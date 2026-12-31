/* Functions from 0x80033018 to 0x8003363C, found by decomp-toolkit. */
#include "common.h"

#define REGISTER_PARAM_MAX 14

/* JSystem's JASRegisterParam */
typedef struct JASRegisterParam {
    /* 0x00 */ u16 mRegisters[REGISTER_PARAM_MAX];
} JASRegisterParam; /* size: 0x1C */

/* JSystem's JASSeqReader */
typedef struct JASSeqReader {
    /* 0x00 */ u8* mBase;
    /* 0x04 */ u8* mCurPos;
    /* 0x08 */ u32 mStackDepth;
    /* 0x0C */ u8* mReturnAddr[8];
    /* 0x2C */ u16 mLoopTimer[8];
} JASSeqReader; /* size: 0x3C */

typedef struct JASTrack JASTrack;

/* JSystem's JASSeqParser */
#pragma cplusplus on
struct JASSeqParser {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual s32 parse(JASTrack* track);
};
#pragma cplusplus reset
typedef struct JASSeqParser JASSeqParser;

/* JSystem's JASSeqCtrl */
typedef struct JASSeqCtrl {
    /* 0x00 */ JASSeqReader mReader;
    /* 0x3C */ JASSeqParser* mParser;
    /* 0x40 */ s32 mWaitTimer;
    /* 0x44 */ u32 unk_0x44;
    /* 0x48 */ u32 unk_0x48;
    /* 0x4C */ u16 unk_0x4C;
    /* 0x4E */ u16 unk_0x4E;
    /* 0x50 */ u8 unk_0x50;
    /* 0x51 */ u8 unk_0x51;
    /* 0x54 */ u32 unk_0x54;
    /* 0x58 */ u32 unk_0x58;
} JASSeqCtrl; /* size: 0x5C */

extern JASSeqParser lbl_8053A380;

void fn_80035F4C(JASSeqReader* reader);
void fn_80035FA0(JASSeqReader* reader, void* base);
u8 fn_800374C8(JASTrack* track, u32 noteId);
void fn_800334D0(JASSeqCtrl* ctrl, u32 index);
void fn_8003353C(JASSeqCtrl* ctrl);
void fn_800335CC(JASSeqCtrl* ctrl);

static inline u32 JASSeqReader_get24(JASSeqReader* reader, s32 offset) {
    return *(u32*)(reader->mBase + offset - 1) & 0xFFFFFF;
}

static inline s32 JASSeqCtrl_findIntr(JASSeqCtrl* ctrl) {
    s32 i = 0;
    u32 pending = ctrl->unk_0x4E & ctrl->unk_0x4C;

    for (; pending != 0; pending >>= 1, i++) {
        if (pending & 1) {
            ctrl->unk_0x4C &= ~(1 << i);
            return i;
        }
    }
    return -1;
}

void fn_80033018(JASRegisterParam* param) {
    u32 i;

    for (i = 0; i < REGISTER_PARAM_MAX; i++) {
        param->mRegisters[i] = 0;
    }
}

void fn_80033058(JASRegisterParam* param) {
    u32 i;

    for (i = 0; i < REGISTER_PARAM_MAX; i++) {
        param->mRegisters[i] = 0;
    }
}

void fn_80033098(JASRegisterParam* param, s32 index, u32 value) {
    if (index < REGISTER_PARAM_MAX) {
        if (index <= 2) {
            param->mRegisters[index] = (u8)value;
        } else {
            param->mRegisters[index] = value;
        }
        return;
    }

    switch (index) {
    case 0x20:
        param->mRegisters[0] = (u8)(value >> 8);
        param->mRegisters[1] = (u8)value;
        break;
    case 0x21:
        param->mRegisters[4] = value >> 16;
        param->mRegisters[5] = value;
        break;
    case 0x22:
        param->mRegisters[4] &= 0xFF;
        param->mRegisters[4] |= (value & 0xFF) << 8;
        break;
    case 0x23:
        param->mRegisters[4] &= 0xFF00;
        param->mRegisters[4] |= value & 0xFF;
        break;
    case 0x24:
        param->mRegisters[5] &= 0xFF;
        param->mRegisters[5] |= (value & 0xFF) << 8;
        break;
    case 0x25:
        param->mRegisters[5] &= 0xFF00;
        param->mRegisters[5] |= value & 0xFF;
        break;
    case 0x26:
        param->mRegisters[6] = value >> 16;
        param->mRegisters[7] = value;
        break;
    case 0x27:
        param->mRegisters[8] = value >> 16;
        param->mRegisters[9] = value;
        break;
    case 0x28:
        param->mRegisters[10] = value >> 16;
        param->mRegisters[11] = value;
        break;
    case 0x29:
        param->mRegisters[12] = value >> 16;
        param->mRegisters[13] = value;
        break;
    }
}

u32 fn_800331CC(JASRegisterParam* param, s32 index) {
    u32 value;

    if (index < REGISTER_PARAM_MAX) {
        return param->mRegisters[index];
    }

    value = 0;
    switch (index) {
    case 0x20:
        value = ((param->mRegisters[0] & 0xFF) << 8) | (param->mRegisters[1] & 0xFF);
        break;
    case 0x21:
        value = param->mRegisters[4];
        value <<= 16;
        value |= param->mRegisters[5];
        break;
    case 0x22:
        value = (u8)(param->mRegisters[4] >> 8);
        break;
    case 0x23:
        value = (u8)param->mRegisters[4];
        break;
    case 0x24:
        value = (u8)(param->mRegisters[5] >> 8);
        break;
    case 0x25:
        value = (u8)param->mRegisters[5];
        break;
    case 0x26:
        value = param->mRegisters[6];
        value <<= 16;
        value |= param->mRegisters[7];
        break;
    case 0x27:
        value = param->mRegisters[8];
        value <<= 16;
        value |= param->mRegisters[9];
        break;
    case 0x28:
        value = param->mRegisters[10];
        value <<= 16;
        value |= param->mRegisters[11];
        break;
    case 0x29:
        value = param->mRegisters[10];
        value <<= 16;
        value |= param->mRegisters[11];
        break;
    }
    return value;
}

JASSeqCtrl* fn_800332D0(JASSeqCtrl* ctrl) {
    fn_80035F4C(&ctrl->mReader);
    ctrl->mParser = &lbl_8053A380;
    ctrl->mWaitTimer = 0;
    ctrl->unk_0x44 = 0;
    ctrl->unk_0x48 = 0;
    ctrl->unk_0x4C = 0;
    ctrl->unk_0x4E = 0;
    ctrl->unk_0x50 = 0;
    ctrl->unk_0x51 = 0;
    ctrl->unk_0x54 = 0;
    ctrl->unk_0x58 = 0;
    fn_80035F4C(&ctrl->mReader);
    return ctrl;
}

void fn_80033338(JASSeqCtrl* ctrl) {
    fn_80035F4C(&ctrl->mReader);
    ctrl->mParser = &lbl_8053A380;
    ctrl->mWaitTimer = 0;
    ctrl->unk_0x44 = 0;
    ctrl->unk_0x48 = 0;
    ctrl->unk_0x4C = 0;
    ctrl->unk_0x4E = 0;
    ctrl->unk_0x50 = 0;
    ctrl->unk_0x54 = 0;
    ctrl->unk_0x58 = 0;
    ctrl->unk_0x51 = 0;
}

void fn_80033394(JASSeqCtrl* ctrl, void* base, u32 offset) {
    fn_80035FA0(&ctrl->mReader, base);
    ctrl->mReader.mCurPos = ctrl->mReader.mBase + offset;
}

#pragma cplusplus on
extern "C" s32 fn_800333D8(JASSeqCtrl* ctrl, JASTrack* track) {
    if (ctrl->mReader.mBase == 0) {
        return 0;
    }
    fn_800334D0(ctrl, 6);
    fn_800335CC(ctrl);
    if (ctrl->unk_0x51 != 0) {
        if (!fn_800374C8(track, 0)) {
            return 0;
        }
        ctrl->unk_0x51 = 0;
    }
    if (ctrl->mWaitTimer > 0) {
        ctrl->mWaitTimer--;
    }
    fn_8003353C(ctrl);
    while ((ctrl->mWaitTimer == 0 || ctrl->unk_0x44 != 0) && ctrl->unk_0x51 == 0) {
        if (ctrl->mParser->parse(track) < 0) {
            return -1;
        }
    }
    return 0;
}
#pragma cplusplus reset
void fn_800334D0(JASSeqCtrl* ctrl, u32 index) {
    if (ctrl->unk_0x4E & (1 << index)) {
        ctrl->unk_0x4C |= 1 << index;
    }
}

void fn_800334F4(JASSeqCtrl* ctrl, u32 mask) {
    ctrl->unk_0x4E |= mask;
}

void fn_80033504(JASSeqCtrl* ctrl, u32 mask) {
    ctrl->unk_0x4E &= ~mask;
}

BOOL fn_80033514(JASSeqCtrl* ctrl) {
    if (ctrl->unk_0x44 == 0) {
        return FALSE;
    }
    ctrl->mReader.mCurPos = (u8*)ctrl->unk_0x44;
    ctrl->unk_0x44 = 0;
    return TRUE;
}

void fn_8003353C(JASSeqCtrl* ctrl) {
    s32 index;
    u32 offset;

    if (ctrl->unk_0x44 != 0) {
        return;
    }
    index = JASSeqCtrl_findIntr(ctrl);
    if (index < 0) {
        return;
    }
    offset = ctrl->unk_0x48;
    offset += index * 3;
    offset = JASSeqReader_get24(&ctrl->mReader, offset);
    ctrl->unk_0x44 = (u32)ctrl->mReader.mCurPos;
    ctrl->mReader.mCurPos = ctrl->mReader.mBase + offset;
}

void fn_800335CC(JASSeqCtrl* ctrl) {
    if (ctrl->unk_0x54 == 0) {
        return;
    }
    ctrl->unk_0x54--;
    if (ctrl->unk_0x54 != 0) {
        return;
    }
    if (ctrl->unk_0x4E & 0x20) {
        ctrl->unk_0x4C |= 0x20;
    }
    if (ctrl->unk_0x50 != 0) {
        ctrl->unk_0x50--;
        if (ctrl->unk_0x50 != 0) {
            ctrl->unk_0x54 = ctrl->unk_0x58;
        }
    } else {
        ctrl->unk_0x54 = ctrl->unk_0x58;
    }
}

