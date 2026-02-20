#include <iostream>
#include "sound/SoundManager.h"

int main() {
    SoundManager mgr;
    sound_manager_init(mgr);

    std::cout << "After init: count=" << mgr.count
              << " selected=" << mgr.selectedIndex << "\n";

    sound_manager_add(mgr, "Test");
    std::cout << "After add Test: count=" << mgr.count
              << " selected=" << mgr.selectedIndex
              << " name=" << mgr.sounds[mgr.selectedIndex].name << "\n";

    sound_manager_add_random(mgr);
    std::cout << "After add random: count=" << mgr.count
              << " selected=" << mgr.selectedIndex
              << " name=" << mgr.sounds[mgr.selectedIndex].name << "\n";

    sound_manager_set_volume(mgr, 30);
    std::cout << "After volume 30: vol=" << mgr.sounds[mgr.selectedIndex].volume << "\n";

    sound_manager_toggle_mute(mgr);
    std::cout << "After toggle mute: muted=" << (mgr.sounds[mgr.selectedIndex].muted ? "true" : "false") << "\n";

    return 0;
}