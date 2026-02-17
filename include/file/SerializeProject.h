//
// Created by pc on 2/17/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_SERIALIZEPROJECT_H
#define SCRATCH_LIKE_PROJECT_SERIALIZEPROJECT_H

#include "model/ProjectState.h"

string SerializeProject (const ProjectState& project);
bool deserializeProject (ProjectState& project, const string& text);

#endif //SCRATCH_LIKE_PROJECT_SERIALIZEPROJECT_H
