#include "file/NewProject.h"
#include "file/PromptSave.h"
#include "file/SaveProject.h"

void ResetProject (ProjectState& project)
{
    project.projectName = "Untitled";
    project.hasUnsavedChanges = false;
}

bool NewProject (ProjectState& project, const string& savePath)
{
    string decision = AskUserAboutSaving(project);
    if (decision=="cancel")
        return false;
    if (decision=="save")
    {
        bool ok = SaveProjectToFile(project, savePath);
        if (!ok)
        {
            cout<<"Save failed!"<<endl;
            return false;
        }
    }
    ResetProject(project);
    return true;
}


