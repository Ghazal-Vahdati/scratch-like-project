#include <bits/stdc++.h>
#include "file/LoadProject.h"
#include "file/SerializeProject.h"

bool LoadProjectFromFile (ProjectState& project, const string& fileName)
{
    ifstream in(fileName);
    if (!in.is_open()) return false;

    string text = "";
    string line;

    while (getline(in, line))
    {
        text += line;
        text += "\n";
    }

    return DeserializeProject(project, text);
}