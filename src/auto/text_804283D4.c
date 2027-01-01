// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkStruct_8030ABFC {
    void* vtable;
} UnkStruct_8030ABFC;

extern void* lbl_8053AE80;

extern void* lbl_8053AE80;


// The original calls its small functions instead of inlining them.
#pragma auto_inline off

extern void* lbl_8053AE7C; // the MovieOpenThread instance

typedef struct QueueEntry {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ u32 unk_0x4;
} QueueEntry;
typedef struct Queue {
    /* 0x000 */ QueueEntry entries[32];
} Queue;


typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x00[0x20];
} OSMessageQueue; // size 0x20

typedef struct OSThread {
    /* 0x000 */ u8 unk_0x000[0x318];
} OSThread; // size 0x318

#define VIDEO_DECODE_STACK_SIZE 0x64000
#define VIDEO_DECODE_BUFFER_COUNT 3

/* The Dolphin SDK's THPAudioDecode.c as a class; lbl_8053AE84 is its only instance. */
typedef struct THPAudioDecode {
    /* 0x00000 */ void* vtable;
    /* 0x00004 */ BOOL mThreadCreated;
    /* 0x00008 */ OSThread mThread;
    /* 0x00320 */ u8 mStack[0x64000];
    /* 0x64320 */ OSMessageQueue mFreeAudioBufferQueue;
    /* 0x64340 */ OSMessageQueue mDecodedAudioBufferQueue;
    /* 0x64360 */ OSMessage mFreeAudioBufferMessage[3];
    /* 0x6436C */ OSMessage mDecodedAudioBufferMessage[3];
} THPAudioDecode;

/* The Dolphin SDK's THPVideoDecode.c as a class; its threads use lbl_8053AE80. */
typedef struct THPVideoDecode {
    /* 0x00000 */ void* vtable;
    /* 0x00004 */ BOOL mThreadCreated;
    /* 0x00008 */ OSThread mThread;
    /* 0x00320 */ u8 mStack[VIDEO_DECODE_STACK_SIZE];
    /* 0x64320 */ OSMessageQueue mFreeTextureSetQueue;
    /* 0x64340 */ OSMessageQueue mDecodedTextureSetQueue;
    /* 0x64360 */ OSMessage mFreeTextureSetMessage[VIDEO_DECODE_BUFFER_COUNT];
    /* 0x6436C */ OSMessage mDecodedTextureSetMessage[VIDEO_DECODE_BUFFER_COUNT];
    /* 0x64378 */ BOOL mFirst;
} THPVideoDecode;

typedef struct THPReadBuffer {
    /* 0x0 */ u8* mPtr;
    /* 0x4 */ s32 mFrameNumber;
    /* 0x8 */ BOOL mIsValid;
} THPReadBuffer; // size 0xC

typedef struct THPAudioBuffer {
    /* 0x0 */ s16* mBuffer;
    /* 0x4 */ s16* mCurPtr;
    /* 0x8 */ u32 mValidSample;
} THPAudioBuffer; // size 0xC

/* State of the THP ADPCM decoder */
typedef struct THPAudioDecodeInfo {
    /* 0x0 */ u8* encodeData;
    /* 0x4 */ u32 offset; // in nibbles
    /* 0x8 */ u8 predictor;
    /* 0x9 */ u8 scale;
    /* 0xA */ s16 yn1;
    /* 0xC */ s16 yn2;
} THPAudioDecodeInfo; // size 0x10

typedef struct UnkStruct_8042E1E4 {
    /* 0x00 */ u8 unk_0x00[0x1C];
    /* 0x1C */ u16 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
} UnkStruct_8042E1E4; // the original may be larger

typedef struct THPFrameCompInfo {
    /* 0x0 */ u32 mNumComponents;
    /* 0x4 */ u8 mFrameComp[16];
} THPFrameCompInfo; // size 0x14

typedef struct THPVideoInfo {
    /* 0x0 */ u32 mXSize;
    /* 0x4 */ u32 mYSize;
    /* 0x8 */ u32 mVideoType;
} THPVideoInfo; // size 0xC

typedef struct THPAudioInfo {
    /* 0x0 */ u32 mSndChannels;
    /* 0x4 */ u32 mSndFrequency;
    /* 0x8 */ u32 mSndNumSamples;
    /* 0xC */ u32 mSndNumTracks;
} THPAudioInfo; // size 0x10

typedef struct DVDCommandBlock {
    /* 0x00 */ u8 unk_0x00[0x30];
} DVDCommandBlock; // size 0x30

typedef struct DVDFileInfo {
    /* 0x00 */ DVDCommandBlock cb;
    /* 0x30 */ u32 startAddr;
    /* 0x34 */ u32 length;
    /* 0x38 */ void* callback;
} DVDFileInfo; // size 0x3C

typedef struct THPTextureSet {
    /* 0x0 */ u8* mYTexture;
    /* 0x4 */ u8* mUTexture;
    /* 0x8 */ u8* mVTexture;
    /* 0xC */ s32 mFrameNumber;
} THPTextureSet; // size 0x10

typedef struct THPPlayer {
    /* 0x000 */ DVDFileInfo mFileInfo;
    /* 0x03C */ char mMagic[4]; // start of the file's header, size 0x30
    /* 0x040 */ u32 mVersion;
    /* 0x044 */ u32 mBufSize;
    /* 0x048 */ u32 mAudioMaxSamples;
    /* 0x04C */ f32 mFrameRate;
    /* 0x050 */ u32 mNumFrames;
    /* 0x054 */ s32 mFirstFrameSize;
    /* 0x058 */ u32 mMovieDataSize;
    /* 0x05C */ s32 mCompInfoDataOffsets;
    /* 0x060 */ u32 mOffsetDataOffsets;
    /* 0x064 */ s32 mMovieDataOffset;
    /* 0x068 */ u8 unk_0x68[0x4];
    /* 0x06C */ THPFrameCompInfo mCompInfo;
    /* 0x080 */ THPVideoInfo mVideoInfo;
    /* 0x08C */ THPAudioInfo mAudioInfo;
    /* 0x09C */ void* mThpWork;
    /* 0x0A0 */ u8 mOpen;
    /* 0x0A1 */ u8 mState;
    /* 0x0A2 */ u8 mInternalState;
    /* 0x0A3 */ u8 mPlayFlag;
    /* 0x0A4 */ u8 mAudioExist;
    /* 0x0A8 */ s32 mDvdError;
    /* 0x0AC */ s32 mVideoError;
    /* 0x0B0 */ u8 mOnMemory;
    /* 0x0B4 */ u8* mMovieData;
    /* 0x0B8 */ s32 mInitOffset;
    /* 0x0BC */ s32 mInitReadSize;
    /* 0x0C0 */ s32 mInitReadFrame;
    /* 0x0C8 */ s64 mRetraceCount;
    /* 0x0D0 */ s32 mPrevCount;
    /* 0x0D4 */ s32 mCurCount;
    /* 0x0D8 */ s32 mVideoDecodeCount;
    /* 0x0DC */ f32 mCurVolume;
    /* 0x0E0 */ f32 mTargetVolume;
    /* 0x0E4 */ f32 mDeltaVolume;
    /* 0x0E8 */ s32 mRampCount;
    /* 0x0EC */ s32 mCurAudioTrack;
    /* 0x0F0 */ s32 mCurVideoNumber;
    /* 0x0F4 */ s32 mCurAudioNumber;
    /* 0x0F8 */ THPTextureSet* mDispTextureSet;
    /* 0x0FC */ THPAudioBuffer* mPlayAudioBuffer;
    /* 0x100 */ THPReadBuffer mReadBuffer[10];
    /* 0x178 */ THPTextureSet mTextureSet[3];
    /* 0x1A8 */ THPAudioBuffer mAudioBuffer[3];
} THPPlayer; // size 0x1D0

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
    /* 0x08 */ u16 xfbHeight;
} GXRenderModeObj; // only the start is declared, size 0x3C

typedef struct JUTVideo JUTVideo;

extern u32 lbl_8053AEA4;          // x of the centered movie
extern u32 lbl_8053AEA8;          // y of the centered movie
extern u8* lbl_8053AEAC;          // buffer of the player
extern s32 lbl_8053AEB0;          // audio track to play
extern s32 lbl_8053AEB8;          // state of the movie

JUTVideo* fn_80428294(void);                            // JUTVideo::getManager
const GXRenderModeObj* fn_8042828C(JUTVideo* video);    // JUTVideo::getRenderMode
u32 OSGetTick(void);
OSThread* fn_80045214(void);                            // OSGetCurrentThread
s32 fn_8004632C(OSThread* thread);                      // OSGetThreadPriority
void* fn_800838C8(void* heap, u32 size, int alignment); // JKRHeap::alloc
u8 fn_80429784(s32 audioSystem);                        // THPPlayerInit
void* fn_8042E758(void);                                // heap of the player
u8 fn_8042E29C(s32 priority);                           // creates the movie open thread
void fn_8042E278(void);                                 // starts the movie open thread
u8 fn_80428AC8(s32 frame, s32 flag, s32 audioTrack);    // THPPlayerPrepare
BOOL fn_804291F0(u8* buffer);                           // THPPlayerSetBuffer
void fn_80429E08(const GXRenderModeObj* rmode);         // THPGXYuv2RgbSetup
void fn_8042A2CC(void);                                 // THPGXRestore
/* THPGXYuv2RgbDraw */
void fn_80429BE4(void* yImage, void* uImage, void* vImage, s16 x, s16 y, s16 textureWidth, s16 textureHeight,
                 s16 polygonWidth, s16 polygonHeight);

extern void* lbl_804B15DC[3]; // vtable
extern THPAudioDecode* lbl_8053AE84;
extern u8 lbl_8053AE88;             // Initialized
extern const f32 lbl_80543AAC;      // 127.0f
extern const char lbl_80543ABC[4];  // "THP"

#define THP_HEADER_SIZE 0x30
#define THP_VERSION 0x11000

BOOL fn_80048474(const char* fileName, DVDFileInfo* fileInfo); // DVDOpen
s32 fn_8006D828(const char* a, const char* b);                 // strcmp

void fn_8005BDDC(void);                 // GXDrawDone
OSMessage fn_80429850(void);            // PopUsedTextureSet
void fn_8042E2EC(OSMessage textureSet); // PushFreeTextureSet

extern OSMessage lbl_8053AE8C;       // PrepareReadyMessage
extern THPAudioBuffer* lbl_8053AE98; // LastAudioBuffer
extern THPAudioBuffer* lbl_8053AE9C; // CurAudioBuffer
extern s32 lbl_8053AEA0;             // AudioSystem

void* memset(void* dst, int value, u32 size);
void LCDisable(void);
void DCInvalidateRange(void* addr, u32 size);

#define OSRoundUp32B(x) (((u32)(x) + 32 - 1) & ~(32 - 1))

void fn_80040F90(void* addr, u32 size);   // DCStoreRange
void fn_80041168(void);                   // LCEnable
BOOL fn_8004853C(DVDFileInfo* fileInfo);  // DVDClose
u8 fn_8042B148(void);                     // THPInit
void fn_804298C4(void);                   // removes the audio mix callback
void fn_804298EC(void);                   // registers the audio mix callback
void fn_8042E33C(OSMessage audioBuffer);  // PushFreeAudioBuffer

typedef s16* (*MixCallback)(s32 numSamples);

void* memcpy(void* dst, const void* src, u32 size);
void fn_8002A1E4(MixCallback callback, s32 mixMode); // registerMixCallback
s16* fn_80429918(s32 numSamples);                    // audio mix callback

void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count);     // OSInitMessageQueue
s32 fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags);      // OSSendMessage
s32 fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags);     // OSReceiveMessage
BOOL fn_8004581C(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority,
                 u16 attribute);                                           // OSCreateThread
s32 fn_80045D44(OSThread* thread); // OSResumeThread
s32 fn_80045FCC(OSThread* thread); // OSSuspendThread
void OSCancelThread(OSThread* thread);
void* fn_8042E4EC(void* param);              // AudioDecoder
void* fn_8042E514(void* param);              // AudioDecoderForOnMemory
u32 fn_8042DD54(s16* audioBuffer, u8* audioFrame, s32 flag); // THPAudioDecode
void fn_8042E53C(THPReadBuffer* readBuffer);                 // AudioDecode
void fn_8042E564(THPReadBuffer* readBuffer);                 // PushReadedBuffer2
THPReadBuffer* fn_8042E58C(void);                            // PopReadedBuffer
void fn_8042E5B0(THPAudioBuffer* audioBuffer);               // PushDecodedAudioBuffer
THPAudioBuffer* fn_8042E5D8(void);                           // PopFreeAudioBuffer
void* fn_8042E5FC(void* param); // VideoDecoder
void* fn_8042E624(void* param); // VideoDecoderForOnMemory

void* fn_8042AAA8(THPVideoDecode* self, void* param);
void* fn_8042A970(THPVideoDecode* self, void* param);
void fn_8042E4C4(THPReadBuffer* readBuffer); // PushFreeReadBuffer
void fn_8042E64C(THPReadBuffer* readBuffer); // VideoDecode
THPReadBuffer* fn_8042E674(void);            // PopReadedBuffer2
void* fn_8042E6E4(void* param);              // Reader
u32 fn_8004F7B8(void);                      // AIGetDSPSampleRate
BOOL OSDisableInterrupts(void);
BOOL OSEnableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);

s32 fn_80048874(void* fileInfo, void* addr, s32 length, s32 offset, s32 prio); // DVDReadPrio
void fn_80428C38(u8 prepared);              // PrepareReady
void fn_8042E70C(THPReadBuffer* readBuffer); // PushReadedBuffer
THPReadBuffer* fn_8042E734(void);           // PopFreeReadBuffer
s32 fn_8042AF54(s32** readBuffer);          // size of the next frame

extern u8 lbl_8053AE78;     // __THPInitFlag
void fn_8042B1A8(void);     // OSInitFastCast

#define AUDIO_BUFFER_SAMPLES 0x460

extern s32 lbl_8053AE94;                          // SoundBufferIndex

// The file's .bss. C++ mode keeps it in declaration order; names from the Dolphin SDK (inferred).
#pragma cplusplus on
u8 lbl_8052A540[0x460] __attribute__((aligned(32))); // not known yet
f32 lbl_8052A9A0[64] __attribute__((aligned(32)));   // __THPIDCTWorkspace
u8* lbl_8052AAA0[3];                                 // __THPLCWork512
u8* lbl_8052AAAC[3];                                 // __THPLCWork640
s16* lbl_8052AAB8[6];                                // __THPMCUBuffer
THPPlayer lbl_8052AAD0;                              // ActivePlayer
u8 lbl_8052ACA0[0x40] __attribute__((aligned(32)));  // WorkBuffer
OSMessageQueue lbl_8052ACE0;                         // PrepareReadyQueue
OSMessageQueue lbl_8052AD00;                         // UsedTextureSetQueue
OSMessage lbl_8052AD20[3];                           // UsedTextureSetMessage
s16 lbl_8052AD40[2][AUDIO_BUFFER_SAMPLES] __attribute__((aligned(32))); // SoundBuffer
THPVideoInfo lbl_8052BEC0;                           // info of the open movie
THPAudioInfo lbl_8052BECC;                           // info of the open movie
#pragma cplusplus reset
void fn_804299C0(s16* destination, s16* source, u32 sample); // MixAudio
THPAudioBuffer* fn_8042E314(s32 flags);                      // PopDecodedAudioBuffer

extern u16 lbl_804B14C0[128]; // VolumeTable

/* GXSetTexCoordGen2 */
void fn_8005B6BC(s32 dstCoord, s32 func, s32 srcParam, u32 mtx, u8 normalize, u32 postMtx);

#define GX_PTIDENTITY 125

typedef struct GXTexObj {
    /* 0x00 */ u32 dummy[8];
} GXTexObj; // size 0x20

/* GXInitTexObj */
void fn_8005D6E0(GXTexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap);
/* GXInitTexObjLOD */
void fn_8005D974(GXTexObj* obj, s32 minFilter, s32 magFilter, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp,
                 u8 doEdgeLod, s32 maxAniso);
void fn_8005DC74(GXTexObj* obj, s32 id);         // GXLoadTexObj
void fn_8005C24C(s32 type, s32 fmt, u16 count);  // GXBegin
void fn_80429DE0(void);                          // GXEnd
void fn_80429DE4(const s16 s, const s16 t);                 // GXTexCoord2s16
void fn_80429DF4(const s16 x, const s16 y, const s16 z);    // GXPosition3s16

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    s8 s8;
    s16 s16;
    s32 s32;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

/* State of the THP video decoder (the Dolphin SDK's THPDec.c) */
extern u8* lbl_8053AE38;     // __THPHuffmanBits
extern u8* lbl_8053AE3C;     // __THPHuffmanSizeTab
extern u16* lbl_8053AE40;    // __THPHuffmanCodeTab
extern u8* lbl_8053AE70;     // __THPWorkArea

typedef struct THPHuffmanTab {
    /* 0x00 */ u8 quick[32];
    /* 0x20 */ u8 increment[32];
    /* 0x40 */ u8* Vij;
    /* 0x44 */ s32 maxCode[18];
    /* 0x8C */ s32 valPtr[17];
    /* 0xD0 */ u8 unk_0xD0[0x10];
} THPHuffmanTab; // size 0xE0

typedef struct THPComponent {
    /* 0x0 */ u8 quantizationTableSelector;
    /* 0x1 */ u8 DCTableSelector;
    /* 0x2 */ u8 ACTableSelector;
    /* 0x4 */ s16 predDC;
} THPComponent; // size 0x6

typedef struct THPFileInfo {
    /* 0x000 */ f32 quantTabs[3][64];
    /* 0x300 */ THPHuffmanTab huffmanTabs[4];
    /* 0x680 */ THPComponent components[3];
    /* 0x692 */ u16 xPixelSize;
    /* 0x694 */ u16 yPixelSize;
    /* 0x696 */ u16 unk_0x696;
    /* 0x698 */ u16 currentY; // first line to decode (name inferred)
    /* 0x69C */ u8* file;
    /* 0x6A0 */ u32 currByte;
    /* 0x6A4 */ u32 cnt;
    /* 0x6A8 */ u8 validHuffmanTabs;
    /* 0x6A9 */ u8 RST;
    /* 0x6AA */ u16 nMCU;
    /* 0x6AC */ u16 currMCU;
    /* 0x6B0 */ u8* dLC[3];
} THPFileInfo; // the original may be larger

extern THPFileInfo* lbl_8053AE74; // __THPInfo

extern THPHuffmanTab* lbl_8053AE20; // Vdchuff
extern THPHuffmanTab* lbl_8053AE24; // Udchuff
extern THPHuffmanTab* lbl_8053AE28; // Ydchuff
extern THPHuffmanTab* lbl_8053AE2C; // Vachuff
extern THPHuffmanTab* lbl_8053AE30; // Uachuff
extern THPHuffmanTab* lbl_8053AE34; // Yachuff
extern const u8 lbl_8048F270[80];   // __THPJpegNaturalOrder
extern const f64 lbl_8048F2C0[8];   // __THPAANScaleFactor

extern u8* lbl_8053AE44;  // Gbase
extern u32 lbl_8053AE60;  // Gwid
extern f32* lbl_8053AE64; // Gq

s32 fn_8042BF54(THPFileInfo* info, THPHuffmanTab* h); // __THPHuffDecodeTab
void fn_8042C39C(THPFileInfo* info, s16* block);      // __THPHuffDecodeDCTCompY
void fn_8042C1CC(THPFileInfo* info, s16* block);      // __THPHuffDecodeDCTCompU
void fn_8042BD84(THPFileInfo* info, s16* block);      // __THPHuffDecodeDCTCompV
void fn_8042B8DC(s16* in, u32 xPos);                  // __THPInverseDCTNoYPos
void fn_8042B430(s16* in, u32 xPos);                  // __THPInverseDCTY8

void fn_80041298(u32 len);                                  // LCQueueWait
u32 fn_800411EC(void* destAddr, void* srcAddr, u32 nBytes); // LCStoreData

extern u8* lbl_8053AE44;  // Gbase
extern u32 lbl_8053AE60;  // Gwid
extern f32* lbl_8053AE64; // Gq

u32 fn_800411EC(void* destAddr, void* srcAddr, u32 nBytes); // LCStoreData
void fn_80041298(u32 len);                                  // LCQueueWait

void fn_8042B430(s16* in, u32 xPos);                // __THPInverseDCTY8
void fn_8042B8DC(s16* in, u32 xPos);                // __THPInverseDCTNoYPos
void fn_8042BD84(THPFileInfo* info, s16* block);    // __THPHuffDecodeDCTCompV
void fn_8042C1CC(THPFileInfo* info, s16* block);    // __THPHuffDecodeDCTCompU
void fn_8042C39C(THPFileInfo* info, s16* block);    // __THPHuffDecodeDCTCompY

void fn_8042B1DC(void); // __THPDecompressiMCURowNxN
void fn_8042C79C(void); // __THPDecompressiMCURow640x480
void fn_8042C9F8(void); // __THPDecompressiMCURow512x448
void fn_8042CD24(void); // __THPGQRRestore
void fn_8042CD38(void); // __THPGQRSetup
void fn_8042CD64(void); // __THPPrepBitStream

#define MOVIE_OPEN_STACK_SIZE 0x1000

/* Opens the movie file on its own thread (name inferred); lbl_8053AE7C is its only instance. */
typedef struct MovieOpenThread {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ BOOL mThreadCreated;
    /* 0x0008 */ OSMessageQueue mFreeReadBufferQueue;
    /* 0x0028 */ OSMessageQueue mReadedBufferQueue;
    /* 0x0048 */ OSMessageQueue mReadedBufferQueue2;
    /* 0x0068 */ OSMessage mFreeReadBufferMessage[10];
    /* 0x0090 */ OSMessage mReadedBufferMessage[10];
    /* 0x00B8 */ OSMessage mReadedBufferMessage2[10];
    /* 0x00E0 */ OSThread mThread;
    /* 0x03F8 */ u8 mStack[MOVIE_OPEN_STACK_SIZE];
} MovieOpenThread; // the original may be larger

extern const char* lbl_8053AEB4; // path of the movie to open
extern u8 lbl_8053AEBC;          // set when the movie couldn't be opened

BOOL fn_80045220(OSThread* thread);                      // OSIsThreadTerminated
s32 fn_80045D44(OSThread* thread);                       // OSResumeThread
u8 fn_80429454(const char* fileName, u8 onMemory);       // THPPlayerOpen
void* fn_8042E250(void* param);                          // calls fn_804285F4 on lbl_8053AE7C

typedef void (*VIRetraceCallback)(u32 retraceCount);

extern VIRetraceCallback lbl_8053AE90; // OldVIPostCallback

VIRetraceCallback fn_8004BA94(VIRetraceCallback callback); // VISetPostRetraceCallback
u32 fn_8004D1EC(void);                                     // VIGetNextField
s32 fn_8004ADC0(DVDCommandBlock* block);                   // DVDCancel
void fn_804283B0(void* ptr);                               // frees the player's buffer
u8 fn_80428630(void);                                      // sets the player up and starts opening the movie
void fn_80428978(void);                                    // THPPlayerStop
BOOL fn_80429400(void);                                    // THPPlayerClose
void fn_80429748(void);                                    // THPPlayerQuit
OSMessage fn_80429850(void);                               // PopUsedTextureSet
void fn_804298C4(void);                                    // removes the audio mix callback
void fn_8042E364(void);                                    // AudioDecodeThreadCancel
void fn_8042E388(void);                                    // VideoDecodeThreadCancel
void fn_8042E3AC(void);                                    // ReadThreadCancel

u8 fn_80428F74(void);                                      // ProperTimingForGettingNextFrame
u8 fn_804290B4(void);                                      // ProperTimingForStart
void fn_80429894(OSMessage textureSet);                    // PushUsedTextureSet
OSMessage fn_8042E2C4(s32 flags);                          // PopDecodedTextureSet

/* Has the thread finished? */
void fn_804283D4(void) {
    fn_80428978();
    fn_80429400();
    fn_80429748();
    if (lbl_8053AEAC != NULL) {
        fn_804283B0(lbl_8053AEAC);
    }
}

BOOL fn_8042840C(void) {
    lbl_8053AEB8 = 0;
    lbl_8053AEBC = FALSE;
    return fn_80428630() != FALSE;
}

BOOL fn_80428448(void) {
    fn_80428858(&lbl_8052BEC0);
    fn_80428810(&lbl_8052BECC);
    lbl_8053AEA4 = (fn_8042828C(fn_80428294())->fbWidth - lbl_8052BEC0.mXSize) >> 1;
    lbl_8053AEA8 = (fn_8042828C(fn_80428294())->efbHeight - lbl_8052BEC0.mYSize) >> 1;
    fn_804291F0(lbl_8053AEAC);
    lbl_8053AEB0 = lbl_8052BECC.mSndNumTracks != 1 ? OSGetTick() % lbl_8052BECC.mSndNumTracks : 0;
    if (!fn_80428AC8(0, 0, lbl_8053AEB0)) {
        return FALSE;
    }
    return TRUE;
}

void fn_80428524(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
}

BOOL fn_8042852C(MovieOpenThread* self) {
    return fn_80045220(&self->mThread) != FALSE;
}

/* Start the thread */
void fn_8042855C(MovieOpenThread* self) {
    if (self->mThreadCreated) {
        fn_80045D44(&self->mThread);
    }
}

/* Create the thread */
u8 fn_8042858C(MovieOpenThread* self, s32 priority) {
    if (!fn_8004581C(&self->mThread, fn_8042E250, NULL, self->mStack + sizeof(self->mStack), sizeof(self->mStack),
                     priority, 1)) {
        return FALSE;
    }
    self->mThreadCreated = TRUE;
    return TRUE;
}

/* Thread body */
void* fn_804285F4(MovieOpenThread* self, void* param) {
    if (!fn_80429454(lbl_8053AEB4, FALSE)) {
        lbl_8053AEBC = TRUE;
    }
    return NULL;
}

u8 fn_80428630(void) {
    fn_80429784(0);
    lbl_8053AEAC = fn_800838C8(fn_8042E758(), 0x1C0000, 0x20);
    if (lbl_8053AEAC == NULL) {
        return FALSE;
    }
    if (!fn_8042E29C(fn_8004632C(fn_80045214()) + 1)) {
        return FALSE;
    }
    fn_8042E278();
    return TRUE;
}

BOOL fn_804286A0(void) {
    return lbl_8053AEB8 == 2;
}

BOOL fn_804286B4(s32 volume, s32 time) {
    BOOL level;
    s32 samplePerMs;

    if (lbl_8052AAD0.mOpen && lbl_8052AAD0.mAudioExist) {
        samplePerMs = fn_8004F7B8() == 0 ? 32 : 48;

        if (volume > 127) {
            volume = 127;
        }
        if (volume < 0) {
            volume = 0;
        }
        if (time > 60000) {
            time = 60000;
        }
        if (time < 0) {
            time = 0;
        }

        level = OSDisableInterrupts();

        lbl_8052AAD0.mTargetVolume = volume;
        if (time) {
            lbl_8052AAD0.mRampCount = samplePerMs * time;
            lbl_8052AAD0.mDeltaVolume = (lbl_8052AAD0.mTargetVolume - lbl_8052AAD0.mCurVolume) / lbl_8052AAD0.mRampCount;
        } else {
            lbl_8052AAD0.mRampCount = 0;
            lbl_8052AAD0.mCurVolume = lbl_8052AAD0.mTargetVolume;
        }

        OSRestoreInterrupts(level);
        return TRUE;
    }
    return FALSE;
}

u8 fn_804287DC(void) {
    return lbl_8052AAD0.mState;
}

u32 fn_804287EC(void) {
    if (lbl_8052AAD0.mOpen) {
        return lbl_8052AAD0.mNumFrames;
    }
    return 0;
}

BOOL fn_80428810(THPAudioInfo* audioInfo) {
    if (lbl_8052AAD0.mOpen) {
        memcpy(audioInfo, &lbl_8052AAD0.mAudioInfo, sizeof(THPAudioInfo));
        return TRUE;
    }
    return FALSE;
}

BOOL fn_80428858(THPVideoInfo* videoInfo) {
    if (lbl_8052AAD0.mOpen) {
        memcpy(videoInfo, &lbl_8052AAD0.mVideoInfo, sizeof(THPVideoInfo));
        return TRUE;
    }
    return FALSE;
}

#pragma use_lmw_stmw on
s32 fn_804288A0(const GXRenderModeObj* rmode, u32 x, u32 y, u32 polygonWidth, u32 polygonHeight) {
    if (lbl_8052AAD0.mOpen && lbl_8052AAD0.mState && lbl_8052AAD0.mDispTextureSet != NULL) {
        fn_80429E08(rmode);
        fn_80429BE4(lbl_8052AAD0.mDispTextureSet->mYTexture, lbl_8052AAD0.mDispTextureSet->mUTexture,
                    lbl_8052AAD0.mDispTextureSet->mVTexture, x, y, lbl_8052AAD0.mVideoInfo.mXSize,
                    lbl_8052AAD0.mVideoInfo.mYSize, polygonWidth, polygonHeight);
        fn_8042A2CC();
        return (lbl_8052AAD0.mDispTextureSet->mFrameNumber + lbl_8052AAD0.mInitReadFrame) % lbl_8052AAD0.mNumFrames;
    }
    return -1;
}

void fn_80428978(void) {
    if (lbl_8052AAD0.mOpen && lbl_8052AAD0.mState) {
        lbl_8052AAD0.mInternalState = 0;
        lbl_8052AAD0.mState = 0;
        fn_8004BA94(lbl_8053AE90);
        if (!lbl_8052AAD0.mOnMemory) {
            fn_8004ADC0(&lbl_8052AAD0.mFileInfo.cb);
            fn_8042E3AC();
        }
        fn_8042E388();
        if (lbl_8052AAD0.mAudioExist) {
            fn_8042E364();
            fn_804298C4();
        }
        while (fn_80429850() != NULL) {
        }
        lbl_8052AAD0.mRampCount = 0;
        lbl_8052AAD0.mCurVolume = lbl_8052AAD0.mTargetVolume;
    }
}

BOOL fn_80428A28(void) {
    if (lbl_8052AAD0.mOpen && (lbl_8052AAD0.mState == 1 || lbl_8052AAD0.mState == 4)) {
        lbl_8052AAD0.mState = 2;
        lbl_8052AAD0.mPrevCount = 0;
        lbl_8052AAD0.mCurCount = 0;
        lbl_8052AAD0.mRetraceCount = -1;
        return TRUE;
    }
    return FALSE;
}

void fn_80428A88(void) {
    OSMessage textureSet;

    fn_8005BDDC();
    if (lbl_8053AE88) {
        while (TRUE) {
            textureSet = fn_80429850();
            if (textureSet == NULL) {
                break;
            }
            fn_8042E2EC(textureSet);
        }
    }
}

void fn_80429120(void);
void fn_8042E3D0(void);
void fn_8042E3F4(void);
void fn_8042E418(void);
BOOL fn_8042E43C(s32 priority);
void fn_8042E464(s32 arg0, void* arg1);
void fn_8042E494(s32 arg0, void* arg1);
u8 fn_80428AC8(s32 frame, s32 flag, s32 audioTrack) {
    s32 frameOffset;
    s32* offsets;

    if (lbl_8052AAD0.mOpen && lbl_8052AAD0.mState == 0) {
        if (frame > 0) {
            if (lbl_8052AAD0.mOffsetDataOffsets == 0) {
                return FALSE;
            }
            if (lbl_8052AAD0.mNumFrames > frame) {
                offsets = (s32*)lbl_8052ACA0;
                frameOffset = offsets[0];
                lbl_8052AAD0.mInitOffset = lbl_8052AAD0.mMovieDataOffset + frameOffset;
                lbl_8052AAD0.mInitReadFrame = frame;
                lbl_8052AAD0.mInitReadSize = offsets[1] - frameOffset;
            } else {
                return FALSE;
            }
        } else {
            lbl_8052AAD0.mInitOffset = lbl_8052AAD0.mMovieDataOffset;
            lbl_8052AAD0.mInitReadSize = lbl_8052AAD0.mFirstFrameSize;
            lbl_8052AAD0.mInitReadFrame = frame;
        }

        if (lbl_8052AAD0.mAudioExist) {
            if (audioTrack < 0 || audioTrack >= lbl_8052AAD0.mAudioInfo.mSndNumTracks) {
                return FALSE;
            }
            lbl_8052AAD0.mCurAudioTrack = audioTrack;
        }

        lbl_8052AAD0.mPlayFlag = flag & 1;
        lbl_8052AAD0.mVideoDecodeCount = 0;

        if (!lbl_8052AAD0.mOnMemory) {
            fn_8042E494(20, NULL);
            if (lbl_8052AAD0.mAudioExist) {
                fn_8042E464(12, NULL);
            }
            fn_8042E43C(8);
        }

        fn_80429120();
        fn_8042E418();
        if (lbl_8052AAD0.mAudioExist) {
            fn_8042E3F4();
        }
        if (!lbl_8052AAD0.mOnMemory) {
            fn_8042E3D0();
        }
        return TRUE;
    }
    return FALSE;
}

void fn_80428C38(u8 prepared) {
    fn_80042F1C(&lbl_8052ACE0, (OSMessage)prepared, 1);
}

BOOL fn_80428C6C(void) {
    OSMessage isReady;

    if (fn_80042FE4(&lbl_8052ACE0, &isReady, 0) == TRUE) {
        return isReady != NULL;
    }
    return -1;
}

void fn_80428CBC(u32 retraceCount) {
    THPTextureSet* decodedTexture;
    u32 frame;

    if (lbl_8053AE90 != NULL) {
        lbl_8053AE90(retraceCount);
    }

    decodedTexture = (THPTextureSet*)-1;

    if (lbl_8052AAD0.mOpen && lbl_8052AAD0.mState == 2) {
        if (lbl_8052AAD0.mDvdError || lbl_8052AAD0.mVideoError) {
            lbl_8052AAD0.mInternalState = lbl_8052AAD0.mState = 5;
            return;
        }

        lbl_8052AAD0.mRetraceCount++;

        if (lbl_8052AAD0.mRetraceCount == 0) {
            if (fn_804290B4()) {
                if (lbl_8052AAD0.mAudioExist) {
                    if (lbl_8052AAD0.mCurVideoNumber - lbl_8052AAD0.mCurAudioNumber <= 1) {
                        decodedTexture = fn_8042E2C4(0);
                        lbl_8052AAD0.mVideoDecodeCount--;
                        lbl_8052AAD0.mCurVideoNumber++;
                    } else {
                        lbl_8052AAD0.mInternalState = 2;
                    }
                } else {
                    decodedTexture = fn_8042E2C4(0);
                }
            } else {
                lbl_8052AAD0.mRetraceCount = -1;
            }
        } else {
            if (lbl_8052AAD0.mRetraceCount == 1) {
                lbl_8052AAD0.mInternalState = 2;
            }
            if (fn_80428F74()) {
                if (lbl_8052AAD0.mAudioExist) {
                    if (lbl_8052AAD0.mCurVideoNumber - lbl_8052AAD0.mCurAudioNumber <= 1) {
                        decodedTexture = fn_8042E2C4(0);
                        lbl_8052AAD0.mVideoDecodeCount--;
                        lbl_8052AAD0.mCurVideoNumber++;
                    }
                } else {
                    decodedTexture = fn_8042E2C4(0);
                }
            }
        }

        if (decodedTexture != NULL && decodedTexture != (THPTextureSet*)-1) {
            if (lbl_8052AAD0.mDispTextureSet != NULL) {
                fn_80429894(lbl_8052AAD0.mDispTextureSet);
            }
            lbl_8052AAD0.mDispTextureSet = decodedTexture;
        }

        if (!(lbl_8052AAD0.mPlayFlag & 1)) {
            if (lbl_8052AAD0.mAudioExist) {
                frame = lbl_8052AAD0.mCurAudioNumber + lbl_8052AAD0.mInitReadFrame;
                if (frame == lbl_8052AAD0.mNumFrames && lbl_8052AAD0.mPlayAudioBuffer == NULL) {
                    lbl_8052AAD0.mState = lbl_8052AAD0.mInternalState = 3;
                }
            } else {
                if (lbl_8052AAD0.mDispTextureSet != NULL) {
                    frame = lbl_8052AAD0.mDispTextureSet->mFrameNumber + lbl_8052AAD0.mInitReadFrame;
                } else {
                    frame = lbl_8052AAD0.mInitReadFrame - 1;
                }
                if (frame == lbl_8052AAD0.mNumFrames - 1 && decodedTexture == NULL) {
                    lbl_8052AAD0.mState = lbl_8052AAD0.mInternalState = 3;
                }
            }
        }
    }
}

u32 VIGetTvFormat(void);
u8 fn_80428F74(void) {
    s32 frameRate;

    if (lbl_8052AAD0.mVideoInfo.mVideoType & 1) {
        if (fn_8004D1EC() == 0) {
            return TRUE;
        }
    } else if (lbl_8052AAD0.mVideoInfo.mVideoType & 2) {
        if (fn_8004D1EC() == 1) {
            return TRUE;
        }
    } else {
        frameRate = lbl_8052AAD0.mFrameRate * 100.0f;
        if (VIGetTvFormat() == 1) {
            lbl_8052AAD0.mCurCount = lbl_8052AAD0.mRetraceCount * frameRate / 5000;
        } else {
            lbl_8052AAD0.mCurCount = lbl_8052AAD0.mRetraceCount * frameRate / 5994;
        }
        if (lbl_8052AAD0.mPrevCount != lbl_8052AAD0.mCurCount) {
            lbl_8052AAD0.mPrevCount = lbl_8052AAD0.mCurCount;
            return TRUE;
        }
    }
    return FALSE;
}

u8 fn_804290B4(void) {
    if (lbl_8052AAD0.mVideoInfo.mVideoType & 1) {
        if (fn_8004D1EC() == 0) {
            return TRUE;
        }
    } else if (lbl_8052AAD0.mVideoInfo.mVideoType & 2) {
        if (fn_8004D1EC() == 1) {
            return TRUE;
        }
    } else {
        return TRUE;
    }
    return FALSE;
}

void fn_80429120(void) {
    s32 i;

    if (!lbl_8052AAD0.mOnMemory) {
        for (i = 0; i < 10; i++) {
            fn_8042E4C4(&lbl_8052AAD0.mReadBuffer[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        fn_8042E2EC(&lbl_8052AAD0.mTextureSet[i]);
    }
    if (lbl_8052AAD0.mAudioExist) {
        for (i = 0; i < 3; i++) {
            fn_8042E33C(&lbl_8052AAD0.mAudioBuffer[i]);
        }
    }
    fn_80042EBC(&lbl_8052ACE0, &lbl_8053AE8C, 1);
}

BOOL fn_804291F0(u8* buffer) {
    u32 i;
    u8* ptr;
    u32 ySize;
    u32 uvSize;

    if (lbl_8052AAD0.mOpen && lbl_8052AAD0.mState == 0) {
        if (lbl_8052AAD0.mOnMemory) {
            lbl_8052AAD0.mMovieData = buffer;
            ptr = buffer + lbl_8052AAD0.mMovieDataSize;
        } else {
            ptr = buffer;
            for (i = 0; i < 10; i++) {
                lbl_8052AAD0.mReadBuffer[i].mPtr = ptr;
                ptr += OSRoundUp32B(lbl_8052AAD0.mBufSize);
            }
        }

        ySize = OSRoundUp32B(lbl_8052AAD0.mVideoInfo.mXSize * lbl_8052AAD0.mVideoInfo.mYSize);
        uvSize = OSRoundUp32B(lbl_8052AAD0.mVideoInfo.mXSize * lbl_8052AAD0.mVideoInfo.mYSize / 4);

        for (i = 0; i < 3; i++) {
            lbl_8052AAD0.mTextureSet[i].mYTexture = ptr;
            DCInvalidateRange(ptr, ySize);
            ptr += ySize;
            lbl_8052AAD0.mTextureSet[i].mUTexture = ptr;
            DCInvalidateRange(ptr, uvSize);
            ptr += uvSize;
            lbl_8052AAD0.mTextureSet[i].mVTexture = ptr;
            DCInvalidateRange(ptr, uvSize);
            ptr += uvSize;
        }

        if (lbl_8052AAD0.mAudioExist) {
            for (i = 0; i < 3; i++) {
                lbl_8052AAD0.mAudioBuffer[i].mBuffer = (s16*)ptr;
                lbl_8052AAD0.mAudioBuffer[i].mCurPtr = (s16*)ptr;
                lbl_8052AAD0.mAudioBuffer[i].mValidSample = 0;
                ptr += OSRoundUp32B(lbl_8052AAD0.mAudioMaxSamples * 4);
            }
        }

        lbl_8052AAD0.mThpWork = ptr;
        return TRUE;
    }
    return FALSE;
}

BOOL fn_80429400(void) {
    if (lbl_8052AAD0.mOpen && lbl_8052AAD0.mState == 0) {
        lbl_8052AAD0.mOpen = FALSE;
        fn_8004853C(&lbl_8052AAD0.mFileInfo);
        return TRUE;
    }
    return FALSE;
}

u8 fn_80429454(const char* fileName, u8 onMemory) {
    s32 offset;
    u32 i;

    if (!lbl_8053AE88) {
        return FALSE;
    }
    if (lbl_8052AAD0.mOpen) {
        return FALSE;
    }

    memset(&lbl_8052AAD0.mVideoInfo, 0, sizeof(THPVideoInfo));
    memset(&lbl_8052AAD0.mAudioInfo, 0, sizeof(THPAudioInfo));

    if (!fn_80048474(fileName, &lbl_8052AAD0.mFileInfo)) {
        return FALSE;
    }

    if (fn_80048874(&lbl_8052AAD0.mFileInfo, lbl_8052ACA0, 0x40, 0, 2) < 0) {
        fn_8004853C(&lbl_8052AAD0.mFileInfo);
        return FALSE;
    }
    memcpy(lbl_8052AAD0.mMagic, lbl_8052ACA0, THP_HEADER_SIZE);

    if (fn_8006D828(lbl_8052AAD0.mMagic, lbl_80543ABC) != 0) {
        fn_8004853C(&lbl_8052AAD0.mFileInfo);
        return FALSE;
    }
    if (lbl_8052AAD0.mVersion != THP_VERSION) {
        fn_8004853C(&lbl_8052AAD0.mFileInfo);
        return FALSE;
    }

    offset = lbl_8052AAD0.mCompInfoDataOffsets;
    if (fn_80048874(&lbl_8052AAD0.mFileInfo, lbl_8052ACA0, 0x20, offset, 2) < 0) {
        fn_8004853C(&lbl_8052AAD0.mFileInfo);
        return FALSE;
    }
    memcpy(&lbl_8052AAD0.mCompInfo, lbl_8052ACA0, sizeof(THPFrameCompInfo));
    offset += sizeof(THPFrameCompInfo);

    lbl_8052AAD0.mAudioExist = FALSE;
    for (i = 0; i < lbl_8052AAD0.mCompInfo.mNumComponents; i++) {
        switch (lbl_8052AAD0.mCompInfo.mFrameComp[i]) {
        case 0: // video
            if (fn_80048874(&lbl_8052AAD0.mFileInfo, lbl_8052ACA0, 0x20, offset, 2) < 0) {
                fn_8004853C(&lbl_8052AAD0.mFileInfo);
                return FALSE;
            }
            memcpy(&lbl_8052AAD0.mVideoInfo, lbl_8052ACA0, sizeof(THPVideoInfo));
            offset += sizeof(THPVideoInfo);
            break;
        case 1: // audio
            if (fn_80048874(&lbl_8052AAD0.mFileInfo, lbl_8052ACA0, 0x20, offset, 2) < 0) {
                fn_8004853C(&lbl_8052AAD0.mFileInfo);
                return FALSE;
            }
            memcpy(&lbl_8052AAD0.mAudioInfo, lbl_8052ACA0, sizeof(THPAudioInfo));
            offset += sizeof(THPAudioInfo);
            lbl_8052AAD0.mAudioExist = TRUE;
            break;
        default:
            return FALSE;
        }
    }

    lbl_8052AAD0.mInternalState = 0;
    lbl_8052AAD0.mState = 0;
    lbl_8052AAD0.mPlayFlag = 0;
    lbl_8052AAD0.mOnMemory = onMemory;
    lbl_8052AAD0.mOpen = TRUE;
    lbl_8052AAD0.mCurVolume = lbl_80543AAC;
    lbl_8052AAD0.mTargetVolume = lbl_80543AAC;
    lbl_8052AAD0.mRampCount = 0;
    return TRUE;
}

void fn_80429748(void) {
    LCDisable();
    fn_804298C4();
    lbl_8053AE88 = FALSE;
    lbl_8052AAD0.mDvdError = 0;
    lbl_8052AAD0.mVideoError = 0;
}

u8 fn_80429784(s32 audioSystem) {
    BOOL level;

    memset(&lbl_8052AAD0, 0, sizeof(THPPlayer));
    fn_80041168();
    fn_80042EBC(&lbl_8052AD00, lbl_8052AD20, 3);
    if (!fn_8042B148()) {
        return FALSE;
    }
    level = OSDisableInterrupts();
    lbl_8053AEA0 = audioSystem;
    lbl_8053AE94 = 0;
    lbl_8053AE98 = NULL;
    lbl_8053AE9C = NULL;
    fn_804298EC();
    OSRestoreInterrupts(level);
    if (lbl_8053AEA0 == 0) {
        memset(lbl_8052AD40, 0, sizeof(lbl_8052AD40));
        fn_80040F90(lbl_8052AD40, sizeof(lbl_8052AD40));
    }
    lbl_8053AE88 = TRUE;
    return TRUE;
}

#pragma use_lmw_stmw reset

OSMessage fn_80429850(void) {
    OSMessage textureSet;

    if (fn_80042FE4(&lbl_8052AD00, &textureSet, 0) == TRUE) {
        return textureSet;
    }
    return NULL;
}

void fn_80429894(OSMessage textureSet) {
    fn_80042F1C(&lbl_8052AD00, textureSet, 0);
}

void fn_804298C4(void) {
    fn_8002A1E4(NULL, 0);
}

void fn_804298EC(void) {
    fn_8002A1E4(fn_80429918, 3);
}

s16* fn_80429918(s32 numSamples) {
    BOOL level;

    if (!lbl_8052AAD0.mOpen || lbl_8052AAD0.mInternalState != 2 || !lbl_8052AAD0.mAudioExist) {
        return NULL;
    }
    level = OSEnableInterrupts();
    lbl_8053AE94 ^= 1;
    fn_804299C0(lbl_8052AD40[lbl_8053AE94], NULL, numSamples);
    OSRestoreInterrupts(level);
    return lbl_8052AD40[lbl_8053AE94];
}

void fn_804299C0(s16* destination, s16* source, u32 sample) {
    u32 sampleNum;
    u32 requestSample;
    u32 i;
    s32 mix;
    s16* dst;
    s16* src;
    u16 attenuation;

    if (lbl_8052AAD0.mOpen && lbl_8052AAD0.mInternalState == 2 && lbl_8052AAD0.mAudioExist) {
        requestSample = sample;
        dst = destination;

        while (TRUE) {
            if (lbl_8052AAD0.mPlayAudioBuffer == NULL) {
                if ((lbl_8052AAD0.mPlayAudioBuffer = fn_8042E314(0)) == NULL) {
                    memset(dst, 0, requestSample * 4);
                    break;
                }
                lbl_8052AAD0.mCurAudioNumber++;
            }

            if (lbl_8052AAD0.mPlayAudioBuffer->mValidSample != 0) {
                if (lbl_8052AAD0.mPlayAudioBuffer->mValidSample >= requestSample) {
                    sampleNum = requestSample;
                } else {
                    sampleNum = lbl_8052AAD0.mPlayAudioBuffer->mValidSample;
                }

                src = lbl_8052AAD0.mPlayAudioBuffer->mCurPtr;

                for (i = 0; i < sampleNum; i++) {
                    if (lbl_8052AAD0.mRampCount != 0) {
                        lbl_8052AAD0.mRampCount--;
                        lbl_8052AAD0.mCurVolume += lbl_8052AAD0.mDeltaVolume;
                    } else {
                        lbl_8052AAD0.mCurVolume = lbl_8052AAD0.mTargetVolume;
                    }

                    attenuation = lbl_804B14C0[(s32)lbl_8052AAD0.mCurVolume];

                    mix = 0.7f * ((attenuation * src[0]) >> 15);
                    if (mix < -32768) {
                        mix = -32768;
                    }
                    if (mix > 32767) {
                        mix = 32767;
                    }
                    dst[0] = mix;

                    mix = 0.7f * ((attenuation * src[1]) >> 15);
                    if (mix < -32768) {
                        mix = -32768;
                    }
                    if (mix > 32767) {
                        mix = 32767;
                    }
                    dst[1] = mix;

                    dst += 2;
                    src += 2;
                }

                requestSample -= sampleNum;
                lbl_8052AAD0.mPlayAudioBuffer->mValidSample -= sampleNum;
                lbl_8052AAD0.mPlayAudioBuffer->mCurPtr = src;

                if (lbl_8052AAD0.mPlayAudioBuffer->mValidSample == 0) {
                    fn_8042E33C(lbl_8052AAD0.mPlayAudioBuffer);
                    lbl_8052AAD0.mPlayAudioBuffer = NULL;
                }

                if (requestSample == 0) {
                    break;
                }
            }
        }
    } else {
        memset(destination, 0, sample * 4);
    }
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80429BE4(void* yImage, void* uImage, void* vImage, s16 x, s16 y, s16 textureWidth, s16 textureHeight,
                            s16 polygonWidth, s16 polygonHeight) {
    GXTexObj yTexture;
    GXTexObj uTexture;
    GXTexObj vTexture;

    fn_8005D6E0(&yTexture, yImage, textureWidth, textureHeight, 1, 0, 0, 0);
    fn_8005D974(&yTexture, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_8005DC74(&yTexture, 0);

    fn_8005D6E0(&uTexture, uImage, textureWidth >> 1, textureHeight >> 1, 1, 0, 0, 0);
    fn_8005D974(&uTexture, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_8005DC74(&uTexture, 1);

    fn_8005D6E0(&vTexture, vImage, textureWidth >> 1, textureHeight >> 1, 1, 0, 0, 0);
    fn_8005D974(&vTexture, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_8005DC74(&vTexture, 2);

    fn_8005C24C(0x80, 7, 4); /* GX_QUADS, GX_VTXFMT7 */
    fn_80429DF4(x, y, 0);
    fn_80429DE4(0, 0);
    fn_80429DF4(x + polygonWidth, y, 0);
    fn_80429DE4(1, 0);
    fn_80429DF4(x + polygonWidth, y + polygonHeight, 0);
    fn_80429DE4(1, 1);
    fn_80429DF4(x, y + polygonHeight, 0);
    fn_80429DE4(0, 1);
    fn_80429DE0();
}
#pragma use_lmw_stmw reset

extern "C" inline void fn_80429DE0(void) {

}

extern "C" inline void fn_80429DE4(s16 s, s16 t) {
    GXWGFifo.s16 = s;
    GXWGFifo.s16 = t;
}

extern "C" inline void fn_80429DF4(s16 x, s16 y, s16 z) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
    GXWGFifo.s16 = z;
}
#pragma cplusplus reset

void fn_8042A2A4(s32 dstCoord, s32 func, s32 srcParam, u32 mtx) {
    fn_8005B6BC(dstCoord, func, srcParam, mtx, FALSE, GX_PTIDENTITY);
}

void fn_8042A2CC(void) {
    M2C_UNK fn_8005B93C(M2C_UNK);
    M2C_UNK fn_8005D3C8(M2C_UNK);
    M2C_UNK fn_8005E9E0(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EDE8(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EE30(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EF80(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005F11C(M2C_UNK);
    M2C_UNK fn_8005F48C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005F538(M2C_UNK, M2C_UNK, M2C_UNK);
    fn_8005F538(1, 7, 0);
    fn_8005F48C(0, 1, 0, 0xF);
    fn_8005B93C(1);
    fn_8005D3C8(0);
    fn_8005F11C(1);
    fn_8005EF80(0, 0, 0, 0xFF);
    fn_8005E9E0(0, 3);
    fn_8005EDE8(0, 0, 0);
    fn_8005EDE8(1, 0, 0);
    fn_8005EDE8(2, 0, 0);
    fn_8005EDE8(3, 0, 0);
    fn_8005EE30(0, 0, 1, 2, 3);
    fn_8005EE30(1, 0, 0, 0, 3);
    fn_8005EE30(2, 1, 1, 1, 3);
    fn_8005EE30(3, 2, 2, 2, 3);
}

void fn_8042A3E4(THPAudioDecode* self) {
    if (self->mThreadCreated) {
        OSCancelThread(&self->mThread);
        self->mThreadCreated = FALSE;
    }
}

void fn_8042A428(THPAudioDecode* self) {
    if (self->mThreadCreated) {
        fn_80045D44(&self->mThread);
    }
}

BOOL fn_8042A458(THPAudioDecode* self, s32 priority, void* param) {
    if (param != NULL) {
        if (!fn_8004581C(&self->mThread, fn_8042E514, param, self->mStack + sizeof(self->mStack),
                         sizeof(self->mStack), priority, 1)) {
            return FALSE;
        }
    } else {
        if (!fn_8004581C(&self->mThread, fn_8042E4EC, NULL, self->mStack + sizeof(self->mStack),
                         sizeof(self->mStack), priority, 1)) {
            return FALSE;
        }
    }
    fn_80042EBC(&self->mFreeAudioBufferQueue, self->mFreeAudioBufferMessage, 3);
    fn_80042EBC(&self->mDecodedAudioBufferQueue, self->mDecodedAudioBufferMessage, 3);
    self->mThreadCreated = TRUE;
    return TRUE;
}

void* fn_8042A534(THPAudioDecode* self, void* ptr) {
    THPReadBuffer readBuffer;
    s32 readSize;
    s32 nextSize;
    s32 readFrame;
    u32 frame;

    readSize = lbl_8052AAD0.mInitReadSize;
    readBuffer.mPtr = ptr;

    for (readFrame = 0;; readFrame++) {
        readBuffer.mFrameNumber = readFrame;
        fn_8042E53C(&readBuffer);
        frame = (readFrame + lbl_8052AAD0.mInitReadFrame) % lbl_8052AAD0.mNumFrames;
        if (frame == lbl_8052AAD0.mNumFrames - 1) {
            if (lbl_8052AAD0.mPlayFlag & 1) {
                readSize = *(s32*)readBuffer.mPtr;
                readBuffer.mPtr = lbl_8052AAD0.mMovieData;
            } else {
                fn_80045FCC(&self->mThread);
            }
        } else {
            nextSize = *(s32*)readBuffer.mPtr;
            readBuffer.mPtr += readSize;
            readSize = nextSize;
        }
    }
}

void* fn_8042A5E0(THPAudioDecode* self, void* param) {
    THPReadBuffer* readBuffer;

    while (TRUE) {
        readBuffer = fn_8042E58C();
        fn_8042E53C(readBuffer);
        fn_8042E564(readBuffer);
    }
}

void fn_8042A608(THPAudioDecode* self, THPReadBuffer* readBuffer) {
    THPAudioBuffer* audioBuffer;
    u32* offsets;
    u8* file;
    u32 i;

    offsets = (u32*)(readBuffer->mPtr + 8);
    file = readBuffer->mPtr + lbl_8052AAD0.mCompInfo.mNumComponents * 4 + 8;
    audioBuffer = fn_8042E5D8();

    for (i = 0; i < lbl_8052AAD0.mCompInfo.mNumComponents; i++) {
        switch (lbl_8052AAD0.mCompInfo.mFrameComp[i]) {
        case 1:
            audioBuffer->mValidSample =
                fn_8042DD54(audioBuffer->mBuffer, file + *offsets * lbl_8052AAD0.mCurAudioTrack, 0);
            audioBuffer->mCurPtr = audioBuffer->mBuffer;
            fn_8042E5B0(audioBuffer);
            return;
        }
        file += *offsets;
        offsets++;
    }
}

void fn_8042A6DC(THPAudioDecode* self, OSMessage audioBuffer) {
    fn_80042F1C(&self->mDecodedAudioBufferQueue, audioBuffer, 1);
}

OSMessage fn_8042A708(THPAudioDecode* self, s32 flags) {
    OSMessage audioBuffer;

    if (fn_80042FE4(&self->mDecodedAudioBufferQueue, &audioBuffer, flags) == TRUE) {
        return audioBuffer;
    }
    return NULL;
}

/* PushFreeAudioBuffer */
void fn_8042A74C(THPAudioDecode* self, OSMessage audioBuffer) {
    fn_80042F1C(&self->mFreeAudioBufferQueue, audioBuffer, 0);
}

/* PopFreeAudioBuffer */
OSMessage fn_8042A778(THPAudioDecode* self) {
    OSMessage audioBuffer;

    fn_80042FE4(&self->mFreeAudioBufferQueue, &audioBuffer, 1);
    return audioBuffer;
}

void dtor_80084580(void* ptr);
UnkStruct_8030ABFC* fn_8042A7AC(UnkStruct_8030ABFC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B15DC;
        lbl_8053AE84 = NULL;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* Constructor */
THPAudioDecode* fn_8042A7FC(THPAudioDecode* self) {
    self->vtable = lbl_804B15DC;
    lbl_8053AE84 = self;
    self->mThreadCreated = FALSE;
    return self;
}

void fn_8042A818(THPVideoDecode* self) {
    if (self->mThreadCreated) {
        OSCancelThread(&self->mThread);
        self->mThreadCreated = FALSE;
    }
}

void fn_8042A85C(THPVideoDecode* self) {
    if (self->mThreadCreated) {
        fn_80045D44(&self->mThread);
    }
}

/* CreateVideoDecodeThread */
BOOL fn_8042A88C(THPVideoDecode* self, s32 priority, void* param) {
    if (param != NULL) {
        if (!fn_8004581C(&self->mThread, fn_8042E624, param, self->mStack + sizeof(self->mStack),
                         sizeof(self->mStack), priority, 1)) {
            return FALSE;
        }
    } else {
        if (!fn_8004581C(&self->mThread, fn_8042E5FC, NULL, self->mStack + sizeof(self->mStack),
                         sizeof(self->mStack), priority, 1)) {
            return FALSE;
        }
    }
    fn_80042EBC(&self->mFreeTextureSetQueue, self->mFreeTextureSetMessage, VIDEO_DECODE_BUFFER_COUNT);
    fn_80042EBC(&self->mDecodedTextureSetQueue, self->mDecodedTextureSetMessage, VIDEO_DECODE_BUFFER_COUNT);
    self->mThreadCreated = TRUE;
    self->mFirst = TRUE;
    return TRUE;
}

void* fn_8042A970(THPVideoDecode* self, void* param) {
    THPReadBuffer readBuffer;
    s32 readSize;
    s32 nextSize;
    s32 readFrame;
    BOOL enabled;
    u32 frame;

    readSize = lbl_8052AAD0.mInitReadSize;
    readBuffer.mPtr = param;

    for (readFrame = 0;; readFrame++) {
        if (lbl_8052AAD0.mAudioExist) {
            while (lbl_8052AAD0.mVideoDecodeCount < 0) {
                enabled = OSDisableInterrupts();
                lbl_8052AAD0.mVideoDecodeCount++;
                OSRestoreInterrupts(enabled);
                frame = (readFrame + lbl_8052AAD0.mInitReadFrame) % lbl_8052AAD0.mNumFrames;
                if (frame == lbl_8052AAD0.mNumFrames - 1) {
                    if (!(lbl_8052AAD0.mPlayFlag & 1)) {
                        break;
                    }
                    readSize = *(s32*)readBuffer.mPtr;
                    readBuffer.mPtr = lbl_8052AAD0.mMovieData;
                } else {
                    nextSize = *(s32*)readBuffer.mPtr;
                    readBuffer.mPtr += readSize;
                    readSize = nextSize;
                }
                readFrame++;
            }
        }

        readBuffer.mFrameNumber = readFrame;
        fn_8042E64C(&readBuffer);
        frame = (readFrame + lbl_8052AAD0.mInitReadFrame) % lbl_8052AAD0.mNumFrames;
        if (frame == lbl_8052AAD0.mNumFrames - 1) {
            if (lbl_8052AAD0.mPlayFlag & 1) {
                readSize = *(s32*)readBuffer.mPtr;
                readBuffer.mPtr = lbl_8052AAD0.mMovieData;
            } else {
                fn_80045FCC(&self->mThread);
            }
        } else {
            nextSize = *(s32*)readBuffer.mPtr;
            readBuffer.mPtr += readSize;
            readSize = nextSize;
        }
    }
}

void* fn_8042AAA8(THPVideoDecode* self, void* param) {
    THPReadBuffer* readBuffer;
    BOOL enabled;
    u32 frame;

    while (TRUE) {
        if (lbl_8052AAD0.mAudioExist) {
            while (lbl_8052AAD0.mVideoDecodeCount < 0) {
                readBuffer = fn_8042E674();
                frame = (readBuffer->mFrameNumber + lbl_8052AAD0.mInitReadFrame) % lbl_8052AAD0.mNumFrames;
                if (frame == lbl_8052AAD0.mNumFrames - 1 && !(lbl_8052AAD0.mPlayFlag & 1)) {
                    fn_8042E64C(readBuffer);
                }
                fn_8042E4C4(readBuffer);
                enabled = OSDisableInterrupts();
                lbl_8052AAD0.mVideoDecodeCount++;
                OSRestoreInterrupts(enabled);
            }
        }

        if (lbl_8052AAD0.mAudioExist) {
            readBuffer = fn_8042E674();
        } else {
            readBuffer = fn_8042E58C();
        }
        fn_8042E64C(readBuffer);
        fn_8042E4C4(readBuffer);
    }
}

s32 fn_8042DA54(void* file, void* tileY, void* tileU, void* tileV, void* work);
void fn_8042E698(OSMessage textureSet);
OSMessage fn_8042E6C0(void);
#pragma use_lmw_stmw on
void fn_8042AB70(THPVideoDecode* self, THPReadBuffer* readBuffer) {
    THPTextureSet* textureSet;
    u32 i;
    u32* offsets;
    u8* file;
    BOOL enabled;

    offsets = (u32*)(readBuffer->mPtr + 8);
    file = readBuffer->mPtr + lbl_8052AAD0.mCompInfo.mNumComponents * 4 + 8;
    textureSet = fn_8042E6C0();

    for (i = 0; i < lbl_8052AAD0.mCompInfo.mNumComponents; i++) {
        switch (lbl_8052AAD0.mCompInfo.mFrameComp[i]) {
        case 0:
            lbl_8052AAD0.mVideoError = fn_8042DA54(file, textureSet->mYTexture, textureSet->mUTexture,
                                                   textureSet->mVTexture, lbl_8052AAD0.mThpWork);
            if (lbl_8052AAD0.mVideoError != 0) {
                if (self->mFirst) {
                    fn_80428C38(FALSE);
                    self->mFirst = FALSE;
                }
                fn_80045FCC(&self->mThread);
            }
            textureSet->mFrameNumber = readBuffer->mFrameNumber;
            fn_8042E698(textureSet);
            enabled = OSDisableInterrupts();
            lbl_8052AAD0.mVideoDecodeCount++;
            OSRestoreInterrupts(enabled);
            break;
        }
        file += *offsets;
        offsets++;
    }

    if (self->mFirst) {
        fn_80428C38(TRUE);
        self->mFirst = FALSE;
    }
}
#pragma use_lmw_stmw reset

void fn_8042ACA0(THPVideoDecode* self, OSMessage textureSet) {
    fn_80042F1C(&self->mDecodedTextureSetQueue, textureSet, 1);
}

OSMessage fn_8042ACCC(THPVideoDecode* self, s32 flags) {
    OSMessage textureSet;

    if (fn_80042FE4(&self->mDecodedTextureSetQueue, &textureSet, flags) == TRUE) {
        return textureSet;
    }
    return NULL;
}

void fn_8042AD10(THPVideoDecode* self, OSMessage textureSet) {
    fn_80042F1C(&self->mFreeTextureSetQueue, textureSet, 0);
}

OSMessage fn_8042AD3C(THPVideoDecode* self) {
    OSMessage textureSet;

    fn_80042FE4(&self->mFreeTextureSetQueue, &textureSet, 1);
    return textureSet;
}

extern u8 lbl_804B15E8[0x10];             /* vtable */
UnkStruct_8030ABFC* fn_8042AD70(UnkStruct_8030ABFC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B15E8;
        lbl_8053AE80 = NULL;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

THPAudioDecode* fn_8042ADC0(THPAudioDecode* self) {
    self->vtable = lbl_804B15E8;
    lbl_8053AE80 = self;
    self->mThreadCreated = FALSE;
    return self;
}

BOOL fn_8042ADDC(MovieOpenThread* self, s32 priority) {
    if (!fn_8004581C(&self->mThread, fn_8042E6E4, NULL, self->mStack + sizeof(self->mStack), sizeof(self->mStack),
                     priority, 1)) {
        return FALSE;
    }
    fn_80042EBC(&self->mFreeReadBufferQueue, self->mFreeReadBufferMessage, 10);
    fn_80042EBC(&self->mReadedBufferQueue, self->mReadedBufferMessage, 10);
    fn_80042EBC(&self->mReadedBufferQueue2, self->mReadedBufferMessage2, 10);
    self->mThreadCreated = TRUE;
    return TRUE;
}

#pragma use_lmw_stmw on
void* fn_8042AE74(MovieOpenThread* self, void* param) {
    THPReadBuffer* readBuffer;
    s32 offset;
    s32 readSize;
    s32 result;
    s32 readFrame;
    u32 frame;

    offset = lbl_8052AAD0.mInitOffset;
    readSize = lbl_8052AAD0.mInitReadSize;

    for (readFrame = 0;; readFrame++) {
        readBuffer = fn_8042E734();
        result = fn_80048874(&lbl_8052AAD0, readBuffer->mPtr, readSize, offset, 2);
        if (result != readSize) {
            if (result == -1) {
                lbl_8052AAD0.mDvdError = -1;
            }
            if (readFrame == 0) {
                fn_80428C38(FALSE);
            }
            fn_80045FCC(&self->mThread);
        }
        readBuffer->mFrameNumber = readFrame;
        fn_8042E70C(readBuffer);
        offset += readSize;
        readSize = fn_8042AF54((s32**)readBuffer);
        frame = (readFrame + lbl_8052AAD0.mInitReadFrame) % lbl_8052AAD0.mNumFrames;
        if (frame == lbl_8052AAD0.mNumFrames - 1) {
            if (lbl_8052AAD0.mPlayFlag & 1) {
                offset = lbl_8052AAD0.mMovieDataOffset;
            } else {
                fn_80045FCC(&self->mThread);
            }
        }
    }
}
#pragma use_lmw_stmw reset
s32 fn_8042AF54(s32** arg0) {
    return **arg0;
}

void fn_8042AF60(MovieOpenThread* self) {
    if (self->mThreadCreated) {
        OSCancelThread(&self->mThread);
        self->mThreadCreated = FALSE;
    }
}

void fn_8042AFA4(MovieOpenThread* self) {
    if (self->mThreadCreated) {
        fn_80045D44(&self->mThread);
    }
}

void fn_8042AFD4(MovieOpenThread* self, OSMessage readBuffer) {
    fn_80042F1C(&self->mReadedBufferQueue2, readBuffer, 1);
}

OSMessage fn_8042AFFC(MovieOpenThread* self) {
    OSMessage readBuffer;

    fn_80042FE4(&self->mReadedBufferQueue2, &readBuffer, 1);
    return readBuffer;
}

void fn_8042B02C(MovieOpenThread* self, OSMessage readBuffer) {
    fn_80042F1C(&self->mFreeReadBufferQueue, readBuffer, 1);
}

OSMessage fn_8042B054(MovieOpenThread* self) {
    OSMessage readBuffer;

    fn_80042FE4(&self->mFreeReadBufferQueue, &readBuffer, 1);
    return readBuffer;
}

void fn_8042B084(MovieOpenThread* self, OSMessage readBuffer) {
    fn_80042F1C(&self->mReadedBufferQueue, readBuffer, 1);
}

OSMessage fn_8042B0AC(MovieOpenThread* self) {
    OSMessage readBuffer;

    fn_80042FE4(&self->mReadedBufferQueue, &readBuffer, 1);
    return readBuffer;
}

extern u8 lbl_804B15F4[0x10];             /* vtable */
UnkStruct_8030ABFC* fn_8042B0DC(UnkStruct_8030ABFC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B15F4;
        lbl_8053AE7C = NULL;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

THPAudioDecode* fn_8042B12C(THPAudioDecode* self) {
    self->vtable = lbl_804B15F4;
    lbl_8053AE7C = self;
    self->mThreadCreated = FALSE;
    return self;
}

u8 fn_8042B148(void) {
    u8* base;

    base = (u8*)(0xE000 << 16);
    lbl_8052AAA0[0] = base;
    base += 0x2000;
    lbl_8052AAA0[1] = base;
    base += 0x800;
    lbl_8052AAA0[2] = base;

    base = (u8*)(0xE000 << 16);
    lbl_8052AAAC[0] = base;
    base += 0x2800;
    lbl_8052AAAC[1] = base;
    base += 0xA00;
    lbl_8052AAAC[2] = base;

    fn_8042B1A8();
    lbl_8053AE78 = TRUE;
    return TRUE;
}

#pragma use_lmw_stmw on
void fn_8042B1DC(void) {
    u8 cl_num;
    u32 x_pos;
    THPComponent* comp;
    u32 x;

    x = lbl_8053AE74->xPixelSize;
    fn_80041298(3);

    for (cl_num = 0; cl_num < lbl_8053AE74->unk_0x696; cl_num++) {
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[0]);
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[1]);
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[2]);
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[3]);
        fn_8042C1CC(lbl_8053AE74, lbl_8052AAB8[4]);
        fn_8042BD84(lbl_8053AE74, lbl_8052AAB8[5]);

        comp = &lbl_8053AE74->components[0];
        lbl_8053AE44 = lbl_8052AAAC[0];
        lbl_8053AE60 = x;
        lbl_8053AE64 = lbl_8053AE74->quantTabs[comp->quantizationTableSelector];
        x_pos = (u32)(cl_num * 16);
        fn_8042B8DC(lbl_8052AAB8[0], x_pos);
        fn_8042B8DC(lbl_8052AAB8[1], x_pos + 8);
        fn_8042B430(lbl_8052AAB8[2], x_pos);
        fn_8042B430(lbl_8052AAB8[3], x_pos + 8);

        comp = &lbl_8053AE74->components[1];
        lbl_8053AE44 = lbl_8052AAAC[1];
        lbl_8053AE60 = x / 2;
        lbl_8053AE64 = lbl_8053AE74->quantTabs[comp->quantizationTableSelector];
        x_pos /= 2;
        fn_8042B8DC(lbl_8052AAB8[4], x_pos);

        comp = &lbl_8053AE74->components[2];
        lbl_8053AE44 = lbl_8052AAAC[2];
        lbl_8053AE64 = lbl_8053AE74->quantTabs[comp->quantizationTableSelector];
        fn_8042B8DC(lbl_8052AAB8[5], x_pos);

        if (lbl_8053AE74->RST) {
            lbl_8053AE74->currMCU--;
            if (lbl_8053AE74->currMCU == 0) {
                lbl_8053AE74->currMCU = lbl_8053AE74->nMCU;
                lbl_8053AE74->cnt = 1 + ((lbl_8053AE74->cnt + 6) & 0xFFFFFFF8);
                if (lbl_8053AE74->cnt > 32) {
                    lbl_8053AE74->cnt = 33;
                }
                lbl_8053AE74->components[0].predDC = 0;
                lbl_8053AE74->components[1].predDC = 0;
                lbl_8053AE74->components[2].predDC = 0;
            }
        }
    }

    fn_800411EC(lbl_8053AE74->dLC[0], lbl_8052AAAC[0], (4 * 64) * (x / 16));
    fn_800411EC(lbl_8053AE74->dLC[1], lbl_8052AAAC[1], 64 * (x / 16));
    fn_800411EC(lbl_8053AE74->dLC[2], lbl_8052AAAC[2], 64 * (x / 16));

    lbl_8053AE74->dLC[0] += (4 * 64) * (x / 16);
    lbl_8053AE74->dLC[1] += 64 * (x / 16);
    lbl_8053AE74->dLC[2] += 64 * (x / 16);
}
#pragma use_lmw_stmw reset

void fn_8042BD84(THPFileInfo* info, s16* block) {
    s32 k;
    s32 t;
    s32 diff;
    s32 rrrr;
    s32 ssss;
    s32 cnt1;
    s32 tmp;
    s32 cnt33;
    u32 cnt;
    u32 cb;
    u32 v;
    u32* file;

    __dcbz(block, 0);
    t = fn_8042BF54(info, lbl_8053AE28);
    __dcbz(block, 32);
    diff = 0;
    __dcbz(block, 64);

    if (t != 0) {
        cnt = info->cnt;
        cnt33 = 33 - cnt;
        cb = info->currByte;
        tmp = t - cnt33;
        cnt1 = cnt - 1;

        if (tmp <= 0) {
            v = cnt + t;
            cnt = cb << cnt1;
            info->cnt = v;
            v = 32 - t;
            diff = cnt >> v;
        } else {
            v = cb << cnt1;
            file = (u32*)info->file;
            cb = *++file;
            tmp++;
            info->currByte = cb;
            cb >>= cnt33;
            v = cb + v;
            info->file = (u8*)file;
            info->cnt = tmp;
            tmp = 32 - t;
            diff = v >> tmp;
        }

        if (__cntlzw((s16)diff) > 32 - t) {
            v = -1 << t;
            diff = v + diff;
            diff = (s16)(diff + 1);
        }
    }

    __dcbz(block, 96);
    block[0] = info->components[2].predDC += diff;

    for (k = 1; k < 64; k++) {
        ssss = fn_8042BF54(info, lbl_8053AE34);
        rrrr = ssss >> 4;
        ssss &= 15;

        if (ssss != 0) {
            k += rrrr;
            cnt = info->cnt;
            cnt33 = 33 - cnt;
            cb = info->currByte;
            tmp = ssss - cnt33;
            cnt1 = cnt - 1;

            if (tmp <= 0) {
                v = cnt + ssss;
                cnt = cb << cnt1;
                info->cnt = v;
                v = 32 - ssss;
                rrrr = cnt >> v;
            } else {
                v = cb << cnt1;
                file = (u32*)info->file;
                cb = *++file;
                tmp++;
                info->currByte = cb;
                cb >>= cnt33;
                v = cb + v;
                info->file = (u8*)file;
                info->cnt = tmp;
                tmp = 32 - ssss;
                rrrr = v >> tmp;
            }

            if (__cntlzw(rrrr) > 32 - ssss) {
                v = -1 << ssss;
                rrrr = v + rrrr;
                rrrr = rrrr + 1;
            }
            block[lbl_8048F270[k]] = rrrr;
        } else {
            if (rrrr != 15) {
                break;
            }
            k += 15;
        }
    }
}

s32 fn_8042BF54(THPFileInfo* info, THPHuffmanTab* h) {
    u32* file;
    s32* maxCode;
    s32 code;
    u32 cb;
    s32 cnt;
    s32 tmp;
    u8* increment;
    s32 bit;
    s32 max;

    cnt = info->cnt;
    increment = h->increment;
    cb = info->currByte;
    tmp = cnt + 4;
    code = __rlwnm(cb, tmp, 27, 31);

    if (cnt <= 28) {
        tmp = h->quick[code];
        bit = increment[code];
        if (tmp != 0xFF) {
            cnt += bit;
            info->cnt = cnt;
            return tmp;
        }

        maxCode = &h->maxCode[5];
        tmp = 5;
        cnt += 5;
        do {
            code <<= 1;
            if (cnt != 33) {
                bit = __rlwnm(cb, cnt, 31, 31);
                max = *++maxCode;
                code |= bit;
                cnt++;
            } else {
                file = (u32*)info->file;
                cnt = 1;
                cb = *++file;
                max = *++maxCode;
                code = (code & ~1) | (cb >> 31);
                info->file = (u8*)file;
                info->currByte = cb;
                while (cnt++, tmp++, code > max) {
                    code <<= 1;
                    bit = __rlwnm(cb, cnt, 31, 31);
                    max = *++maxCode;
                    code |= bit;
                }
                break;
            }
            tmp++;
        } while (code > max);

        info->cnt = cnt;
        return (h->Vij + h->valPtr[tmp])[code];
    }

    file = (u32*)info->file;
    if (cnt != 33) {
        tmp = __rlwnm(cb, tmp, 27, 31);
        if (cnt != 32) {
            code = h->quick[tmp];
            bit = increment[tmp];
            tmp = cnt + bit;
            if (code != 0xFF) {
                info->cnt = tmp;
                if (tmp <= 33) {
                    return code;
                }
            }

            // the code goes on in the next word
            tmp = cb & ~(-1 << (33 - cnt));
            maxCode = h->maxCode;
            file = (u32*)info->file;
            max = 33 - cnt;
            cb = *++file;
            cnt = max + 1;
            tmp <<= 1;
            info->file = (u8*)file;
            maxCode += max;
            tmp = (tmp & ~1) | (cb >> 31);
            info->currByte = cb;
            code = 2;
            max = *++maxCode;
            while (bit = __rlwnm(cb, code, 31, 31), tmp > max) {
                tmp <<= 1;
                max = *++maxCode;
                tmp += bit;
                code++;
                cnt++;
            }
            info->cnt = code;
            return (h->Vij + h->valPtr[cnt])[tmp];
        }

        cb = *++file;
        info->file = (u8*)file;
        tmp = (tmp & ~0xF) | (cb >> 28);
        code = h->quick[tmp];
        bit = increment[tmp];
        info->currByte = cb;
        info->cnt = bit;
        if (code != 0xFF) {
            return code;
        }

        code = tmp << 27;
        maxCode = &h->maxCode[5];
        code = (code & 0x80000000) | (cb >> 1);
        cnt = 5;
        do {
            max = *++maxCode;
            tmp = (u32)code >> (31 - cnt);
            cnt++;
        } while (tmp > max);
        info->cnt = cnt;
    } else {
        cb = *++file;
        info->file = (u8*)file;
        tmp = cb >> 27;
        cnt = h->quick[tmp];
        bit = increment[tmp];
        info->currByte = cb;
        bit++;
        if (cnt != 0xFF) {
            info->cnt = bit;
            return cnt;
        }

        cnt = 5;
        do {
            tmp = cb >> (31 - cnt);
            cnt++;
        } while (tmp > h->maxCode[cnt]);
        info->cnt = cnt + 1;
    }
    return (h->Vij + h->valPtr[cnt])[tmp];
}

extern THPHuffmanTab* lbl_8053AE24;
extern THPHuffmanTab* lbl_8053AE30;
extern const u8 lbl_8048F270[];
s32 fn_8042BF54(THPFileInfo* info, THPHuffmanTab* h);
#pragma scheduling off
void fn_8042C1CC(THPFileInfo* info, s16* block) {
    s32 k;
    s32 t;
    u32 diff;

    __dcbz(block, 0);
    t = fn_8042BF54(info, lbl_8053AE24);
    __dcbz(block, 32);
    diff = 0;
    __dcbz(block, 64);

    if (t) {
        u32 v;
        u32 cnt1;
        s32 tmp;
        s32 code;
        u32 cnt;
        u32 cb;
        u32* file;

        cnt = info->cnt;
        code = 33 - cnt;
        cb = info->currByte;
        tmp = t - code;
        cnt1 = cnt - 1;
        if (tmp <= 0) {
            v = cnt + t;
            cnt = cb << cnt1;
            info->cnt = v;
            diff = cnt >> (32 - t);
        } else {
            v = cb << cnt1;
            file = (u32*)info->file;
            cb = *++file;
            tmp++;
            info->currByte = cb;
            cb >>= code;
            v = cb + v;
            info->file = (u8*)file;
            info->cnt = tmp;
            diff = v >> (32 - t);
        }
        if (__cntlzw((s16)diff) > 32 - t) {
            diff = (s16)(diff + ((-1 << t) + 1));
        }
    }
    __dcbz(block, 96);
    block[0] = info->components[1].predDC += diff;

    for (k = 1; k < 64; k++) {
        s32 ssss = fn_8042BF54(info, lbl_8053AE30);
        s32 rrrr = ssss >> 4;

        ssss &= 15;
        if (ssss) {
            u32 v;
            u32 cnt1;
            s32 tmp;
            s32 code;
            u32 cnt;
            u32 cb;
            u32* file;

            k += rrrr;
            cnt = info->cnt;
            code = 33 - cnt;
            cb = info->currByte;
            tmp = ssss - code;
            cnt1 = cnt - 1;
            if (tmp <= 0) {
                v = cnt + ssss;
                cnt = cb << cnt1;
                info->cnt = v;
                cb = cnt >> (32 - ssss);
            } else {
                v = cb << cnt1;
                file = (u32*)info->file;
                cb = *++file;
                tmp++;
                info->currByte = cb;
                cb >>= code;
                v = cb + v;
                info->file = (u8*)file;
                info->cnt = tmp;
                cb = v >> (32 - ssss);
            }
            if (__cntlzw(cb) > 32 - ssss) {
                cb += (-1 << ssss) + 1;
            }
            block[lbl_8048F270[k]] = cb;
        } else {
            if (rrrr != 15) {
                break;
            }
            k += 15;
        }
    }
}

void fn_8042C39C(THPFileInfo* info, s16* block) {
    s32 t;
    s32 diff;

    __dcbz(block, 0);
    t = fn_8042BF54(info, lbl_8053AE20);
    __dcbz(block, 32);
    diff = 0;
    __dcbz(block, 64);

    if (t != 0) {
        u32 v;
        u32 cnt1;
        s32 tmp;
        s32 cnt33;
        u32 cnt;
        u32 cb;
        u32* file;

        cnt = info->cnt;
        cnt33 = 33 - cnt;
        cb = info->currByte;
        tmp = t - cnt33;
        cnt1 = cnt - 1;

        if (tmp <= 0) {
            v = cnt + t;
            cnt = cb << cnt1;
            info->cnt = v;
            diff = cnt >> (32 - t);
        } else {
            v = cb << cnt1;
            file = (u32*)info->file;
            cb = *++file;
            tmp++;
            info->currByte = cb;
            cb >>= cnt33;
            v = cb + v;
            info->file = (u8*)file;
            info->cnt = tmp;
            diff = v >> (32 - t);
        }

        if (__cntlzw((s16)diff) > 32 - t) {
            v = -1 << t;
            diff = v + diff;
            diff = (s16)(diff + 1);
        }
    }

    __dcbz(block, 96);
    block[0] = info->components[0].predDC += diff;

    {
        s32 k;
        s32 code;
        s32 ssss;
        s32 rrrr;
        s32 tmp;
        s32 n;
        s32* maxCode;
        u32* file;
        THPHuffmanTab* h = lbl_8053AE2C;
        s32 cnt = info->cnt;
        u8* increment = h->increment;
        u32 cb = info->currByte;

        for (k = 1; k < 64; k++) {
            n = cnt + 4;
            code = __rlwnm(cb, n, 27, 31);

            if (cnt <= 28) {
                ssss = h->quick[code];
                tmp = increment[code];
                if (ssss != 0xFF) {
                    cnt += tmp;
                } else {
                    maxCode = &h->maxCode[5];
                    n = 5;
                    cnt += 5;
                    do {
                        code <<= 1;
                        if (cnt == 33) {
                            file = (u32*)info->file;
                            cnt = 1;
                            cb = *++file;
                            code = (code & ~1) | (cb >> 31);
                            info->file = (u8*)file;
                            n++;
                            cnt++;
                            while (code > *++maxCode) {
                                code <<= 1;
                                code |= __rlwnm(cb, cnt, 31, 31);
                                cnt++;
                                n++;
                            }
                            break;
                        }
                        code |= __rlwnm(cb, cnt, 31, 31);
                        cnt++;
                        n++;
                    } while (code > *++maxCode);
                    ssss = (h->Vij + h->valPtr[n])[code];
                }
            } else if (cnt == 33) {
                file = (u32*)info->file;
                cb = *++file;
                info->file = (u8*)file;
                code = cb >> 27;
                ssss = h->quick[code];
                cnt = increment[code] + 1;
                if (ssss == 0xFF) {
                    n = 5;
                    do {
                        code = cb >> (31 - n);
                        n++;
                    } while (code > h->maxCode[n]);
                    cnt = n + 1;
                    ssss = (h->Vij + h->valPtr[n])[code];
                }
            } else if (cnt == 32) {
                file = (u32*)info->file;
                cb = *++file;
                info->file = (u8*)file;
                code = (code & ~0xF) | (cb >> 28);
                ssss = h->quick[code];
                cnt = increment[code];
                if (ssss == 0xFF) {
                    u32 bits = (code << 27) | (cb >> 1);

                    maxCode = &h->maxCode[5];
                    cnt = 5;
                    do {
                        code = bits >> (31 - cnt);
                        cnt++;
                    } while (code > *++maxCode);
                    ssss = (h->Vij + h->valPtr[cnt])[code];
                }
            } else {
                ssss = h->quick[code];
                tmp = cnt + increment[code];
                if (ssss != 0xFF && tmp <= 33) {
                    cnt = tmp;
                } else {
                    n = 33 - cnt;
                    code = cb & ~(-1 << n);
                    file = (u32*)info->file;
                    cb = *++file;
                    info->file = (u8*)file;
                    maxCode = &h->maxCode[n];
                    n++;
                    code = ((code << 1) & ~1) | (cb >> 31);
                    cnt = 2;
                    while (code > *++maxCode) {
                        code = (code << 1) + __rlwnm(cb, cnt, 31, 31);
                        cnt++;
                        n++;
                    }
                    ssss = (h->Vij + h->valPtr[n])[code];
                }
            }

            rrrr = ssss >> 4;
            ssss &= 15;

            if (ssss != 0) {
                s32 cnt33;
                u32 v;

                k += rrrr;
                cnt33 = 33 - cnt;
                tmp = ssss - cnt33;
                v = cb << (cnt - 1);

                if (tmp <= 0) {
                    cnt += ssss;
                    rrrr = v >> (32 - ssss);
                } else {
                    file = (u32*)info->file;
                    cb = *++file;
                    cnt = tmp + 1;
                    info->file = (u8*)file;
                    rrrr = ((cb >> cnt33) + v) >> (32 - ssss);
                }

                if (__cntlzw(rrrr) > 32 - ssss) {
                    v = -1 << ssss;
                    rrrr = v + rrrr;
                    rrrr = rrrr + 1;
                }
                block[lbl_8048F270[k]] = rrrr;
            } else {
                if (rrrr != 15) {
                    break;
                }
                k += 15;
            }
        }

        info->cnt = cnt;
        info->currByte = cb;
    }
}

#pragma scheduling reset

void fn_8042C79C(void) {
    u8 clNum;
    u32 xPos;
    THPComponent* comp;

    fn_80041298(3);

    for (clNum = 0; clNum < lbl_8053AE74->unk_0x696; clNum++) {
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[0]);
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[1]);
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[2]);
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[3]);
        fn_8042C1CC(lbl_8053AE74, lbl_8052AAB8[4]);
        fn_8042BD84(lbl_8053AE74, lbl_8052AAB8[5]);

        comp = &lbl_8053AE74->components[0];
        lbl_8053AE44 = lbl_8052AAAC[0];
        lbl_8053AE60 = 640;
        lbl_8053AE64 = lbl_8053AE74->quantTabs[comp->quantizationTableSelector];
        xPos = (u32)(clNum * 16);
        fn_8042B8DC(lbl_8052AAB8[0], xPos);
        fn_8042B8DC(lbl_8052AAB8[1], xPos + 8);
        fn_8042B430(lbl_8052AAB8[2], xPos);
        fn_8042B430(lbl_8052AAB8[3], xPos + 8);

        comp = &lbl_8053AE74->components[1];
        lbl_8053AE44 = lbl_8052AAAC[1];
        lbl_8053AE60 = 320;
        lbl_8053AE64 = lbl_8053AE74->quantTabs[comp->quantizationTableSelector];
        xPos /= 2;
        fn_8042B8DC(lbl_8052AAB8[4], xPos);

        comp = &lbl_8053AE74->components[2];
        lbl_8053AE44 = lbl_8052AAAC[2];
        lbl_8053AE64 = lbl_8053AE74->quantTabs[comp->quantizationTableSelector];
        fn_8042B8DC(lbl_8052AAB8[5], xPos);

        if (lbl_8053AE74->RST != 0) {
            lbl_8053AE74->currMCU--;
            if (lbl_8053AE74->currMCU == 0) {
                lbl_8053AE74->currMCU = lbl_8053AE74->nMCU;
                lbl_8053AE74->cnt = 1 + ((lbl_8053AE74->cnt + 6) & 0xFFFFFFF8);

                if (lbl_8053AE74->cnt > 32) {
                    lbl_8053AE74->cnt = 33;
                }

                lbl_8053AE74->components[0].predDC = 0;
                lbl_8053AE74->components[1].predDC = 0;
                lbl_8053AE74->components[2].predDC = 0;
            }
        }
    }

    fn_800411EC(lbl_8053AE74->dLC[0], lbl_8052AAAC[0], 0x2800);
    fn_800411EC(lbl_8053AE74->dLC[1], lbl_8052AAAC[1], 0xA00);
    fn_800411EC(lbl_8053AE74->dLC[2], lbl_8052AAAC[2], 0xA00);

    lbl_8053AE74->dLC[0] += 0x2800;
    lbl_8053AE74->dLC[1] += 0xA00;
    lbl_8053AE74->dLC[2] += 0xA00;
}

void fn_8042C9F8(void) {
    u8 clNum;
    u32 xPos;

    fn_80041298(3);

    for (clNum = 0; clNum < lbl_8053AE74->unk_0x696; clNum++) {
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[0]);
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[1]);
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[2]);
        fn_8042C39C(lbl_8053AE74, lbl_8052AAB8[3]);
        fn_8042C1CC(lbl_8053AE74, lbl_8052AAB8[4]);
        fn_8042BD84(lbl_8053AE74, lbl_8052AAB8[5]);

        lbl_8053AE44 = lbl_8052AAA0[0];
        lbl_8053AE60 = 512;
        lbl_8053AE64 = lbl_8053AE74->quantTabs[lbl_8053AE74->components[0].quantizationTableSelector];
        xPos = (u32)(clNum * 16);
        fn_8042B8DC(lbl_8052AAB8[0], xPos);
        fn_8042B8DC(lbl_8052AAB8[1], xPos + 8);
        fn_8042B430(lbl_8052AAB8[2], xPos);
        fn_8042B430(lbl_8052AAB8[3], xPos + 8);

        lbl_8053AE44 = lbl_8052AAA0[1];
        lbl_8053AE60 = 256;
        lbl_8053AE64 = lbl_8053AE74->quantTabs[lbl_8053AE74->components[1].quantizationTableSelector];
        xPos /= 2;
        fn_8042B8DC(lbl_8052AAB8[4], xPos);

        lbl_8053AE44 = lbl_8052AAA0[2];
        lbl_8053AE64 = lbl_8053AE74->quantTabs[lbl_8053AE74->components[2].quantizationTableSelector];
        fn_8042B8DC(lbl_8052AAB8[5], xPos);

        if (lbl_8053AE74->RST != 0) {
            if (--lbl_8053AE74->currMCU == 0) {
                lbl_8053AE74->currMCU = lbl_8053AE74->nMCU;
                lbl_8053AE74->cnt = ((lbl_8053AE74->cnt + 6) & 0xFFFFFFF8) + 1;

                if (lbl_8053AE74->cnt > 33) {
                    lbl_8053AE74->cnt = 33;
                }

                lbl_8053AE74->components[0].predDC = 0;
                lbl_8053AE74->components[1].predDC = 0;
                lbl_8053AE74->components[2].predDC = 0;
            }
        }
    }

    fn_800411EC(lbl_8053AE74->dLC[0], lbl_8052AAA0[0], 0x2000);
    fn_800411EC(lbl_8053AE74->dLC[1], lbl_8052AAA0[1], 0x800);
    fn_800411EC(lbl_8053AE74->dLC[2], lbl_8052AAA0[2], 0x800);
    lbl_8053AE74->dLC[0] += 0x2000;
    lbl_8053AE74->dLC[1] += 0x800;
    lbl_8053AE74->dLC[2] += 0x800;
}

void fn_8042CC50(u8* tileY, u8* tileU, u8* tileV) {
    u16 currentY;
    u16 targetY;

    lbl_8053AE74->dLC[0] = tileY;
    lbl_8053AE74->dLC[1] = tileU;
    lbl_8053AE74->dLC[2] = tileV;

    currentY = lbl_8053AE74->currentY;
    targetY = lbl_8053AE74->yPixelSize;

    fn_8042CD38();
    fn_8042CD64();

    if (lbl_8053AE74->xPixelSize == 512 && targetY == 448) {
        for (; currentY < targetY; currentY += 16) {
            fn_8042C9F8();
        }
    } else if (lbl_8053AE74->xPixelSize == 640 && targetY == 480) {
        for (; currentY < targetY; currentY += 16) {
            fn_8042C79C();
        }
    } else {
        for (; currentY < targetY; currentY += 16) {
            fn_8042B1DC();
        }
    }

    fn_8042CD24();
}

void fn_8042CD64(void) {
    u32* ptr;
    u32 offset, i, j, k;
    s32 code;
    s32 dcTab0, dcTab1, dcTab2, acTab0, acTab1, acTab2;

    ptr = (u32*)((u32)lbl_8053AE74->file & 0xFFFFFFFC);
    offset = (u32)lbl_8053AE74->file & 3;

    if (lbl_8053AE74->cnt != 33) {
        lbl_8053AE74->cnt -= (3 - offset) * 8;
    } else {
        lbl_8053AE74->cnt = (offset * 8) + 1;
    }

    lbl_8053AE74->file = (u8*)ptr;
    lbl_8053AE74->currByte = *ptr;

    for (i = 0; i < 4; i++) {
        if (lbl_8053AE74->validHuffmanTabs & (1 << i)) {
            for (j = 0; j < 32; j++) {
                lbl_8053AE74->huffmanTabs[i].quick[j] = 0xFF;

                for (k = 0; k < 5; k++) {
                    code = (s32)(j >> (4 - k));

                    if (code <= lbl_8053AE74->huffmanTabs[i].maxCode[k + 1]) {
                        lbl_8053AE74->huffmanTabs[i].quick[j] =
                            *(u8*)(code + lbl_8053AE74->huffmanTabs[i].valPtr[k + 1] +
                                   (s32)lbl_8053AE74->huffmanTabs[i].Vij);
                        lbl_8053AE74->huffmanTabs[i].increment[j] = (u8)(k + 1);
                        k = 99;
                    }
                }
            }
        }
    }

    dcTab0 = lbl_8053AE74->components[0].DCTableSelector << 1;
    dcTab1 = lbl_8053AE74->components[1].DCTableSelector << 1;
    dcTab2 = lbl_8053AE74->components[2].DCTableSelector << 1;
    acTab0 = (lbl_8053AE74->components[0].ACTableSelector << 1) + 1;
    acTab1 = (lbl_8053AE74->components[1].ACTableSelector << 1) + 1;
    acTab2 = (lbl_8053AE74->components[2].ACTableSelector << 1) + 1;

    lbl_8053AE20 = &lbl_8053AE74->huffmanTabs[dcTab0];
    lbl_8053AE24 = &lbl_8053AE74->huffmanTabs[dcTab1];
    lbl_8053AE28 = &lbl_8053AE74->huffmanTabs[dcTab2];
    lbl_8053AE2C = &lbl_8053AE74->huffmanTabs[acTab0];
    lbl_8053AE30 = &lbl_8053AE74->huffmanTabs[acTab1];
    lbl_8053AE34 = &lbl_8053AE74->huffmanTabs[acTab2];
}

void fn_8042CF9C(void) {
    lbl_8053AE74->RST = TRUE;
    lbl_8053AE74->file += 2;
    lbl_8053AE74->nMCU = (u16)(lbl_8053AE74->file[0] << 8 | lbl_8053AE74->file[1]);
    lbl_8053AE74->file += 2;
    lbl_8053AE74->currMCU = lbl_8053AE74->nMCU;
}

void fn_8042CFF0(u8 tabIndex) {
    s32 p;
    s32 l;
    THPHuffmanTab* h;

    h = &lbl_8053AE74->huffmanTabs[tabIndex];
    p = 0;
    for (l = 1; l <= 16; l++) {
        if (lbl_8053AE38[l - 1]) {
            h->valPtr[l] = p - lbl_8053AE40[p];
            p += lbl_8053AE38[l - 1];
            h->maxCode[l] = lbl_8053AE40[p - 1];
        } else {
            h->maxCode[l] = -1;
            h->valPtr[l] = -1;
        }
    }
    h->maxCode[17] = 0xFFFFF;
}

void fn_8042D0E0(void) {
    u8 si;
    u16 p;
    u16 code;

    p = 0;
    code = 0;
    si = lbl_8053AE3C[0];
    while (lbl_8053AE3C[p]) {
        while (lbl_8053AE3C[p] == si) {
            lbl_8053AE40[p++] = code;
            code++;
        }
        code <<= 1;
        si++;
    }
}

void fn_8042D144(void) {
    s32 p;
    s32 l;
    s32 i;

    p = 0;
    for (l = 1; l <= 16; l++) {
        i = (s32)lbl_8053AE38[l - 1];
        while (i--) {
            lbl_8053AE3C[p++] = (u8)l;
        }
    }
    lbl_8053AE3C[p] = 0;
}

u8 fn_8042D20C(void) {
    u8 i, id, t_class, tab_index;
    u16 length, num;

    lbl_8053AE3C = lbl_8053AE70;
    lbl_8053AE40 = (u16*)((u32)lbl_8053AE70 + 256 + 1);
    length = (u16)(lbl_8053AE74->file[0] << 8 | lbl_8053AE74->file[1]);
    lbl_8053AE74->file += 2;
    length -= 2;

    for (;;) {
        i = *(lbl_8053AE74->file)++;
        lbl_8053AE38 = lbl_8053AE74->file;
        id = (u8)(i & 15);
        t_class = (u8)(i >> 4);
        tab_index = (u8)((id << 1) + t_class);
        num = 0;

        for (i = 0; i < 16; i++) {
            num += *(lbl_8053AE74->file)++;
        }

        lbl_8053AE74->huffmanTabs[tab_index].Vij = lbl_8053AE74->file;
        lbl_8053AE74->file += num;
        fn_8042D144();
        fn_8042D0E0();
        fn_8042CFF0(tab_index);
        lbl_8053AE74->validHuffmanTabs |= 1 << tab_index;
        length = (u16)(length - (17 + num));

        if (length == 0) {
            break;
        }
    }

    return 0;
}

#pragma push
#pragma use_lmw_stmw on
u8 fn_8042D3E4(void) {
    u16 length, id, i, row, col, index;
    f32 q_temp[64];

    length = (u16)(lbl_8053AE74->file[0] << 8 | lbl_8053AE74->file[1]);
    lbl_8053AE74->file += 2;
    length -= 2;

    for (;;) {
        id = *(lbl_8053AE74->file)++;

        for (i = 0; i < 64; i++) {
            q_temp[lbl_8048F270[i]] = (f32)*(lbl_8053AE74->file)++;
        }

        i = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                index = (u16)(i + col);
                lbl_8053AE74->quantTabs[id][index] =
                    (f32)((f64)q_temp[index] * lbl_8048F2C0[row] * lbl_8048F2C0[col]);
            }
            i += 8;
        }

        length -= 65;
        if (length == 0) {
            break;
        }
    }

    return 0;
}
#pragma pop

u8 fn_8042D7B8(void) {
    u8 i;
    u8 utmp8;

    lbl_8053AE74->file += 2;
    utmp8 = *(lbl_8053AE74->file)++;
    if (utmp8 != 3) {
        return 12;
    }

    for (i = 0; i < 3; i++) {
        lbl_8053AE74->file++;
        utmp8 = *(lbl_8053AE74->file)++;
        lbl_8053AE74->components[i].DCTableSelector = (u8)(utmp8 >> 4);
        lbl_8053AE74->components[i].ACTableSelector = (u8)(utmp8 & 15);

        if ((lbl_8053AE74->validHuffmanTabs & (1 << (utmp8 >> 4))) == 0) {
            return 15;
        }
        if ((lbl_8053AE74->validHuffmanTabs & (1 << ((utmp8 & 15) + 1))) == 0) {
            return 15;
        }
    }

    lbl_8053AE74->file += 3;
    lbl_8053AE74->unk_0x696 = (u16)((lbl_8053AE74->xPixelSize + 16 - 1) / 16);
    lbl_8053AE74->components[0].predDC = 0;
    lbl_8053AE74->components[1].predDC = 0;
    lbl_8053AE74->components[2].predDC = 0;
    return 0;
}

u8 fn_8042D8D4(void) {
    u8 i;
    u8 utmp8;

    lbl_8053AE74->file += 2;
    utmp8 = *(lbl_8053AE74->file)++;
    if (utmp8 != 8) {
        return 10;
    }

    lbl_8053AE74->yPixelSize = (u16)(lbl_8053AE74->file[0] << 8 | lbl_8053AE74->file[1]);
    lbl_8053AE74->file += 2;
    lbl_8053AE74->xPixelSize = (u16)(lbl_8053AE74->file[0] << 8 | lbl_8053AE74->file[1]);
    lbl_8053AE74->file += 2;

    utmp8 = *(lbl_8053AE74->file)++;
    if (utmp8 != 3) {
        return 12;
    }

    for (i = 0; i < 3; i++) {
        lbl_8053AE74->file++;
        utmp8 = *(lbl_8053AE74->file)++;
        if ((i == 0 && utmp8 != 0x22) || (i > 0 && utmp8 != 0x11)) {
            return 19;
        }
        lbl_8053AE74->components[i].quantizationTableSelector = *(lbl_8053AE74->file)++;
    }

    return 0;
}

void fn_8042DA10(void) {
    u8 i;
    s16* buffer;

    buffer = (s16*)(((u32)lbl_8053AE70 + 0x1F) & ~0x1F);
    for (i = 0; i < 6; i++) {
        lbl_8052AAB8[i] = &buffer[i * 64];
    }
}

u32 PPCMfhid2(void);
void fn_80041018(u8* addr, u32 nBytes); /* DCZeroRange */
u8 fn_8042D3E4(void);                   /* __THPReadQuantizationTable */
#pragma push
#pragma use_lmw_stmw on
s32 fn_8042DA54(void* file, void* tileY, void* tileU, void* tileV, void* work) {
    u8 allDone;
    u8 status;

    if (file == NULL) {
        goto err_no_input;
    }
    if (tileY == NULL || tileU == NULL || tileV == NULL) {
        goto err_no_output;
    }
    if (work == NULL) {
        goto err_no_work;
    }
    if (!(PPCMfhid2() & 0x10000000)) {
        goto err_lc_not_enabled;
    }
    if (lbl_8053AE78 == FALSE) {
        goto err_not_initialized;
    }

    lbl_8053AE70 = (u8*)work;
    lbl_8053AE74 = (THPFileInfo*)OSRoundUp32B(lbl_8053AE70);
    lbl_8053AE70 = (u8*)OSRoundUp32B(lbl_8053AE70) + sizeof(THPFileInfo);
    fn_80041018((u8*)lbl_8053AE74, sizeof(THPFileInfo));
    lbl_8053AE74->cnt = 33;
    lbl_8053AE74->currentY = 0;
    lbl_8053AE74->file = (u8*)file;
    allDone = FALSE;

    for (;;) {
        if (*(lbl_8053AE74->file)++ != 0xFF) {
            goto err_bad_syntax;
        }
        while (*lbl_8053AE74->file == 0xFF) {
            lbl_8053AE74->file++;
        }

        status = *(lbl_8053AE74->file)++;

        if (status <= 0xD7) {
            if (status == 0xC4) {
                status = fn_8042D20C();
                if (status != 0) {
                    goto err_bad_status;
                }
            } else if (status == 0xC0) {
                status = fn_8042D8D4();
                if (status != 0) {
                    goto err_bad_status;
                }
            } else {
                goto err_unsupported_marker;
            }
        } else if (0xD8 <= status && status <= 0xDF) {
            if (status == 0xDD) {
                fn_8042CF9C();
            } else if (status == 0xDB) {
                status = fn_8042D3E4();
                if (status != 0) {
                    goto err_bad_status;
                }
            } else if (status == 0xDA) {
                status = fn_8042D7B8();
                if (status != 0) {
                    goto err_bad_status;
                }
                allDone = TRUE;
            } else if (status == 0xD8) {
                /* start of image: nothing to read */
            } else {
                goto err_unsupported_marker;
            }
        } else if (0xE0 <= status) {
            if ((0xE0 <= status && status <= 0xEF) || status == 0xFE) {
                lbl_8053AE74->file += (lbl_8053AE74->file[0] << 8) | lbl_8053AE74->file[1];
            } else {
                goto err_unsupported_marker;
            }
        }

        if (allDone) {
            break;
        }
    }

    fn_8042DA10();
    fn_8042CC50(tileY, tileU, tileV);
    return 0;

err_no_input:
    return 25;
err_no_output:
    return 27;
err_no_work:
    return 26;
err_unsupported_marker:
    return 11;
err_bad_syntax:
    return 3;
err_bad_status:
    return status;
err_lc_not_enabled:
    return 28;
err_not_initialized:
    return 29;
}
#pragma pop
void fn_8042DC88(THPAudioDecodeInfo* info, u8* ptr) {
    info->encodeData = ptr;
    info->offset = 2;
    info->predictor = (*info->encodeData & 0x70) >> 4;
    info->scale = *info->encodeData & 0xF;
    info->encodeData++;
}

s32 fn_8042DCC4(THPAudioDecodeInfo* info) {
    s32 sample;

    if (!(info->offset & 0xF)) {
        info->predictor = (*info->encodeData & 0x70) >> 4;
        info->scale = *info->encodeData & 0xF;
        info->encodeData++;
        info->offset += 2;
    }

    if (info->offset & 1) {
        sample = (s32)((*info->encodeData & 0xF) << 28) >> 28;
        info->encodeData++;
    } else {
        sample = (s32)((*info->encodeData & 0xF0) << 24) >> 28;
    }

    info->offset++;
    return sample;
}

void fn_8042E1E4(UnkStruct_8042E1E4* self, u16 arg1) {
    self->unk_0x1C = arg1;
    self->unk_0x20 = 0;
}

s32 fn_8042E1F4(void) {
    extern s32 lbl_8053AA48;
    return lbl_8053AA48;
}

u16 fn_8042E1FC(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 0x1C);
}

void fn_8042E204(s32 arg0) {
    fn_80428524(lbl_8053AE7C, arg0);
}

BOOL fn_8042E22C(void) {
    return fn_8042852C(lbl_8053AE7C);
}

void* fn_8042E250(void* param) {
    return fn_804285F4(lbl_8053AE7C, param);
}

void fn_8042E278(void) {
    fn_8042855C(lbl_8053AE7C);
}

u8 fn_8042E29C(s32 priority) {
    return fn_8042858C(lbl_8053AE7C, priority);
}

OSMessage fn_8042ACCC(THPVideoDecode* self, s32 flags);
/* PopDecodedTextureSet */
OSMessage fn_8042E2C4(s32 flags) {
    return fn_8042ACCC(lbl_8053AE80, flags);
}

void fn_8042AD10(THPVideoDecode* self, OSMessage textureSet);
/* PushFreeTextureSet */
void fn_8042E2EC(OSMessage textureSet) {
    fn_8042AD10(lbl_8053AE80, textureSet);
}

THPAudioBuffer* fn_8042E314(s32 flags) {
    return fn_8042A708(lbl_8053AE84, flags);
}

void fn_8042E33C(OSMessage audioBuffer) {
    fn_8042A74C(lbl_8053AE84, audioBuffer);
}

void fn_8042E364(void) {
    fn_8042A3E4(lbl_8053AE84);
}

extern void* lbl_8053AE80;
void fn_8042A818(THPVideoDecode* self);
void fn_8042E388(void) {
    fn_8042A818(lbl_8053AE80);
}

extern void* lbl_8053AE7C;
void fn_8042AF60(MovieOpenThread* self);
void fn_8042E3AC(void) {
    fn_8042AF60(lbl_8053AE7C);
}

extern void* lbl_8053AE7C;
void fn_8042AFA4(MovieOpenThread* self);
void fn_8042E3D0(void) {
    fn_8042AFA4(lbl_8053AE7C);
}

void fn_8042E3F4(void) {
    fn_8042A428(lbl_8053AE84);
}

void fn_8042A85C(THPVideoDecode* self);
void fn_8042E418(void) {
    fn_8042A85C(lbl_8053AE80);
}

BOOL fn_8042ADDC(MovieOpenThread* self, s32 priority);
/* CreateReadThread */
BOOL fn_8042E43C(s32 priority) {
    return fn_8042ADDC(lbl_8053AE7C, priority);
}

void fn_8042E464(s32 arg0, void* arg1) {
    fn_8042A458(lbl_8053AE84, arg0, arg1);
}

void fn_8042E494(s32 arg0, void* arg1) {
    fn_8042A88C(lbl_8053AE80, arg0, arg1);
}

void fn_8042B02C(MovieOpenThread* self, OSMessage readBuffer);
/* PushFreeReadBuffer */
void fn_8042E4C4(THPReadBuffer* readBuffer) {
    fn_8042B02C(lbl_8053AE7C, readBuffer);
}

void* fn_8042E4EC(void* param) {
    return fn_8042A5E0(lbl_8053AE84, param);
}

void* fn_8042E514(void* param) {
    return fn_8042A534(lbl_8053AE84, param);
}

void fn_8042E53C(THPReadBuffer* readBuffer) {
    fn_8042A608(lbl_8053AE84, readBuffer);
}

void fn_8042AFD4(MovieOpenThread* self, OSMessage readBuffer);
/* PushReadedBuffer2 */
void fn_8042E564(THPReadBuffer* readBuffer) {
    fn_8042AFD4(lbl_8053AE7C, readBuffer);
}

OSMessage fn_8042B0AC(MovieOpenThread* self);
/* PopReadedBuffer */
THPReadBuffer* fn_8042E58C(void) {
    return fn_8042B0AC(lbl_8053AE7C);
}

/* PushDecodedAudioBuffer */
void fn_8042E5B0(THPAudioBuffer* audioBuffer) {
    fn_8042A6DC(lbl_8053AE84, audioBuffer);
}

/* PopFreeAudioBuffer */
THPAudioBuffer* fn_8042E5D8(void) {
    return fn_8042A778(lbl_8053AE84);
}

void* fn_8042E5FC(void* param) {
    return fn_8042AAA8(lbl_8053AE80, param);
}

void* fn_8042E624(void* param) {
    return fn_8042A970(lbl_8053AE80, param);
}

void fn_8042AB70(THPVideoDecode* self, THPReadBuffer* readBuffer);
/* VideoDecode */
void fn_8042E64C(THPReadBuffer* readBuffer) {
    fn_8042AB70(lbl_8053AE80, readBuffer);
}

OSMessage fn_8042AFFC(MovieOpenThread* self);
/* PopReadedBuffer2 */
THPReadBuffer* fn_8042E674(void) {
    return fn_8042AFFC(lbl_8053AE7C);
}

void fn_8042ACA0(THPVideoDecode* self, OSMessage textureSet);
/* PushDecodedTextureSet */
void fn_8042E698(OSMessage textureSet) {
    fn_8042ACA0(lbl_8053AE80, textureSet);
}

OSMessage fn_8042AD3C(THPVideoDecode* self);
/* PopFreeTextureSet */
OSMessage fn_8042E6C0(void) {
    return fn_8042AD3C(lbl_8053AE80);
}

void* fn_8042AE74(MovieOpenThread* self, void* param);
/* Reader */
void* fn_8042E6E4(void* param) {
    return fn_8042AE74(lbl_8053AE7C, param);
}

void fn_8042B084(MovieOpenThread* self, OSMessage readBuffer);
/* PushReadedBuffer */
void fn_8042E70C(THPReadBuffer* readBuffer) {
    fn_8042B084(lbl_8053AE7C, readBuffer);
}

OSMessage fn_8042B054(MovieOpenThread* self);
/* PopFreeReadBuffer */
THPReadBuffer* fn_8042E734(void) {
    return fn_8042B054(lbl_8053AE7C);
}

static Queue lbl_80529DEC;
void* fn_8042E780(Queue* queue);
/* the heap the player's buffer comes from */
void* fn_8042E758(void) {
    return fn_8042E780(&lbl_80529DEC);
}

