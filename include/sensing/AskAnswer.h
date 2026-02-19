//
// Created by pc on 2/20/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_ASKANSWER_H
#define SCRATCH_LIKE_PROJECT_ASKANSWER_H

#include <bits/stdc++.h>
using namespace std;

struct AskAnswerState {
    bool hasActiveQuestion;
    string question;
    string answer;
};

void ask_answer_init (AskAnswerState& st);
void ask_question (AskAnswerState& st, const string& q);
void submit_answer (AskAnswerState& st, const string& a);
const string& current_question (const AskAnswerState& st);
const string& last_answer (const AskAnswerState& st);
bool is_waiting_for_answer (const AskAnswerState& st);

#endif //SCRATCH_LIKE_PROJECT_ASKANSWER_H
