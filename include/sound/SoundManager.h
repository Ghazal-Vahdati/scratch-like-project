//
// Created by pc on 2/20/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_SOUNDMANAGER_H
#define SCRATCH_LIKE_PROJECT_SOUNDMANAGER_H

#include "sound/SoundEntry.h"

struct SoundManager {
    SoundEntry sounds [64];
    int count;
    int selectedIndex;
};

void sound_manager_init (SoundManager& mgr);
int sound_manager_add (SoundManager& mgr, const char* name);
int sound_manager_add_random (SoundManager& mgr);
void sound_manager_remove (SoundManager& mgr, int index);
void sound_manager_select (SoundManager& mgr, int index);
SoundEntry* sound_manager_selected (SoundManager& mgr);
void sound_manager_set_volume (SoundManager& mgr, int vol);
void sound_manager_toggle_mute (SoundManager& mgr);


#endif //SCRATCH_LIKE_PROJECT_SOUNDMANAGER_H
