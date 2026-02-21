#include "file/SerializeProject.h"
#include <sstream>

string SerializeProject(const ProjectState& project) {
    string text;
    text += "project_name=" + project.projectName + "\n";
    text += "sprite_x=" + to_string(project.spriteX) + "\n";
    text += "sprite_y=" + to_string(project.spriteY) + "\n";
    text += "sprite_direction=" + to_string(project.spriteDirection) + "\n";
    text += "sprite_size=" + to_string(project.spriteSize) + "\n";
    text += "sprite_visible=" + to_string(project.spriteVisible) + "\n";
    text += "block_count=" + to_string(project.blocks.size()) + "\n";

    for (const auto& b : project.blocks) {
        text += "block=" + to_string(b.blockId) + "|"
                + b.category + "|"
                + b.displayName + "|"
                + to_string(b.number1) + "|"
                + to_string(b.number2) + "|"
                + b.text1 + "|"
                + b.text2 + "\n";
    }
    return text;
}

bool DeserializeProject(ProjectState& project, const string& text) {
    istringstream ss(text);
    string line;
    project.blocks.clear();

    while (getline(ss, line)) {
        if (line.substr(0, 13) == "project_name=")
            project.projectName = line.substr(13);
        else if (line.substr(0, 9) == "sprite_x=")
            project.spriteX = stod(line.substr(9));
        else if (line.substr(0, 9) == "sprite_y=")
            project.spriteY = stod(line.substr(9));
        else if (line.substr(0, 18) == "sprite_direction=")
            project.spriteDirection = stod(line.substr(18));
        else if (line.substr(0, 12) == "sprite_size=")
            project.spriteSize = stod(line.substr(12));
        else if (line.substr(0, 15) == "sprite_visible=")
            project.spriteVisible = stoi(line.substr(15));
        else if (line.substr(0, 6) == "block=") {
            string data = line.substr(6);
            istringstream bs(data);
            string token;
            BlockState b;
            vector<string> tokens;
            while (getline(bs, token, '|'))
                tokens.push_back(token);
            if (tokens.size() >= 7) {
                b.blockId = stoi(tokens[0]);
                b.category = tokens[1];
                b.displayName = tokens[2];
                b.number1 = stod(tokens[3]);
                b.number2 = stod(tokens[4]);
                b.text1 = tokens[5];
                b.text2 = tokens[6];
                project.blocks.push_back(b);
            }
        }
    }
    return true;
}