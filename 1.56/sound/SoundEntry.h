//
// Created by pc on 2/20/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_SOUNDENTRY_H
#define SCRATCH_LIKE_PROJECT_SOUNDENTRY_H

#include <bits/stdc++.h>
using namespace std;

#define SOUND_NAME_MAX 100

struct SoundEntry {
    char name [SOUND_NAME_MAX];
    int volume;
    bool muted;
};

void sound_entry_init (SoundEntry& e, const char* name);
void sound_entry_set_volume (SoundEntry& e, int vol);
void sound_entry_mute (SoundEntry& e);
void sound_entry_unmute (SoundEntry& e);
void sound_entry_toggle_mute (SoundEntry& e);

#endif //SCRATCH_LIKE_PROJECT_SOUNDENTRY_H
