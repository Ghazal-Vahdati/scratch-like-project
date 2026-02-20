#include "sound/SoundManager.h"
#include "sound/SoundLibrary.h"

void sound_manager_init (SoundManager& mgr)
{
    mgr.count = 0;
    mgr.selectedIndex = -1;
}

int sound_manager_add (SoundManager& mgr, const char* name)
{
    if (mgr.count>=64)
        return -1;

    sound_entry_init(mgr.sounds[mgr.count], name);
    int idx = mgr.count;
    mgr.count++;
    mgr.selectedIndex = idx;
    return idx;
}

int sound_manager_add_random (SoundManager& mgr)
{
    const char* name = library_sound_random();
    if (!name)
        return -1;
    return sound_manager_add(mgr, name);
}

void sound_manager_remove (SoundManager& mgr, int index)
{
    if (index<0 || index>=mgr.count)
        return;
    for (int i=index; i<mgr.count-1; i++)
    {
        mgr.sounds[i] = mgr.sounds[i+1];
    }
    mgr.count--;
    if (mgr.count==0)
    {
        mgr.selectedIndex = -1;
    }
    else if (mgr.selectedIndex==index)
    {
        if (index>=mgr.count)
            mgr.selectedIndex = mgr.count-1;
        else
            mgr.selectedIndex = index;
    }
    else if (mgr.selectedIndex>index)
    {
        mgr.selectedIndex--;
    }
}

void sound_manager_select (SoundManager& mgr, int index)
{
    if (index<0 || index>=mgr.count)
        mgr.selectedIndex = -1;
    else
        mgr.selectedIndex = index;
}

SoundEntry* sound_manager_selected (SoundManager& mgr)
{
    if (mgr.selectedIndex<0 || mgr.selectedIndex>=mgr.count)
        return nullptr;
    return &mgr.sounds[mgr.selectedIndex];
}

void sound_manager_set_volume (SoundManager& mgr, int vol)
{
    SoundEntry* e = sound_manager_selected(mgr);
    if (e)
        sound_entry_set_volume(*e, vol);
}

void sound_manager_toggle_mute (SoundManager& mgr)
{
    SoundEntry* e = sound_manager_selected(mgr);
    if (e)
        sound_entry_toggle_mute(*e);
}

