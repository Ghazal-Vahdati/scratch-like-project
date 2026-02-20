//
// Created by ofogh on 2/12/2026.
//


//int main(){
//
//    return 0;
//}
#include <iostream>
#include <cmath>
#include "engine.h"

// Helper functions for checking
void check(std::string name, double actual, double expected) {
    if (std::abs(actual - expected) < 0.01) {
        std::cout << "[PASS] " << name << ": Got " << actual << std::endl;
    } else {
        std::cout << "[FAIL] " << name << ": Expected " << expected << ", but got " << actual << std::endl;
    }
}
double getVar(Sprite& s, std::string n) {
    return s.spriteVariables.count(n) ? s.spriteVariables.at(n).numValue : 0;
}

int main() {
    // ---------------------------------------------------------
    // 1. مقداردهی کامل اسپرایت
    // ---------------------------------------------------------
    Sprite myCat;
    myCat.name = "TestCat";
    myCat.x = 0;
    myCat.y = 0;
    myCat.direction = 0; // 0 = Right (Math system)
    myCat.size = 100;
    myCat.isVisible = true;
    myCat.costume = 1;
    myCat.numberOfCostumes = 1;
    myCat.firstBlock = nullptr;
    // myCat.spriteVariables is empty by default

    std::cout << "--- STARTING LOGIC BOMB TEST (FULL INIT) ---" << std::endl;

    // ---------------------------------------------------------
    // 2. ساخت و مقداردهی کامل تمام بلوک‌ها
    // ---------------------------------------------------------

    // --- Initial Setup ---
    Block* bSetMult = new Block();
    bSetMult->id = SET_VARIABLE; bSetMult->category = VARIABLES;
    bSetMult->number1 = 5.0; bSetMult->number2 = 0;
    bSetMult->text1 = "multiplier"; bSetMult->text2 = "";
    bSetMult->arg1 = nullptr; bSetMult->arg2 = nullptr;
    bSetMult->substack = nullptr; bSetMult->substack2 = nullptr;

    Block* bSetTotal = new Block();
    bSetTotal->id = SET_VARIABLE; bSetTotal->category = VARIABLES;
    bSetTotal->number1 = 0.0; bSetTotal->number2 = 0;
    bSetTotal->text1 = "totalSteps"; bSetTotal->text2 = "";
    bSetTotal->arg1 = nullptr; bSetTotal->arg2 = nullptr;
    bSetTotal->substack = nullptr; bSetTotal->substack2 = nullptr;

    // --- Inner Loop Body ---
    Block* bReadMultForInner = new Block();
    bReadMultForInner->id = MY_VARIABLE; bReadMultForInner->category = VARIABLES;
    bReadMultForInner->text1 = "multiplier";

    Block* bChangeTotal = new Block();
    bChangeTotal->id = CHANGE_VARIABLE; bChangeTotal->category = VARIABLES;
    bChangeTotal->text1 = "totalSteps";
    bChangeTotal->arg1 = bReadMultForInner; // <- Nested Block

    // --- Inner Loop ---
    Block* bReadMultForRepeat = new Block();
    bReadMultForRepeat->id = MY_VARIABLE; bReadMultForRepeat->category = VARIABLES;
    bReadMultForRepeat->text1 = "multiplier";

    Block* bInnerRepeat = new Block();
    bInnerRepeat->id = REPEAT; bInnerRepeat->category = CONTROL;
    bInnerRepeat->arg1 = bReadMultForRepeat;
    bInnerRepeat->substack = bChangeTotal;

    // --- Outer Loop Body ---
    Block* bReadMultForIf = new Block();
    bReadMultForIf->id = MY_VARIABLE; bReadMultForIf->category = VARIABLES;
    bReadMultForIf->text1 = "multiplier";

    Block* bConst2 = new Block(); bConst2->number1 = 2.0;
    Block* bRemainder = new Block();
    bRemainder->id = REMAINDER; bRemainder->category = OPERATORS;
    bRemainder->arg1 = bReadMultForIf; bRemainder->arg2 = bConst2;

    Block* bConst0 = new Block(); bConst0->number1 = 0.0;
    Block* bIfCond = new Block();
    bIfCond->id = EQUALS; bIfCond->category = OPERATORS;
    bIfCond->arg1 = bRemainder; bIfCond->arg2 = bConst0;

    Block* bSaySkip = new Block();
    bSaySkip->id = SAY_TEXT; bSaySkip->category = LOOKS;
    bSaySkip->text1 = "Skip!";

    Block* bIfElse = new Block();
    bIfElse->id = IF_THEN_ELSE; bIfElse->category = CONTROL;
    bIfElse->arg1 = bIfCond;
    bIfElse->substack = bSaySkip;
    bIfElse->substack2 = bInnerRepeat;

    Block* bChangeMult = new Block();
    bChangeMult->id = CHANGE_VARIABLE; bChangeMult->category = VARIABLES;
    bChangeMult->number1 = -1.0;
    bChangeMult->text1 = "multiplier";

    bIfElse->next = bChangeMult;
    bChangeMult->next = nullptr;

    // --- Outer Loop ---
    Block* bOuterRepeat = new Block();
    bOuterRepeat->id = REPEAT; bOuterRepeat->category = CONTROL;
    bOuterRepeat->number1 = 5.0;
    bOuterRepeat->substack = bIfElse;

    // --- Final Move ---
    Block* bReadTotal = new Block();
    bReadTotal->id = MY_VARIABLE; bReadTotal->category = VARIABLES;
    bReadTotal->text1 = "totalSteps";

    Block* bFinalMove = new Block();
    bFinalMove->id = MOVE_N_STEPS; bFinalMove->category = MOTION;
    bFinalMove->arg1 = bReadTotal;

    // --- 3. Main Execution Chain ---
    bSetMult->next = bSetTotal;
    bSetTotal->next = bOuterRepeat;
    bOuterRepeat->next = bFinalMove;
    bFinalMove->next = nullptr;

    // --- 4. Run ---
    executeBlocks(bSetMult, &myCat);

    // --- 5. Verify ---
    std::cout << "\n--- FINAL BOMB RESULTS ---" << std::endl;
    check("Final 'multiplier'", getVar(myCat, "multiplier"), 0.0);
    check("Final 'totalSteps'", getVar(myCat, "totalSteps"), 35.0);
    check("Final X Position", myCat.x, 35.0);

    return 0;
}
