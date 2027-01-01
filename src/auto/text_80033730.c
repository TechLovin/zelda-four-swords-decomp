/* Functions from 0x80033730 to 0x800355BC, found by decomp-toolkit. */
#include "common.h"

extern void fn_8003872C(void* obj, u16 value);
extern void fn_80037FC8(void* obj, s16* values);
extern void fn_80038028(void* obj, const s16* values);
extern void* fn_80036CA8(void* track, u32 index);
extern void fn_800367D8(void* track, u32 base, u32 offset);
extern void fn_8003688C(void* track);
extern void fn_80036BD4(void* track, u32 index);
extern u8 fn_800360E8(void* obj);

/* JSystem's JASTrackPort */
typedef struct JASTrackPort {
    /* 0x00 */ u16 unk_0x00;
    /* 0x02 */ u16 unk_0x02;
    /* 0x04 */ u16 mValues[16];
} JASTrackPort; /* size: 0x24 */

/* JSystem's JASSeqReader */
typedef struct JASSeqReader {
    /* 0x00 */ u8* mBase;
    /* 0x04 */ u8* mCurPos;
    /* 0x08 */ u32 mStackDepth;
    /* 0x0C */ u8* mReturnAddr[8];
    /* 0x2C */ u16 mLoopTimer[8];
} JASSeqReader; /* size: 0x3C */

static inline u32 JASSeqReader_get24(JASSeqReader* reader, s32 offset) {
    return *(u32*)(reader->mBase + offset - 1) & 0xFFFFFF;
}

extern u32 fn_800331CC(u16* registers, s32 index);
extern u32 fn_80067334(f64 value); /* __cvt_fp2unsigned */

static inline u8 JASSeqReader_readByte(JASSeqReader* reader) {
    return *reader->mCurPos++;
}

typedef struct JASTrack JASTrack;

/* JSystem's JASSeqParser */
#pragma cplusplus on
struct JASSeqParser {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual s32 parse(JASTrack* track);
    /* 0x10 */ virtual void unkVirtual_0x10(JASTrack* track, u32 arg1, u32 arg2, u32 arg3);
    /* 0x14 */ virtual void unkVirtual_0x14(JASTrack* track, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
    /* 0x18 */ virtual void unkVirtual_0x18(JASTrack* track, u32 arg1);
    /* 0x1C */ virtual s32 execCommand(JASTrack* track, s32 (JASSeqParser::*command)(JASTrack* track, u32* args),
                                       u32 argCount, u32* args);
};
#pragma cplusplus reset
typedef struct JASSeqParser JASSeqParser;

extern s32 fn_8003607C(JASSeqReader* reader); /* JASSeqReader::loopEnd */

/* JSystem's JASTrack */
typedef struct JASTrack {
    /* 0x000 */ JASSeqReader mReader;
    /* 0x03C */ JASSeqParser* mParser;
    /* 0x040 */ s32 unk_0x040;
    /* 0x044 */ u32 unk_0x044; /* return position of the running interrupt, 0: none */
    /* 0x048 */ u32 unk_0x048; /* offset of the interrupt table */
    /* 0x04C */ u8 unk_0x04C[4];
    /* 0x050 */ u8 unk_0x050; /* timer interrupt: repeat count */
    /* 0x051 */ u8 unk_0x051;
    /* 0x054 */ u32 unk_0x054; /* timer interrupt: time left */
    /* 0x058 */ u32 unk_0x058; /* timer interrupt: period */
    /* 0x05C */ JASTrackPort mPort;
    /* 0x080 */ u16 mRegisters[0x56]; /* register block written by fn_80033098; real length unknown */
    /* 0x12C */ struct JASTrack* mParent;
    /* 0x130 */ struct JASTrack* mChildren[16];
    /* 0x170 */ u8 unk_0x170[0x70];
    /* 0x1E0 */ f32 mVibDepth;
    /* 0x1E4 */ f32 mVibPitch;
    /* 0x1E8 */ f32 mTremDepth;
    /* 0x1EC */ f32 mTremPitch;
    /* 0x1F0 */ u16 mVibDelay;
    /* 0x1F2 */ u16 mTremDelay;
    /* 0x1F4 */ u8 unk_0x1F4[0x24];
    /* 0x218 */ f32 unk_0x218; /* scales the pan */
    /* 0x21C */ f32 mTempoRate;
    /* 0x220 */ u32 mSkipSamples;
    /* 0x224 */ u16 mDirectRelease;
    /* 0x226 */ u16 mTempo;
    /* 0x228 */ u16 mTimebase;
    /* 0x22A */ s8 unk_0x22A; /* transpose */
    /* 0x22B */ u8 unk_0x22B;
    /* 0x22C */ u16 unk_0x22C;
    /* 0x22E */ u16 unk_0x22E;
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 mNoteOnPrio;
    /* 0x232 */ u8 mReleasePrio;
    /* 0x233 */ u8 mGateRate;
    /* 0x234 */ u8 unk_0x234[0xC];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0xC];
} JASTrack; /* size: 0x250 */

static inline JASTrack* JASTrack_getChild(JASTrack* track, int index) {
    return track->mChildren[index];
}

/* counter of the innermost loop */
static inline u16 JASTrack_getLoopCount(JASTrack* track) {
    if (track->mReader.mStackDepth == 0) {
        return 0;
    }
    return track->mReader.mLoopTimer[track->mReader.mStackDepth - 1];
}

extern void fn_8003875C(JASTrack* track, u16 timebase);

extern u8 fn_80039A44(JASTrackPort* port, u32 index);
extern void fn_80033098(u16* registers, s32 index, u32 value);
extern void fn_800380C4(JASTrack* track, u32 index, u16 value);
extern u16 fn_80038128(JASTrack* track, u32 index);
extern u16 fn_8003807C(JASTrack* track, u32 index);
extern void fn_800380A0(JASTrack* track, u32 index, u16 value);
extern void fn_800380C4(JASTrack* track, u32 index, u16 value);
extern void fn_80037060(JASTrack* track, u8 value);
extern void fn_80037F54(JASTrack* track, u32 index, u8* data);
extern void fn_80033778(void* unused, JASTrack* track, u32 index, u32 value);
extern s32 fn_80033984(void* unused, JASTrack* track, u32 index);
extern s32 fn_8003611C(JASTrack* track);
extern BOOL fn_80033514(JASTrack* track);

typedef u16 (*JASTrackCallback)(JASTrack* track, u16 value);
extern JASTrackCallback lbl_8053A388;
extern const s16 lbl_8045C6B8[128][4];
extern void fn_80037050(JASTrack* track, u32 index, u32 value);
extern void fn_80037F70(JASTrack* track, s16 attack, s16 decay, s16 decay2, s16 sustain, u16 release);

extern void fn_80037214(JASTrack* track, u32 note, u32 velocity, f32 gate, u32 flags);
extern BOOL fn_8003709C(JASTrack* track, u32 index, u32 note, u32 velocity);
extern BOOL fn_8003744C(JASTrack* track, u32 index, u16 release);

/* flag byte of a gated note */
typedef struct JASNoteFlags {
    u8 unk_0x00_0 : 1; /* 0x80 */
    u8 unk_0x00_1 : 1; /* 0x40 */
    u8 unk_0x00_2 : 6;
} JASNoteFlags;

#pragma cplusplus on
typedef s32 (JASSeqParser::*JASSeqCommand)(JASTrack* track, u32* args);
#pragma cplusplus reset

/* Same struct as in text_80030828.c */
typedef struct Random {
    /* 0x0 */ u32 mSeed;
} Random;

extern void fn_80093338(Random* self, u32 seed);
extern s8 lbl_8053A38C;     // lbl_8053A390 is initialised
extern Random lbl_8053A390;

static inline u32 Random_next(Random* self) {
    return self->mSeed = self->mSeed * 0x19660D + 0x3C6EF35F;
}

extern u8 lbl_80493624[];
void dtor_80084580(void* ptr);
void* fn_80033730(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80493624;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80033778(void* unused, JASTrack* track, u32 index, u32 value) {
    fn_80033098(track->mRegisters, 3, value);
    if (index < 0x40) {
        fn_80033098(track->mRegisters, index, value);
        return;
    }

    switch (index) {
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
        track->mPort.mValues[index - 0x40] = value;
        break;
    case 0x62:
        fn_8003875C(track, value);
        break;
    case 0x63:
        track->unk_0x22A = value;
        break;
    case 0x64:
        track->unk_0x230 = value;
        break;
    case 0x65:
        track->mGateRate = value;
        break;
    case 0x66:
        track->mSkipSamples = value;
        break;
    case 0x67:
        track->unk_0x22C = (u8)value;
        break;
    case 0x68:
        track->unk_0x22E = (u8)value;
        break;
    case 0x69:
        track->unk_0x218 = value / 32767.0f;
        break;
    case 0x6A:
        track->mReleasePrio = (value >> 8) & 0xFF;
        track->mNoteOnPrio = value;
        break;
    case 0x6B:
        track->mNoteOnPrio = value;
        break;
    case 0x6C:
        track->mReleasePrio = value;
        break;
    case 0x6D:
        track->mDirectRelease = value;
        break;
    case 0x6E:
        track->mVibDepth = value / 1524.0f;
        break;
    case 0x6F:
        track->mVibDepth = value / 12192.0f;
        break;
    case 0x70:
        track->mTremDepth = value / 256.0f;
        break;
    case 0x71:
        track->mVibPitch = value / 64.0f;
        break;
    case 0x72:
        track->mTremPitch = value / 64.0f;
        break;
    case 0x73:
        track->mVibDelay = value;
        break;
    case 0x74:
        track->mTremDelay = value;
        break;
    }
}

s32 fn_80033984(void* unused, JASTrack* track, u32 index) {
    u32 value;

    if (index < 0x40) {
        return fn_800331CC(track->mRegisters, index);
    }

    value = 0;
    switch (index) {
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
        value = track->mPort.mValues[index - 0x40];
        break;
    case 0x60: {
        JASTrack* child;
        u16 mask = 1;
        int i;

        for (i = 0; i < 16; i++) {
            child = JASTrack_getChild(track, i);
            if (child != NULL && child->unk_0x240 == 1) {
                value |= mask;
            }
            mask <<= 1;
        }
        break;
    }
    case 0x61:
        value = JASTrack_getLoopCount(track);
        break;
    case 0x62:
        value = track->mTimebase;
        break;
    case 0x63:
        value = track->unk_0x22A;
        break;
    case 0x64:
        value = track->unk_0x230;
        break;
    case 0x65:
        value = track->mGateRate;
        break;
    case 0x66:
        value = track->mSkipSamples;
        break;
    case 0x67:
        value = track->unk_0x22C;
        break;
    case 0x68:
        value = track->unk_0x22E;
        break;
    case 0x69:
        value = fn_80067334(32767.0f * track->unk_0x218);
        break;
    case 0x6A:
        value = track->mReleasePrio | track->mNoteOnPrio;
        break;
    case 0x6B:
        value = track->mNoteOnPrio;
        break;
    case 0x6C:
        value = track->mReleasePrio;
        break;
    case 0x6D:
        value = track->mDirectRelease;
        break;
    case 0x6E:
        value = fn_80067334(1524.0f * track->mVibDepth);
        break;
    case 0x6F:
        value = fn_80067334(12192.0f * track->mVibDepth);
        break;
    case 0x70:
        value = fn_80067334(256.0f * track->mTremDepth);
        break;
    case 0x71:
        value = fn_80067334(64.0f * track->mVibPitch);
        break;
    case 0x72:
        value = fn_80067334(64.0f * track->mTremPitch);
        break;
    case 0x73:
        value = track->mVibDelay;
        break;
    case 0x74:
        value = track->mTremDelay;
        break;
    }
    return value;
}

/* JASSeqParser::conditionCheck: tests register 3 for the conditional commands */
#pragma cplusplus on
static inline bool JASSeqParser_conditionCheck(void* self, JASTrack* track, s32 condition) {
    u16 value = fn_80033984(self, track, 3);

    switch (condition) {
        case 0:
            return true;
        case 1:
            return value == 0;
        case 2:
            return value != 0;
        case 3:
            return value == 1;
        case 4:
            return value >= 0x8000;
        case 5:
            return value < 0x8000;
    }
    return false;
}
#pragma cplusplus reset

s32 fn_80033BAC(s32 unused, u32* obj, u32* args) {
    u32 offset = args[1];
    void* child = fn_80036CA8(obj, args[0]);

    if (child == NULL) {
        return 0;
    }
    fn_800367D8(child, obj[0], offset);
    fn_8003688C(child);
    return 0;
}

s32 fn_80033C1C(s32 unused, void* obj, u32* args) {
    fn_80036BD4(obj, args[0]);
    return 0;
}

extern void fn_80035FF8(void* track, u32 index);
s32 fn_80033C48(s32 unused, void* obj, u32* args) {
    fn_80035FF8(obj, args[0]);
    return 0;
}

#pragma cplusplus on
extern "C" s32 fn_80033C74(void* self, JASTrack* track, u32* args) {
    if (JASSeqParser_conditionCheck(self, track, args[0])) {
        fn_80035FF8(track, args[1]);
    }
    return 0;
}
#pragma cplusplus reset
s32 fn_80033D80(s32 unused, void* obj) {
    return fn_800360E8(obj) ? 0 : 0;
}

s32 fn_80033DBC(void* self, JASTrack* track, u32* args) {
    if (JASSeqParser_conditionCheck(self, track, args[0])) {
        if (!fn_800360E8(track)) {
            return 0;
        }
    }
    return 0;
}

s32 fn_80033EC8(s32 unused, s32* obj, s32* args) {
    obj[1] = obj[0] + args[0];
    return 0;
}

s32 fn_80033EE0(void* self, JASTrack* track, u32* args) {
    if (JASSeqParser_conditionCheck(self, track, args[0])) {
        track->mReader.mCurPos = track->mReader.mBase + args[1];
    }
    return 0;
}

s32 fn_80033FF0(void* unused, JASTrack* track, u32* args) {
    u32 offset = args[0];

    offset += offset * 2;
    track->mReader.mCurPos = track->mReader.mBase + JASSeqReader_get24(&track->mReader, args[1] + offset);
    return 0;
}

s32 fn_80034024(void* unused, JASTrack* track, u32* args) {
    u32 offset = args[0];

    offset += offset * 2;
    fn_80035FF8(track, JASSeqReader_get24(&track->mReader, args[1] + offset));
    return 0;
}

extern void fn_80036038(void* track, u32 index);
s32 fn_80034070(s32 unused, void* obj, u32* args) {
    fn_80036038(obj, args[0]);
    return 0;
}

s32 fn_8003409C(void* unused, JASTrack* track) {
    fn_8003607C(&track->mReader);
    return 0;
}

#pragma cplusplus on
extern "C" s32 fn_800340C4(JASSeqParser* self, JASTrack* track, u32* args) {
    self->unkVirtual_0x14(track, args[1], args[2], args[3], args[0]);
    return 0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_80034108(JASSeqParser* self, JASTrack* track, u32* args) {
    self->unkVirtual_0x10(track, args[1], args[0], args[2]);
    return 0;
}

extern "C" s32 fn_80034148(JASSeqParser* self, JASTrack* track, u32* args) {
    self->unkVirtual_0x18(track, args[0]);
    return 0;
}
#pragma cplusplus reset

s32 fn_8003417C(void* unused, JASTrack* track, u32* args) {
    u16 value = fn_8003807C(track, args[0]);
    fn_80033778(unused, track, args[1], value);
    return 0;
}

s32 fn_800341E4(void* unused, JASTrack* track, u32* args) {
    fn_800380A0(track, args[0], args[1]);
    return 0;
}

s32 fn_80034218(void* unused, JASTrack* track, u32* args) {
    JASTrack* parent = track->mParent;

    if (parent != NULL) {
        fn_800380C4(parent, args[0], args[1]);
    }
    return 0;
}

s32 fn_80034254(void* unused, JASTrack* track, u32* args) {
    u8 port = args[0];
    JASTrack* child = track->mChildren[port >> 4];

    if (child != NULL) {
        fn_800380C4(child, port & 0xF, args[1]);
    }
    return 0;
}

s32 fn_800342A0(void* unused, JASTrack* track, u32* args) {
    JASTrack* parent = track->mParent;

    if (parent != NULL) {
        u16 value = fn_80038128(parent, args[0]);
        fn_80033778(unused, track, args[1], value);
    }
    return 0;
}

s32 fn_80034310(void* unused, JASTrack* track, u32* args) {
    u8 port = args[0];
    JASTrack* child = track->mChildren[port >> 4];

    if (child != NULL) {
        u16 value = fn_80038128(child, port & 0xF);
        fn_80033778(unused, track, args[1], value);
    }
    return 0;
}

s32 fn_80034390(void* unused, JASTrack* track, u32* args) {
    u8 value = fn_80039A44(&track->mPort, args[0]);
    fn_80033098(track->mRegisters, 3, value);
    return 0;
}

extern u8 fn_80039A64(JASTrackPort* port, u32 index);
s32 fn_800343DC(void* unused, JASTrack* track, u32* args) {
    u8 value = fn_80039A64(&track->mPort, args[0]);
    fn_80033098(track->mRegisters, 3, value);
    return 0;
}

s32 fn_80034428(void* unused, JASTrack* track) {
    track->unk_0x040 = fn_8003611C(track);
    return 0;
}

s32 fn_80034460(void* unused, JASTrack* track, s32* args) {
    track->unk_0x040 = args[0];
    return 0;
}

s32 fn_80034470(void* unused, JASTrack* track, u32* args) {
    u32 value = args[0];

    if (value < 0x100) {
        fn_80037060(track, value);
    }
    return 0;
}

s32 fn_800344A8(void* unused, JASTrack* track, u32* args) {
    fn_80037F54(track, args[0], track->mReader.mBase + args[1]);
    return 0;
}

s32 fn_800344E0(void* unused, JASTrack* track, u32* args) {
    fn_80037F70(track, args[0], args[1], args[2], args[3], args[4]);
    return 0;
}

s32 fn_80034534(void* unused, JASTrack* track, u32* args) {
    fn_80037050(track, args[0], args[1]);
    return 0;
}

extern void fn_80037F70(JASTrack* track, s16 attack, s16 decay, s16 decay2, s16 sustain, u16 release);
extern void fn_80037050(JASTrack* track, u32 index, u32 value);
s32 fn_80034564(void* unused, JASTrack* track, u32* args) {
    track->unk_0x048 = args[0];
    return 0;
}

extern void fn_800334F4(void* track, u32 index);
s32 fn_80034574(s32 unused, void* obj, u32* args) {
    fn_800334F4(obj, args[0]);
    return 0;
}

extern void fn_80033504(void* track, u32 index);
s32 fn_800345A0(s32 unused, void* obj, u32* args) {
    fn_80033504(obj, args[0]);
    return 0;
}

extern void fn_80037F70(JASTrack* track, s16 attack, s16 decay, s16 decay2, s16 sustain, u16 release);
extern void fn_80037050(JASTrack* track, u32 index, u32 value);
extern void fn_8003353C(JASTrack* track);
s32 fn_800345CC(void* unused, JASTrack* track) {
    track->unk_0x044 = 0;
    fn_8003353C(track);
    return 0;
}

s32 fn_800345FC(void* unused, JASTrack* track) {
    fn_80033514(track);
    fn_8003353C(track);
    return 0;
}

s32 fn_80034638(void* unused, JASTrack* track, u32* args) {
    u32 period = args[1];

    track->unk_0x050 = args[0];
    track->unk_0x054 = period;
    track->unk_0x058 = period;
    return 0;
}

s32 fn_80034654(void* unused, JASTrack* track, u32* args) {
    u16 value = 0xFFFF;

    if (lbl_8053A388 != NULL) {
        value = lbl_8053A388(track, args[0]);
    }
    fn_80033098(track->mRegisters, 3, value);
    return 0;
}

s32 fn_800346BC(s32 unused, void* obj, u32* args) {
    fn_8003872C(obj, args[0]);
    return 0;
}

s32 fn_800346EC(void) {
    return -1;
}

s32 fn_800346F4(void) {
    return 0;
}

s32 fn_800346FC(s32 unused, s32* obj, s32* args) {
    fn_80037FC8(obj, (s16*)(obj[0] + args[0]));
    return 0;
}

s32 fn_80034730(s32 unused, void* obj, s32* args) {
    s16 values[4];

    values[0] = args[0];
    values[1] = args[1];
    values[2] = args[2];
    values[3] = args[3];
    fn_80038028(obj, values);
    return 0;
}

s32 fn_8003477C(void* unused, JASTrack* track, u32* args) {
    u32 index = args[0];

    if (index < 128) {
        fn_80038028(track, lbl_8045C6B8[index]);
    }
    return 0;
}

s32 fn_800347C0(void* unused, JASTrack* track, u32* args) {
    u32 value = args[0];

    track->unk_0x22C = (u8)(value >> 8);
    track->unk_0x22E = (u8)value;
    return 0;
}

s32 fn_800347DC(void* unused, JASTrack* track, u32* args) {
    track->unk_0x22C = (u8)args[0];
    return 0;
}

s32 fn_800347F0(void* unused, JASTrack* track, u32* args) {
    track->unk_0x22E = (u8)args[0];
    return 0;
}

extern void fn_80037C64(JASTrack* track, u32 index, f32 value, u32 time);
s32 fn_80034804(void* unused, JASTrack* track, u32* args) {
    s16 value = args[1];
    fn_80037C64(track, args[0], value / 32767.0f, 0);
    return 0;
}

s32 fn_80034860(void* unused, JASTrack* track, u32* args) {
    s16 value = args[1];
    fn_80037C64(track, args[0], value / 32767.0f, args[2]);
    return 0;
}

s32 fn_800348BC(void* unused, JASTrack* track, u32* args) {
    u32 arg = args[1];
    s16 value = arg << 8;

    if (!(arg & 0x80)) {
        value |= (s16)(arg << 1);
    }
    fn_80037C64(track, args[0], value / 32767.0f, 0);
    return 0;
}

s32 fn_80034938(void* unused, JASTrack* track, u32* args) {
    u32 arg = args[1];
    s16 value = arg << 8;

    if (!(arg & 0x80)) {
        value |= (s16)(arg << 1);
    }
    fn_80037C64(track, args[0], value / 32767.0f, args[2]);
    return 0;
}

s32 fn_800349B4(void* unused, JASTrack* track, u32* args) {
    u32 op = args[0];
    u32 index = args[1];
    u32 value = args[2];

    switch (op) {
    case 1:
        value += fn_80033984(unused, track, index);
        break;
    case 2:
        value = fn_80033984(unused, track, index) - value;
        break;
    case 3:
        value = fn_80033984(unused, track, index) - value;
        index = 3;
        break;
    case 4:
        value *= fn_80033984(unused, track, index);
        index = 33;
        break;
    case 5:
        value &= fn_80033984(unused, track, index);
        break;
    case 6:
        value |= fn_80033984(unused, track, index);
        break;
    case 7:
        value ^= fn_80033984(unused, track, index);
        break;
    case 8:
        if (!lbl_8053A38C) {
            fn_80093338(&lbl_8053A390, 0);
            lbl_8053A38C = 1;
        }
        value = (Random_next(&lbl_8053A390) >> 9) % value;
        break;
    case 9:
        value = fn_80033984(unused, track, index) << value;
        break;
    case 10:
        value = (u32)fn_80033984(unused, track, index) >> value;
        break;
    default:
        return 0;
    }
    fn_80033778(unused, track, index, value);
    return 0;
}

s32 fn_80034B2C(void* unused, JASTrack* track, u32* args) {
    fn_80033778(unused, track, args[0], args[1]);
    return 0;
}

s32 fn_80034B5C(void* unused, JASTrack* track, u32* args) {
    s32 op = args[0];
    u32 index = args[1];
    s32 value;

    switch (op) {
    case 11:
        value = -fn_80033984(unused, track, index);
        break;
    default:
        return 0;
    }
    fn_80033778(unused, track, index, value);
    return 0;
}

s32 fn_80034BD8(void* unused, JASTrack* track, u32* args) {
    s32 type = args[0];
    u32 reg = args[1];
    u32 offset = args[2];
    u32 index = args[3];
    u32 value;

    switch (type) {
    case 12:
        value = track->mReader.mBase[offset + index];
        break;
    case 13:
        value = *(u16*)(track->mReader.mBase + (offset + index * 2));
        break;
    case 14:
        index += index * 2;
        value = JASSeqReader_get24(&track->mReader, offset + index);
        break;
    case 15:
        value = *(u32*)(track->mReader.mBase + (offset + index * 4));
        break;
    case 16:
        value = *(u32*)(track->mReader.mBase + (offset + index));
        break;
    default:
        return 0;
    }
    fn_80033778(unused, track, reg, value);
    return 0;
}

extern void fn_80028F54(const char* format, ...);
#pragma use_lmw_stmw on
#pragma readonly_strings on
s32 fn_80034CAC(void* unused, JASTrack* track) {
    fn_80028F54("--------------- JASTrack (%8x) dump ----------------", track);
    fn_80028F54(" Base: 0x%08x Cur: 0x%08x(0x%06x)", track->mReader.mBase, track->mReader.mCurPos,
                track->mReader.mCurPos - track->mReader.mBase);
    fn_80028F54("");
    fn_80028F54(" REG_A: 0x%04x REG_B: 0x%04x REG_S: 0x%04x", fn_80033984(unused, track, 0),
                fn_80033984(unused, track, 1), fn_80033984(unused, track, 2));
    fn_80028F54(" REG_X: 0x%04x REG_Y: 0x%04x REG_F: 0x%04x", fn_80033984(unused, track, 4),
                fn_80033984(unused, track, 5), fn_80033984(unused, track, 3));
    fn_80028F54("");
    fn_80028F54(" PORT 0-3: 0x%04x 0x%04x 0x%04x 0x%04x", track->mPort.mValues[0], track->mPort.mValues[1],
                track->mPort.mValues[2], track->mPort.mValues[3]);
    fn_80028F54(" PORT 4-7: 0x%04x 0x%04x 0x%04x 0x%04x", track->mPort.mValues[4], track->mPort.mValues[5],
                track->mPort.mValues[6], track->mPort.mValues[7]);
    fn_80028F54(" PORT 8-B: 0x%04x 0x%04x 0x%04x 0x%04x", track->mPort.mValues[8], track->mPort.mValues[9],
                track->mPort.mValues[10], track->mPort.mValues[11]);
    fn_80028F54(" PORT C-F: 0x%04x 0x%04x 0x%04x 0x%04x", track->mPort.mValues[12], track->mPort.mValues[13],
                track->mPort.mValues[14], track->mPort.mValues[15]);
    fn_80028F54("");
    return 0;
}

#pragma use_lmw_stmw on
s32 fn_80034E3C(void* unused, JASTrack* track) {
    char buffer[128];
    u32 values[4];
    u8 types[4];
    u32 count = 0;
    u32 i;

    for (i = 0; i < 128; i++) {
        buffer[i] = JASSeqReader_readByte(&track->mReader);
        if (buffer[i] == '\0') {
            break;
        }
        if (buffer[i] == '\\') {
            buffer[i] = JASSeqReader_readByte(&track->mReader);
            if (buffer[i] == '\0') {
                break;
            }
            switch (buffer[i]) {
            case 'n':
                buffer[i] = '\r';
                break;
            }
        } else if (buffer[i] == '%') {
            i++;
            buffer[i] = JASSeqReader_readByte(&track->mReader);
            if (buffer[i] == '\0') {
                break;
            }
            switch (buffer[i]) {
            case 'd':
                types[count] = 0;
                break;
            case 'x':
                types[count] = 1;
                break;
            case 's':
                types[count] = 2;
                break;
            case 'r':
                types[count] = 3;
                buffer[i] = 'd';
                break;
            case 'R':
                types[count] = 4;
                buffer[i] = 'x';
                break;
            }
            count++;
        }
    }

    for (i = 0; i < count; i++) {
        values[i] = JASSeqReader_readByte(&track->mReader);
        switch (types[i]) {
        case 2:
            values[i] = (u32)(track->mReader.mBase + values[i]);
            break;
        case 3:
        case 4:
            values[i] = fn_80033984(unused, track, (u8)values[i]);
            break;
        }
    }
    fn_80028F54(buffer, values[0], values[1], values[2], values[3]);
    return 0;
}
#pragma use_lmw_stmw reset

#pragma readonly_strings reset
#pragma use_lmw_stmw reset

void fn_80035050(void* unused, JASTrack* track, u32 note, u32 velocity, u32 gate, u8 noteFlags) {
    u32 flags = 0;

    if (((JASNoteFlags*)&noteFlags)->unk_0x00_1) {
        flags |= 2;
    }
    if (((JASNoteFlags*)&noteFlags)->unk_0x00_0) {
        flags |= 1;
    }
    if (gate == 0) {
        flags |= 4;
    }
    fn_80037214(track, note, velocity, gate, flags);
    if (gate != 0) {
        track->unk_0x040 = gate;
    } else {
        track->unk_0x051 = 1;
    }
}

void fn_800350F8(void* unused, JASTrack* track, u32 index, u32 note, u32 velocity) {
    fn_8003709C(track, index, note, velocity);
}

void fn_80035128(void* unused, JASTrack* track, u32 index) {
    fn_8003744C(track, index, 0);
}

#pragma cplusplus on
extern "C" s32 fn_80035158(JASSeqParser* self, JASTrack* track, JASSeqCommand command, u32 unused, u32* args) {
    return (self->*command)(track, args);
}
#pragma cplusplus reset

#pragma cplusplus on
/* JSystem's JASSeqParser::CmdInfo */
struct JASSeqCommandInfo {
    /* 0x0 */ JASSeqCommand mCommand;
    /* 0xC */ u16 mArgCount;
    /* 0xE */ u16 mArgTypes; /* 2 bits per argument */
}; /* size: 0x10 */

extern "C" JASSeqCommandInfo lbl_80491E54[]; /* commands 0xA0-0xFF */
extern "C" JASSeqCommandInfo lbl_80492460[]; /* extended commands, after 0xB0 */

static inline u32 JASSeqReader_read16(JASSeqReader* reader) {
    return *((u16*)reader->mCurPos)++;
}

static inline u32 JASSeqReader_read24(JASSeqReader* reader) {
    reader->mCurPos--;
    return *((u32*)reader->mCurPos)++ & 0xFFFFFF;
}

/* JASSeqParser::parseCommand: reads the arguments of a command and runs it */
static inline s32 JASSeqParser_parseCommand(JASSeqParser* self, JASTrack* track, u8 cmd, u16 regTypes) {
    JASSeqCommandInfo* info;
    u32 args[8];
    u16 types;
    int i;

    if (cmd != 0xB0) {
        info = &lbl_80491E54[cmd - 0xA0];
    } else {
        info = &lbl_80492460[JASSeqReader_readByte(&track->mReader)];
    }

    types = info->mArgTypes;
    types |= regTypes;
    for (i = 0; i < info->mArgCount; i++) {
        u32 value = 0;
        switch (types & 3) {
        case 0:
            value = JASSeqReader_readByte(&track->mReader);
            break;
        case 1:
            value = JASSeqReader_read16(&track->mReader);
            break;
        case 2:
            value = JASSeqReader_read24(&track->mReader);
            break;
        case 3:
            value = fn_80033984(self, track, JASSeqReader_readByte(&track->mReader));
            break;
        }
        args[i] = value;
        types >>= 2;
    }

    JASSeqCommand command = info->mCommand;
    if (!command) {
        return 0;
    }
    return self->execCommand(track, command, info->mArgCount, args);
}

/* JASSeqParser::parseRegCommand: the next byte says which arguments come from registers */
static inline s32 JASSeqParser_parseRegCommand(JASSeqParser* self, JASTrack* track, int argCount) {
    u8 flags = JASSeqReader_readByte(&track->mReader);
    u16 regTypes = 0;
    u16 mask = 3;
    int i;

    for (i = 0; i < argCount; i++) {
        if (flags & 0x80) {
            regTypes |= mask;
        }
        flags <<= 1;
        mask <<= 2;
    }
    return JASSeqParser_parseCommand(self, track, JASSeqReader_readByte(&track->mReader), regTypes);
}

/* JASSeqParser::parse */
#pragma use_lmw_stmw on
extern "C" s32 fn_80035184(JASSeqParser* self, JASTrack* track) {
    u8 cmd = JASSeqReader_readByte(&track->mReader);

    if (!(cmd & 0x80)) {
        u8 flags = JASSeqReader_readByte(&track->mReader);
        u8 velocity = JASSeqReader_readByte(&track->mReader);

        if ((flags & 7) == 0) {
            self->unkVirtual_0x14(track, cmd, velocity, fn_8003611C(track), flags);
        } else {
            self->unkVirtual_0x10(track, flags & 7, cmd, velocity);
        }
        return 0;
    }

    switch (cmd & 0xF0) {
    case 0x80:
        if ((cmd & 7) != 0) {
            self->unkVirtual_0x18(track, cmd & 7);
        }
        return 0;
    case 0x90:
        return JASSeqParser_parseRegCommand(self, track, (cmd & 7) + 1);
    default:
        return JASSeqParser_parseCommand(self, track, cmd, 0);
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

