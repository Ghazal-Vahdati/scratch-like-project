#include "file/SaveProject.h"

bool SaveProjectToFile (ProjectState project, string fileName)
{
    ofstream out(fileName);
    if (!out.is_open()) return false;
    out<<project.projectName<<endl;
    out<<project.hasUnsavedChanges<<endl;
    return true;
}