#ifndef SCRATCH_LIKE_PROJECT_PROJECTSTATE_H
#define SCRATCH_LIKE_PROJECT_PROJECTSTATE_H

#include <bits/stdc++.h>
using namespace std;

struct BlockState {
    int blockId;
    string category;
    string displayName;
    double number1;
    double number2;
    string text1;
    string text2;
};

struct ProjectState {
    string projectName = "Untitled";
    bool hasUnsavedChanges = false;
    vector<BlockState> blocks;
    double spriteX = 200;
    double spriteY = 200;
    double spriteDirection = 0;
    double spriteSize = 100;
    bool spriteVisible = true;
};

#endif