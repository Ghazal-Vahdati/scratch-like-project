#include "sound/SoundLibrary.h"

static const char* s_library[] = {
        "Meow", "Bark", "Drum Beat", "Guitar Strum",
        "Piano Note C", "Piano Note G", "Clapping", "Laser",
        "Explosion", "Jump", "Coin", "Bell",
        "Whistle", "Rain", "Thunder", "Crowd Cheer"
};
static const int s_library_count = (int)(sizeof (s_library)/sizeof (s_library[0]));
static bool s_seeded = false;

int library_sound_count ()
{
    return s_library_count;
}

const char* library_sound_name (int index)
{
    if (index<0 || index>=s_library_count)
        return nullptr;
    return s_library[index];
}

const char* library_sound_random ()
{
    if (s_library_count<=0)
        return nullptr;
    if (!s_seeded)
    {
        srand((unsigned )time(nullptr));
        s_seeded = true;
    }
    int idx = rand()%s_library_count;
    return s_library[idx];
}