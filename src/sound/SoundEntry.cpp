#include "sound/SoundEntry.h"

void sound_entry_init (SoundEntry& e, const char* name)
{
    strncpy(e.name, name ? name : "Unnamed", SOUND_NAME_MAX-1);
    e.name [SOUND_NAME_MAX-1] = '\0';
    e.volume = 100;
    e.muted = false;
}

void sound_entry_set_volume (SoundEntry& e, int vol)
{
    if (vol < 0)
        vol = 0;
    if (vol > 100)
        vol = 100;
    e.volume = vol;
}


void sound_entry_mute (SoundEntry& e)
{
    e.muted = true;
}


void sound_entry_unmute (SoundEntry& e)
{
    e.muted = false;
}


void sound_entry_toggle_mute (SoundEntry& e)
{
    e.muted = !e.muted;
}

