#include "file/SerializeProject.h"
#include "sstream"

string SerializeProject (const ProjectState& project)
{
    string text;
    text += "project_name=";
    text += project.projectName;
    text += "\n";
    text += "has_unsaved_changes=";
    text += (project.hasUnsavedChanges ? "1" : "0");
    text += "\n";

    return text;
}

bool DeserializeProject (ProjectState& project, const string& text)
{
    string line1 = "";
    string line2 = "";
    int i=0;
    while (i<text.length() && text[i]!='\n')
    {
        line1 += text[i];
        i++;
    }
    i++;
    while (i<text.length() && text[i]!='\n')
    {
        line2 += text[i];
        i++;
    }

    string prefix1 = "project_name=";
    if (line1.substr(0, prefix1.length())==prefix1)
        project.projectName = line1.substr(prefix1.length());
    else
        return false;
    string prefix2 = "has_unsaved_changes=";
    if (line2.substr(0, prefix2.length())==prefix2)
    {
        string TrueOrFalse = line2.substr(prefix2.length());
        if (TrueOrFalse=="1")
            project.hasUnsavedChanges = true;
        else
            project.hasUnsavedChanges = false;

    }
    else
        return false;

    return true;
}