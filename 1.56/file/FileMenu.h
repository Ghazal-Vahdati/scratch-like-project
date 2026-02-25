//
// Created by pc on 2/20/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_FILEMENU_H
#define SCRATCH_LIKE_PROJECT_FILEMENU_H

#include "model/ProjectState.h"

bool file_menu_new (ProjectState& project, const string& savePath);
bool file_menu_save (ProjectState& project, const string& savePath);
bool file_menu_load (ProjectState& project, const string& savePath);


#endif //SCRATCH_LIKE_PROJECT_FILEMENU_H
