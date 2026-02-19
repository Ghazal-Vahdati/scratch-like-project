#include "sensing/AskAnswer.h"

void ask_answer_init (AskAnswerState& st)
{
    st.hasActiveQuestion = false;
    st.question = "";
    st.answer = "";
}

void ask_question (AskAnswerState& st, const string& q)
{
    st.hasActiveQuestion = true;
    st.question = q;
    st.answer = "";
}

void submit_answer (AskAnswerState& st, const string& a)
{
    st.answer = a;
    st.hasActiveQuestion = false;
}

const string& current_question (const AskAnswerState& st)
{
    return st.question;
}

const string& last_answer (const AskAnswerState& st)
{
    return st.answer;
}

bool is_waiting_for_answer (const AskAnswerState& st)
{
    return st.hasActiveQuestion;
}