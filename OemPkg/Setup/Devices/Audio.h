
#ifdef SETUP_DATA_DEFINITION
// UINT8   AudioOnboardCtrl ; // Use CRB Value replace OEM Value
UINT8   AudioIntelSpeaker ; // Step2. Have ported function, wait for verifying
UINT8   AudioMicroPhone ; // Step2. Have ported function, wait for verifying
#endif

#ifndef __OEM_SETUP_DEVICES_AUDIO_H__
#define __OEM_SETUP_DEVICES_AUDIO_H__

#define VALUE_AUDIO_ONBOARD_CONTROLLER_ON    1
#define VALUE_AUDIO_ONBOARD_CONTROLLER_OFF   0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        AudioOnboardControllerOn    = VALUE_AUDIO_ONBOARD_CONTROLLER_ON,
        AudioOnboardControllerOff   = VALUE_AUDIO_ONBOARD_CONTROLLER_OFF
} AUDIO_ONBOARD_CONTROLLER_SWITCH ;
#endif

#define VALUE_AUDIO_INTERNAL_SPEAKER_ON     1
#define VALUE_AUDIO_INTERNAL_SPEAKER_OFF    0
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
    AudioInternalSpeakerOn      = VALUE_AUDIO_INTERNAL_SPEAKER_ON,
    AudioInternalSpeakerOff     = VALUE_AUDIO_INTERNAL_SPEAKER_OFF
} AUDIO_INTERNAL_SPEAKER_SWITCH ;
#endif

#endif
