#include "file/DeleteProject.h"

bool DeleteProject (ProjectState& project)
{
    cout<<"Are you sure you want to delete the current project? (y/n)"<<endl;
    char choice;
    cin>>choice;

    if (choice=='n') return false;
    project.projectName = "Untitled";
    project.hasUnsavedChanges = false;
    return true;
}