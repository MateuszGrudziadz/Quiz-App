#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <functional>
#include <algorithm>
#include <fstream>
#include <sstream>
#include "QuizManager.hpp"
#include "Button.hpp"

// Pomocnicza funkcja: konwersja UTF‑8 do sf::String (UTF‑32)
static sf::String toSf(const std::string& s) {
    return sf::String::fromUtf8(s.begin(), s.end());
}

// Struktura wpisu rankingowego
struct RankingEntry {
    std::string category, name;
    int score, maxQ;
};

int main() {
    // Inicjalizacja okna SFML
    sf::RenderWindow window({800,600}, "Quiz App");
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/DejaVuSans.ttf")) {
        std::cerr << "Nie mozna zaladowac czcionki!\n";
        return 1;
    }

    // Przyciski kategorii
    std::vector<std::string> catLabels = {"Historia","Nauka","Sport","Rankingi"};
    std::vector<std::string> catFiles  = {
        "assets/questions/historia.txt",
        "assets/questions/nauka.txt",
        "assets/questions/sport.txt",
        ""
    };
    std::vector<Button> catBtns;
    for(int i=0;i<4;i++){
        catBtns.emplace_back(sf::Vector2f(400,60), font, catLabels[i]);
        catBtns.back().setPosition(200,120 + i*80);
    }

    // Przygotowanie UI Quizu
    QuizManager quiz;
    std::vector<Question> questions;
    size_t currentQ = 0, totalQ = 0;
    int score = 0;
    sf::Text questionText("", font, 24);
    questionText.setPosition(50,30);
    std::vector<Button> ansBtns;
    for(int i=0;i<4;i++){
        ansBtns.emplace_back(sf::Vector2f(600,50), font, "");
        ansBtns.back().setPosition(100,150 + i*80);
    }

    // Tekst wyników i wpisywania imienia
    sf::Text resultText("", font, 30);
    resultText.setPosition(150,250);
    sf::Text namePrompt(toSf("Wpisz imię i wciśnij Enter:"), font, 24);
    namePrompt.setPosition(100,180);
    sf::Text nameInput("", font, 24);
    nameInput.setPosition(100,220);
    std::string playerName;

    // Ranking
    sf::Text rankingTitle(toSf("Ranking:"), font, 30);
    rankingTitle.setPosition(300,20);
    std::vector<RankingEntry> rankings;
    sf::Text rankingLines[15];
    for(int i=0;i<15;i++){
        rankingLines[i].setFont(font);
        rankingLines[i].setCharacterSize(20);
        rankingLines[i].setPosition(100,80 + i*30);
    }

    // Definicje scen
    enum class Scene { Category, Quiz, Result, NameInput, Rankings };
    Scene scene = Scene::Category;
    int chosenCat=0;

    // Funkcje do zarządzania wynikiem
    auto loadRanking = [&](){
        rankings.clear();
        std::ifstream in("rankings.txt");
        std::string line;
        while (std::getline(in, line)){
            std::istringstream ss(line);
            RankingEntry e;
            std::string sc, max;
            std::getline(ss, e.category,'|');
            std::getline(ss, e.name,'|');
            std::getline(ss, sc,'|');
            std::getline(ss, max,'|');
            e.score = std::stoi(sc);
            e.maxQ = std::stoi(max);
            rankings.push_back(e);
        }
        std::sort(rankings.begin(), rankings.end(),
            [](auto &a, auto &b){ return a.score > b.score; });
    };
    auto saveRanking = [&](){
        std::ofstream out("rankings.txt", std::ios::app);
        out<<catLabels[chosenCat]<<'|'<<playerName<<'|'<<score<<'|'<<totalQ<<"\n";
    };

    // Funkcja: wyświetla pytanie i odpowiedzi
    std::function<void()> loadQ;
    loadQ = [&](){
        if (currentQ>=totalQ) {
            scene = Scene::Result;
            resultText.setString(toSf(
                "Wynik: " + std::to_string(score) + "/" + std::to_string(totalQ) +
                "\nEnter → wpisz imię"
            ));
            return;
        }
        const auto& q = questions[currentQ];
        questionText.setString(toSf(q.questionText));
        std::vector<std::string> opts = {q.optionA,q.optionB,q.optionC,q.optionD};
        for(int i=0;i<4;i++){
            char L='A'+i;
            std::string txt = std::string(1,L)+") " + opts[i];
            ansBtns[i].setText(toSf(txt));
            ansBtns[i].setCallback([&,L,q](){
                if (L == q.correctAnswer) ++score;
                ++currentQ;
                loadQ();
            });
        }
    };

    // Pętla główna renderowania i obsługi zdarzeń
    while(window.isOpen()){
        sf::Event e;
        while(window.pollEvent(e)){
            if(e.type==sf::Event::Closed) window.close();
            switch(scene){
            case Scene::Category:
                for(int i=0;i<4;i++){
                    catBtns[i].handleEvent(e, window);
                    catBtns[i].setCallback([&,i](){
                        chosenCat=i;
                        if (i==3) {
                            loadRanking();
                            scene=Scene::Rankings;
                        } else {
                            quiz.loadQuestions(catFiles[i]);
                            questions = quiz.getRandomQuestions(10);
                            totalQ = questions.size();
                            currentQ = 0;
                            score = 0;
                            scene = Scene::Quiz;
                            loadQ();
                        }
                    });
                }
                break;
            case Scene::Quiz:
                for(auto& b: ansBtns)
                    b.handleEvent(e, window);
                break;
            case Scene::Result:
                if(e.type==sf::Event::KeyPressed && e.key.code==sf::Keyboard::Return){
                    playerName.clear();
                    nameInput.setString("");
                    scene = Scene::NameInput;
                }
                break;
            case Scene::NameInput:
                if(e.type==sf::Event::KeyPressed && e.key.code==sf::Keyboard::Return){
                    saveRanking();
                    scene = Scene::Category;
                } else if(e.type==sf::Event::TextEntered){
                    if(e.text.unicode==8 && !playerName.empty())
                        playerName.pop_back();
                    else if(e.text.unicode>=32 && e.text.unicode<128)
                        playerName += char(e.text.unicode);
                    nameInput.setString(toSf(playerName));
                }
                break;
            case Scene::Rankings:
                if(e.type==sf::Event::KeyPressed)
                    scene = Scene::Category;
                break;
            }
        }

        window.clear(sf::Color(30,30,30));

        // Rysowanie sceny
        if(scene == Scene::Category){
            for(auto &b: catBtns) b.draw(window);
        } else if(scene == Scene::Quiz){
            window.draw(questionText);
            for(auto &b: ansBtns) b.draw(window);
        } else if(scene == Scene::Result){
            window.draw(resultText);
        } else if(scene == Scene::NameInput){
            window.draw(resultText);
            window.draw(namePrompt);
            window.draw(nameInput);
        } else if(scene == Scene::Rankings){
            window.draw(rankingTitle);
            for(int i=0;i<(int)rankings.size() && i<15;i++){
                rankingLines[i].setString(toSf(
                    std::to_string(i+1) + ". " +
                    rankings[i].category + " - " +
                    rankings[i].name + " : " +
                    std::to_string(rankings[i].score) + "/" +
                    std::to_string(rankings[i].maxQ)
                ));
                window.draw(rankingLines[i]);
            }
        }

        window.display();
    }
    return 0;
}
