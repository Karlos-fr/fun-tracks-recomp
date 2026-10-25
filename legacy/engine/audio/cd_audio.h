#ifndef FUNTRACKS_CD_AUDIO_H
#define FUNTRACKS_CD_AUDIO_H

#include "base_types.h"


long ft_audio_is_cd_audio_playing(void);
long ft_audio_update_cd_audio_status(void);
long ft_audio_set_cd_audio_output_for_level(long level);
long ft_audio_seek_cd_audio_to_track(long track_number);
long ft_audio_seek_cd_audio_to_frame_position(long frame_position);
long ReadCdAudioDiscTrackInformation(void);
long ft_audio_play_entire_cd_audio_disc(void);
long ft_audio_play_cd_audio_track(long track_number);
long ft_audio_play_cd_audio_track_range(long first_track, long last_track);
long ft_audio_play_cd_audio_range(long start_position, long length);
long ft_audio_stop_cd_audio_playback(void);
long ft_audio_play_cd_audio_to_stored_end_frame(void);
long ReturnSuccessByOffset458160(void);
long ft_audio_initialize_cd_audio_device(void);
long ft_audio_close_cd_audio_device(void);
long ft_audio_open_cd_audio_door(void);
long ft_audio_parse_cd_audio_frame_position(const char *text);
long ft_audio_parse_cd_audio_msf_position(const char *text);
long ft_audio_format_cd_audio_frame_position(long frame_position, char *text);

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
extern FtCdAudioCommandStorage g_cd_audio_command_storage;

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

extern FtCdAudioStateStorage g_cd_audio_state_storage;

#endif /* FUNTRACKS_CD_AUDIO_H */
