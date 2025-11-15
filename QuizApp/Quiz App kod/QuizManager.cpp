#include "QuizManager.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <random>

// Wczytuje pytania z pliku tekstowego
bool QuizManager::loadQuestions(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Nie mozna otworzyc pliku: " << filename << "\n";
        return false;
    }

    questions.clear(); // Reset listy pytań
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue; // Pomijaj puste linie
        Question q;
        q.questionText = line;
        std::getline(file, q.optionA);
        std::getline(file, q.optionB);
        std::getline(file, q.optionC);
        std::getline(file, q.optionD);
        std::getline(file, line);
        q.correctAnswer = line.empty() ? 'A' : line[0];
        questions.push_back(q);
    }
    return true;
}

// Mieszanie kolejności pytań
void QuizManager::shuffleQuestions() {
    std::shuffle(questions.begin(), questions.end(),
                 std::mt19937{std::random_device{}()});
}

// Zwraca określoną liczbę losowych pytań
std::vector<Question> QuizManager::getRandomQuestions(int count) {
    shuffleQuestions();
    if (count > (int)questions.size()) count = (int)questions.size();
    return { questions.begin(), questions.begin() + count };
}
