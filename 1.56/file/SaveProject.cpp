#include "file/SaveProject.h"
#include "file/SerializeProject.h"

bool SaveProjectToFile (ProjectState& project, string fileName)
{
    ofstream out(fileName);
    if (!out.is_open()) return false;

    string text = SerializeProject(project);
    out<<text;

    project.hasUnsavedChanges = false;
    return true;
}