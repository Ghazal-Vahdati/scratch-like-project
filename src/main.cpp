//
// Created by ofogh on 2/12/2026.
//

//int main(){
//    return 0;
//}
#include <iostream>
#include "engine.h"

int main() {
    // 1. ساخت اسپرایت و تنظیمات اولیه
    Sprite myCat;
    myCat.x = 0;
    myCat.y = 0;
    myCat.direction = 0; // جهت 0 در کد ما یعنی راست
    myCat.name = "Sprite1";

    std::cout << "--- Starting Simulation ---" << std::endl;

    // ---------------------------------------------------------
    // ساخت دستی بلوک‌ها (Manually constructing the AST)
    // ---------------------------------------------------------

    // بلوک 1: پرچم سبز (When Green Flag Clicked)
    Block* bFlag = new Block;
    bFlag->id = WHEN_FLAG_CLICKED;
    bFlag->category = EVENTS;

    // بلوک 2: تنظیم متغیر (Set x to 5)
    Block* bSetVar = new Block;
    bSetVar->id = SET_VARIABLE;
    bSetVar->category = VARIABLES;
    bSetVar->text1 = "x";       // نام متغیر
    bSetVar->text2 = "";        // خالی بودن text2 یعنی متغیر عددی است
    bSetVar->number1 = 5.0;     // مقدار 5
    bSetVar->arg1 = nullptr;    // بدون ورودی پیچیده

    // --- ساخت درخت محاسباتی برای ورودی حرکت: (5 / 4) + x ---

    // الف) بلوک تقسیم (5 / 4)
    Block* bDiv = new Block;
    bDiv->id = DIVIDE;
    bDiv->category = OPERATORS;
    bDiv->number1 = 5.0;        // عدد اول
    bDiv->number2 = 4.0;        // عدد دوم
    bDiv->arg1 = nullptr; bDiv->arg2 = nullptr;

    // ب) بلوک خواندن متغیر (x)
    Block* bReadVar = new Block;
    bReadVar->id = MY_VARIABLE; // خواندن متغیر
    bReadVar->category = VARIABLES; // یا OPERATORS بسته به تعریف
    bReadVar->text1 = "x";      // نام متغیر
    bReadVar->arg1 = nullptr;

    // ج) بلوک جمع (+ بین تقسیم و متغیر)
    Block* bPlus = new Block;
    bPlus->id = PLUS;
    bPlus->category = OPERATORS;
    bPlus->arg1 = bDiv;         // ورودی چپ: نتیجه تقسیم
    bPlus->arg2 = bReadVar;     // ورودی راست: مقدار متغیر

    // بلوک 3: حرکت (Move ... steps)
    Block* bMove = new Block;
    bMove->id = MOVE_N_STEPS;
    bMove->category = MOTION;
    bMove->arg1 = bPlus;        // ورودی حرکت: نتیجه جمع کل
    bMove->number1 = 0;         // نادیده گرفته می‌شود چون arg1 دارد

    // ---------------------------------------------------------
    // اتصال زنجیره (Linking Blocks)
    // ---------------------------------------------------------
    bFlag->next = bSetVar;
    bSetVar->next = bMove;
    bMove->next = nullptr;      // پایان برنامه

    // ---------------------------------------------------------
    // اجرا (Execution)
    // ---------------------------------------------------------

    // فرض می‌کنیم onGreenFlagClicked این را صدا زده است
    executeBlocks(bFlag, &myCat);

    // ---------------------------------------------------------
    // بررسی نتایج (Validation)
    // ---------------------------------------------------------
    std::cout << "\n--- Final Results ---" << std::endl;

    // بررسی مقدار متغیر
    // باید 5.0 باشد
    double finalVar = myCat.spriteVariables["x"].numValue;
    if (finalVar == 5.0) {
        std::cout << "[PASS] Variable 'x' is correct: " << finalVar << std::endl;
    } else {
        std::cout << "[FAIL] Variable 'x' is wrong. Got: " << finalVar << std::endl;
    }

    // بررسی مکان نهایی
    // فرمول: 0 + (5/4) + 5 = 6.25
    if (myCat.x == 6.25) {
        std::cout << "[PASS] Sprite moved correctly to X: " << myCat.x << std::endl;
    } else {
        std::cout << "[FAIL] Sprite position is wrong. Got: " << myCat.x << " (Expected 6.25)" << std::endl;
    }

    return 0;
}
