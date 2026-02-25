#include "file/FileMenu.h"
#include "file/NewProject.h"
#include "file/SaveProject.h"
#include "file/LoadProject.h"

bool file_menu_new (ProjectState& project, const string& savePath)
{
    return NewProject(project, savePath);
}

bool file_menu_save (ProjectState& project, const string& savePath)
{
    return SaveProjectToFile(project, savePath);
}

bool file_menu_load (ProjectState& project, const string& savePath)
{
    return LoadProjectFromFile(project, savePath);
}