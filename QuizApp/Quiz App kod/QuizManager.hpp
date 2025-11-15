#pragma once
#include "Question.hpp"
#include <vector>
#include <string>

// Klasa zarządzająca pytaniami quizowymi
class QuizManager {
public:
    bool loadQuestions(const std::string& filename);          // Wczytaj pytania z pliku
    void shuffleQuestions();                                  // Pomieszaj kolejność pytań
    std::vector<Question> getRandomQuestions(int count);      // Pobierz losowe pytania

    size_t getQuestionCount() const { return questions.size(); }
    const Question& getQuestion(size_t idx) const { return questions[idx]; }

private:
    std::vector<Question> questions;  // Przechowuje wszystkie wczytane pytania
};
