#ifndef UVRIA_AUDIOQUEUE_H
#define UVRIA_AUDIOQUEUE_H
// Tipos e protótipos públicos usados na conexão com AudioToolbox. No Xcode, usar o SDK.
#include <stdint.h>
#include <stddef.h>
#if __has_include(<AudioToolbox/AudioToolbox.h>)
#include <AudioToolbox/AudioToolbox.h>
#else
typedef int32_t OSStatus;
typedef struct FilaSistema *AudioQueueRef;
typedef struct {
    double mSampleRate;
    uint32_t mFormatID,mFormatFlags,mBytesPerPacket,mFramesPerPacket,mBytesPerFrame;
    uint32_t mChannelsPerFrame,mBitsPerChannel,mReserved;
} AudioStreamBasicDescription;
typedef struct {
    uint32_t mAudioDataBytesCapacity;
    void *mAudioData;
    uint32_t mAudioDataByteSize;
    void *mUserData;
    uint32_t mPacketDescriptionCapacity;
    void *mPacketDescriptions;
    uint32_t mPacketDescriptionCount;
} AudioQueueBuffer;
typedef AudioQueueBuffer *AudioQueueBufferRef;
typedef void (*AudioQueueOutputCallback)(void *,AudioQueueRef,AudioQueueBufferRef);
OSStatus AudioQueueNewOutput(const AudioStreamBasicDescription *,AudioQueueOutputCallback,void *,void *,void *,uint32_t,AudioQueueRef *);
OSStatus AudioQueueAllocateBuffer(AudioQueueRef,uint32_t,AudioQueueBufferRef *);
OSStatus AudioQueueEnqueueBuffer(AudioQueueRef,AudioQueueBufferRef,uint32_t,const void *);
OSStatus AudioQueueStart(AudioQueueRef,const void *);
OSStatus AudioQueuePause(AudioQueueRef);
OSStatus AudioQueueDispose(AudioQueueRef,uint8_t);
enum { kAudioFormatLinearPCM=0x6c70636d, kAudioFormatFlagIsSignedInteger=4,kAudioFormatFlagIsPacked=8 };
#endif
_Static_assert(offsetof(AudioQueueBuffer,mAudioData)==8&&offsetof(AudioQueueBuffer,mAudioDataByteSize)==16,"AudioQueueBuffer ABI");
_Static_assert(sizeof(AudioStreamBasicDescription)==40,"ASBD ABI");
#endif
