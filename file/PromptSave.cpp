#include "file/PromptSave.h"

string AskUserAboutSaving (const ProjectState& project)
{
    if (!project.hasUnsavedChanges) return "dont save";

    cout<<"You have unsaved changes. Do want to save them before creating a new project?"<<endl;
    cout<<"Type s (save) / d (dont save) / c (cancel)"<<endl;
    char choice;
    cin>>choice;
    if (choice=='s')
        return "save";
    if (choice=='d')
        return "dont save";
    return "cancel";
}