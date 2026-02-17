#include <bits/stdc++.h>
#include "file/LoadProject.h"

bool LoadProjectFromFile (ProjectState& project, const string& fileName)
{
    ifstream in(fileName);
    if (!in.is_open()) return false;

    string nameLine;
    string flagLine;
    if(!getline(in, nameLine)) return false;
    if(!getline(in, flagLine)) return false;

    project.projectName = nameLine;
    if (flagLine=="true"||flagLine=="1")
        project.hasUnsavedChanges = true;
    else
        project.hasUnsavedChanges = false;

    return true;
}