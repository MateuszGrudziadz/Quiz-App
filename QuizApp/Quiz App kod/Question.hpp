#pragma once
#include <string>

struct Question {
    std::string questionText;
    std::string optionA;
    std::string optionB;
    std::string optionC;
    std::string optionD;
    char        correctAnswer;  // 'A','B','C' lub 'D'
};
