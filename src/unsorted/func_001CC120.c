#include "character_audio_resource_request.h"

extern void advance_character_audio_resource_transition(
    CharacterAudioResourceRequestRecord *record);

typedef struct {
    unsigned char prefix[0x3c];
    CharacterAudioResourceRequestRecord *record;
} AudioTransitionTask;

void func_001CC120(AudioTransitionTask *task)
{
    advance_character_audio_resource_transition(task->record);
}
