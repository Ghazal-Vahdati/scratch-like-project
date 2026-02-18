//
// Created by ofogh on 2/12/2026.
//

//int main(){
//    return 0;
//}
#include <iostream>
#include <cmath>
#include "engine.h"

// تابع کمکی برای چاپ نتیجه تست
void assertTest(std::string testName, double actual, double expected) {
    if (std::abs(actual - expected) < 0.0001) {
        std::cout << "[PASS] " << testName << ": Got " << actual << std::endl;
    } else {
        std::cout << "[FAIL] " << testName << ": Expected " << expected << ", but got " << actual << std::endl;
    }
}

int main() {
    Sprite myCat;

    // --- 1. تست ریاضی ساده (2 + 3) ---
    Block num2, num3, plusBlock;
    num2.id = 0; num2.number1 = 2.0; num2.arg1 = nullptr; // عدد 2
    num3.id = 0; num3.number1 = 3.0; num3.arg1 = nullptr; // عدد 3

    plusBlock.id = PLUS;
    plusBlock.arg1 = nullptr; plusBlock.number1 = 2.0; // عدد ثابت 2
    plusBlock.arg2 = nullptr; plusBlock.number2 = 3.0; // عدد ثابت 3
    // در تابع evaluate تو، اولویت با arg هست. پس اگر arg نال باشه، number رو میخونه.

    assertTest("2 + 3", evaluate(&plusBlock, &myCat), 5.0);

    // --- 2. تست متغیر (Score = 10) ---
    // اول متغیر رو میسازیم
    myVariable scoreVar; scoreVar.numValue = 10.0; scoreVar.isString = false;
    myCat.spriteVariables["score"] = scoreVar;

    // بلوک خواندن متغیر
    Block readScore;
    readScore.id = MY_VARIABLE;
    readScore.text1 = "score";
    readScore.arg1 = nullptr;

    assertTest("Read Variable 'score'", evaluate(&readScore, &myCat), 10.0);

    // --- 3. تست ترکیبی (Score * 2) ---
    Block multBlock;
    multBlock.id = MULTIPLY;
    multBlock.arg1 = &readScore; // ورودی اول: بلوک متغیر
    multBlock.arg2 = nullptr; multBlock.number2 = 2.0; // ورودی دوم: عدد 2

    assertTest("Score * 2", evaluate(&multBlock, &myCat), 20.0);

    // --- 4. تست مقایسه (Score > 5) ---
    Block greaterBlock;
    greaterBlock.id = GREATER_THAN;
    greaterBlock.arg1 = &readScore; // 10
    greaterBlock.arg2 = nullptr; greaterBlock.number2 = 5.0; // 5

    assertTest("Score(10) > 5", evaluate(&greaterBlock, &myCat), 1.0); // True = 1.0

    // --- 5. تست منطقی (NOT (Score < 5)) ---
    Block smallerBlock;
    smallerBlock.id = SMALLER_THAN;
    smallerBlock.arg1 = &readScore; // 10
    smallerBlock.arg2 = nullptr; smallerBlock.number2 = 5.0; // 5
    // 10 < 5 -> False (0.0)

    Block notBlock;
    notBlock.id = NOT;
    notBlock.arg1 = &smallerBlock; // نتیجه قبلی رو NOT کن

    assertTest("NOT (Score < 5)", evaluate(&notBlock, &myCat), 1.0); // NOT(False) = True

    return 0;
}
