#ifndef FUNTRACKS_CD_AUDIO_H
#define FUNTRACKS_CD_AUDIO_H

#include "base_types.h"


long IsCdAudioPlaying(void);
long UpdateCdAudioStatus(void);
long SetCdAudioOutputForLevel(long level);
long SeekCdAudioToTrack(long track_number);
long SeekCdAudioToFramePosition(long frame_position);
long ReadCdAudioDiscTrackInformation(void);
long PlayEntireCdAudioDisc(void);
long PlayCdAudioTrack(long track_number);
long PlayCdAudioTrackRange(long first_track, long last_track);
long PlayCdAudioRange(long start_position, long length);
long StopCdAudioPlayback(void);
long PlayCdAudioToStoredEndFrame(void);
long ReturnSuccessByOffset458160(void);
long InitializeCdAudioDevice(void);
long CloseCdAudioDevice(void);
long OpenCdAudioDoor(void);
long ParseCdAudioFramePosition(const char *text);
long ParseCdAudioMsfPosition(const char *text);
long FormatCdAudioFramePosition(long frame_position, char *text);

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif

typedef unsigned long (FT_STDCALL *FtMciSendStringAProc)(
    const char *command,
    char *response,
    unsigned long response_size,
    FtAddress32 callback_window);

#if defined(_MSC_VER)
__declspec(dllimport)
#endif
unsigned long FT_STDCALL mciSendStringA(
    const char *, char *, unsigned long, FtAddress32);


/* Reconstructed storage view, not a recovered original source declaration. */
#pragma pack(push, 4)
typedef struct FtCdAudioCommandStorage {
    long CdAudioRangeEndFrame;
    long CdAudioPreviousLength;
    char MciCdAudioPositionTrackCommand[38];
    unsigned char pad_02E[2];
    char MciSeekCdAudioCommand4BA7D8[26];
    unsigned char pad_04A[6];
    char MciCdAudioTrackPositionQueryCommand[38];
    unsigned char pad_076[2];
    char MciPlayCdAudioRangeCommand[39];
    unsigned char pad_09F[1];
    const char CdAudioPlayingModeText[8];
    const char MciCdAudioModeStatusCommand[20];
    const char MciCdAudioCurrentTrackCommand[32];
    const char MciCdAudioPositionCommand[24];
    const char MciCdAudioLengthCommand[24];
    const char MciCdAudioMediaPresentCommand[32];
    const char MciCdAudioAllOnCommand[25];
    unsigned char pad_145[3];
    const char MciCdAudioAllOffCommand[26];
    unsigned char pad_162[2];
    const char MciCdAudioTrackCountCommand[32];
    const char MciStopCdAudioCommand[13];
    unsigned char pad_191[3];
    const char MciPlayToEndCommandTemplate[25];
    unsigned char pad_1AD[3];
    const char MciSetTimeFormatMsfCommand[28];
    const char MciOpenCdAudioCommand[13];
    unsigned char pad_1D9[3];
    const char MciCloseCdAudioCommand[14];
    unsigned char pad_1EA[2];
    const char MciOpenCdDoorCommand[22];
    unsigned char pad_202[2];
} FtCdAudioCommandStorage;
#pragma pack(pop)

/* Interior global names above are exported from these owners by the existing
 * COFF alias step. Their declarations retain the measured compiler context. */
extern FtCdAudioCommandStorage g_FtCdAudioCommandStorage;

#pragma pack(push, 4)
typedef struct FtCdAudioStateStorage {
    long CdAudioMediaPresent;
    long CdAudioDiscChanged;
    long CdAudioPositionFrames;
    long CdAudioTrackPositionFrames;
    long CdAudioCurrentTrack;
    long CdAudioPlaying;
    unsigned char CdAudioTrackMinute;
    unsigned char CdAudioTrackSecond;
    unsigned char CdAudioTrackFrame;
    unsigned char CdAudioPositionMinute;
    unsigned char CdAudioPositionSecond;
    unsigned char CdAudioPositionFrame;
    unsigned char pad_01E[6];
    char MciResponseBufferAnchor[256];
    volatile long CdAudioTrackCount;
    long CdAudioFirstTrackPosition[150];
    long CdAudioDiscLength[151];
} FtCdAudioStateStorage;
#pragma pack(pop)

extern FtCdAudioStateStorage g_FtCdAudioStateStorage;

#endif /* FUNTRACKS_CD_AUDIO_H */
