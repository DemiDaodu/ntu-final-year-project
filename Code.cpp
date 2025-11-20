#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <ctime>
#include <cctype>
#include <random>
#include <iomanip>
#include <sstream>
#include <cstdlib>

//Quiz question struct
struct Question {
    std::string text;
    std::string correct;
    std::string options[3];
    std::string difficulty;
};

//Struct to store player score entry
struct Score {
    std::string name;
    int points;
    int time;
};

std::string toLower(std::string s) {
    for (char& c : s) c = std::tolower(c);
    return s;
}

std::string trim(const std::string& s) {
    std::string result = s;
    result.erase(0, result.find_first_not_of(" \t\n\r\""));
    result.erase(result.find_last_not_of(" \t\n\r\"") + 1);
    return result;
}

//Shuffles answer options randomly
void shuffleOptions(std::string options[], std::string correct, std::string shuffled[], std::default_random_engine& rng) {
    std::vector<std::string> temp = {correct, options[0], options[1], options[2]};
    std::shuffle(temp.begin(), temp.end(), rng);
    for (int i = 0; i < 4; i++) shuffled[i] = temp[i];
}

void printLine() {
    std::cout << "========================================================\n";
}

void printCentered(const std::string& text) {
    int width = 58;
    int pad = (width - text.size()) / 2;
    std::cout << std::string(pad, ' ') << text << "\n";
}

std::vector<Question> loadQuestions(std::string filename) {
    std::vector<Question> questions;
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cout << "Error: Could not open CSV file.\n";
        return questions;
    }

    std::getline(file, line);
    while (std::getline(file, line)) {
        Question q;
        std::size_t pos = 0;
        std::string token;
        int field = 0;
        while ((pos = line.find(',')) != std::string::npos) {
            token = line.substr(0, pos);
            token = trim(token);
            if (field == 0) q.text = token;
            else if (field == 1) q.correct = token;
            else if (field >= 2 && field <= 4) q.options[field - 2] = token;
            else if (field == 5) q.difficulty = token;
            line.erase(0, pos + 1);
            field++;
        }
        if (field == 5) q.difficulty = trim(line);
        else continue;
        questions.push_back(q);
    }
    file.close();
    return questions;
}

//Save player(s) score(s) to leaderboard
void saveScore(std::vector<Score>& leaderboard, Score s) {
    leaderboard.push_back(s);
    std::ofstream file("leaderboard.txt", std::ios::app);
    file << s.name << "," << s.points << "," << s.time << "\n";
    file.close();
}

//Laods leaderboard from file into vector
std::vector<Score> loadLeaderboard() {
    std::vector<Score> leaderboard;
    std::ifstream file("leaderboard.txt");
    std::string line;

    if (!file.is_open()) return leaderboard;

    while (std::getline(file, line)) {
        Score s;
        std::size_t pos = 0;
        std::string token;
        int field = 0;
        while ((pos = line.find(',')) != std::string::npos) {
            token = line.substr(0, pos);
            if (field == 0) s.name = token;
            else if (field == 1) s.points = std::stoi(token);
            line.erase(0, pos + 1);
            field++;
        }
        s.time = std::stoi(line);
        leaderboard.push_back(s);
    }
    file.close();
    return leaderboard;
}

//Converts a time duration into a readable string
std::string formatTime(int seconds) {
    std::stringstream ss;
    int hours = seconds / 3600;
    int minutes = (seconds % 3600) / 60;
    int remainingSeconds = seconds % 60;

    bool hasHours = hours > 0;
    bool hasMinutes = minutes > 0 || (hours > 0 && remainingSeconds > 0);

    if (hasHours) ss << hours << "h ";
    if (hasMinutes) ss << minutes << "m ";
    if (remainingSeconds > 0 || (!hasHours && !hasMinutes)) ss << remainingSeconds << "s";

    return ss.str();
}

void displayLeaderboard(std::vector<Score> leaderboard) {
    std::sort(leaderboard.begin(), leaderboard.end(), [](Score a, Score b) {
        return a.points > b.points || (a.points == b.points && a.time < b.time);
    });

    size_t maxNameLength = 4;
    size_t maxTimeLength = 4;
    for (const auto& s : leaderboard) {
        if (s.name.length() > maxNameLength) maxNameLength = s.name.length();
        std::string timeStr = formatTime(s.time);
        if (timeStr.length() > maxTimeLength) maxTimeLength = timeStr.length();
    }

    printLine();
    printCentered("🏆 LEADERBOARD 🏆");
    printLine();
    std::cout << "\n\n";
    std::cout << std::left << std::setw(4) << "N⁰  " << std::setw(maxNameLength + 2) << "NAME" 
              << std::setw(8) << "POINTS" << std::setw(maxTimeLength + 2) << "TIME" << "\n\n";
    for (int i = 0; i < leaderboard.size(); i++) {
        std::cout << std::left << std::setw(4) << (i + 1) << std::setw(maxNameLength + 2) << leaderboard[i].name 
                  << std::setw(8) << leaderboard[i].points << std::setw(maxTimeLength + 2) << formatTime(leaderboard[i].time) << "\n\n";
    }
}

void playGame(std::vector<Question>& questions, std::default_random_engine& rng) {
    std::string input;
    std::vector<Question> selectedQuestions;

    //Difficulty selction loop
    bool validDifficulty = false;
    while (!validDifficulty) {
        printLine();
        printCentered("SELECT DIFFICULTY");
        printLine();
        std::cout << "\n1) BASIC\n\n2) INTERMEDIATE\n\n3) ADVANCED\n\n4) SELECT ALL\n\n5) RANDOM QUESTIONS\n\n> ";
        std::getline(std::cin, input);
        input = toLower(input);
        input = trim(input);
        std::cout << "\n";

        std::string selectedDifficulty;
        if (input == "1") {
            selectedDifficulty = "basic";
            validDifficulty = true;
        } else if (input == "2") {
            selectedDifficulty = "intermediate";
            validDifficulty = true;
        } else if (input == "3") {
            selectedDifficulty = "advanced";
            validDifficulty = true;
        } else if (input == "4") {
            selectedQuestions = questions;
            validDifficulty = true;
        } else if (input == "5") {
            selectedQuestions = questions;
            std::shuffle(selectedQuestions.begin(), selectedQuestions.end(), rng);
            validDifficulty = true;
        } else {
            std::cout << "\nINVALID INPUT - Please enter 1, 2, 3, 4, or 5\n\n";
            continue;
        }

        if (!selectedDifficulty.empty()) {
            for (auto& q : questions) {
                if (toLower(q.difficulty) == selectedDifficulty) {
                    selectedQuestions.push_back(q);
                }
            }
        }

        if (selectedQuestions.empty()) {
            std::cout << "No questions available for this difficulty.\n";
            return;
        }
    }

    //Number of questions selection loop
    int numQuestions;
    bool validNumQuestions = false;
    while (!validNumQuestions) {
        printLine();
        printCentered("NUMBER OF QUESTIONS");
        printLine();
        std::cout << "\n\n1 - " << selectedQuestions.size() << "\n\n> ";
        std::getline(std::cin, input);
        std::cout << "\n";
        if (input.empty()) {
            std::cout << "\nINVALID INPUT - Please enter a number between 1 and " << selectedQuestions.size() << "\n\n";
            continue;
        }
        try {
            numQuestions = std::stoi(input);
            if (numQuestions < 1 || numQuestions > selectedQuestions.size()) {
                std::cout << "\nINVALID INPUT - Please enter a number between 1 and " << selectedQuestions.size() << "\n\n";
                continue;
            }
            validNumQuestions = true;
        } catch (...) {
            std::cout << "\nINVALID INPUT - Please enter a valid number between 1 and " << selectedQuestions.size() << "\n\n";
            continue;
        }
    }
    bool validStart = false;
    while (!validStart) {
        printLine();
        std::cout << "\n";
        std::cout << "1) START GAME\n\n2) QUIT TO MENU (AT ANYTIME)\n\n> ";
        std::getline(std::cin, input);
        input = toLower(input);
        std::cout << "\n";
        if (input == "1") {
            printLine();
            validStart = true;
        } else if (input == "2") {
            printLine();
            std::cout << "GOODBYE\n";
            printLine();
            std::cout << "\n";
            return;
        } else {
            std::cout << "\nINVALID INPUT - Please enter 1 or 2\n\n";
            continue;
        }
    }

    int points = 0, timeLimit = numQuestions * 60;
    std::time_t startTime = std::time(0);
    std::vector<std::pair<std::string, bool>> results;

    for (int i = 0; i < numQuestions; i++) {
        int timeRemaining = timeLimit - (std::time(0) - startTime);
        if (timeRemaining <= 0) {
            std::cout << "⏰ TIME’S UP!\n";
            for (int j = i; j < numQuestions; j++) {
                results.push_back({"", false});
            }
            break;
        }

        bool validInput = false;
        while (!validInput) {
            timeRemaining = timeLimit - (std::time(0) - startTime);
            if (timeRemaining <= 0) {
                std::cout << "⏰ TIME’S UP!\n";
                for (int j = i; j < numQuestions; j++) {
                    results.push_back({"", false});
                }
                goto endGame;
            }

            //Display questions and options
            std::string shuffled[4];
            std::string correct = selectedQuestions[i].correct;
            shuffleOptions(selectedQuestions[i].options, correct, shuffled, rng);

            std::cout << "\n";
            printLine();
            std::cout << "\nTIMER- " << formatTime(timeRemaining) << "\t" << "POINTS- " << points << "/" << numQuestions * 5 << "\t" << "QUESTIONS LEFT- " << numQuestions - i << "\n\n";
            std::cout << std::string(18, ' ') << "QUESTION " << i + 1 << std::string(18, ' ') << "\n\n";
            std::cout << selectedQuestions[i].text << "\n\n";
            std::cout << "A) " << shuffled[0] << "  B) " << shuffled[1] << "  C) " << shuffled[2] << "  D) " << shuffled[3] << "\n\n\n> ";
            
            std::getline(std::cin, input);
            input = toLower(input);

            if (input == "2") {
                std::cout << "\n";
                printLine();
                std::cout << "\nARE YOU SURE YOU WANT TO QUIT? \n\n1) YES  \n\n2) NO\n\n> ";
                std::getline(std::cin, input);
                input = toLower(input);
                if (input == "1") {
                    bool validSave = false;
                    while (!validSave) {
                        std::cout << "\nSAVE PROGRESS? \n\n1) YES \n\n2) NO\n\n> ";
                        std::getline(std::cin, input);
                        input = toLower(input);
                        if (input == "1") {
                            bool validName = false;
                            while (!validName) {
                                std::cout << "\nINPUT NAME\n\n> ";
                                std::getline(std::cin, input);
                                std::vector<Score> leaderboard = loadLeaderboard();
                                bool nameTaken = false;
                                for (auto& s : leaderboard) {
                                    if (s.name == input) {
                                        std::cout << "\nNAME IS ALREADY TAKEN - Please try again\n\n";
                                        nameTaken = true;
                                        break;
                                    }
                                }
                                if (!nameTaken) {
                                    validName = true;
                                    Score newScore;
                                    newScore.name = input;
                                    newScore.points = points;
                                    newScore.time = (int)(std::time(0) - startTime);
                                    saveScore(leaderboard, newScore);
                                }
                            }
                            validSave = true;
                        } else if (input == "2") {
                            validSave = true;
                        } else {
                            std::cout << "\nINVALID INPUT - Please enter 1 or 2\n\n";
                            continue;
                        }
                    }
                    std::cout << "\nDisplaying leaderboard...\n";
                    displayLeaderboard(loadLeaderboard());
                    std::cout << "\nGOODBYE\n\n";
                    std::exit(0);
                } else if (input == "2") {
                    printLine();
                } else {
                    std::cout << "\nINVALID INPUT - Please enter 1 or 2\n\n";
                    continue;
                }
                validInput = false;
            } else {
                std::string userAnswer = (input == "a" || input == shuffled[0]) ? shuffled[0] :
                                        (input == "b" || input == shuffled[1]) ? shuffled[1] :
                                        (input == "c" || input == shuffled[2]) ? shuffled[2] :
                                        (input == "d" || input == shuffled[3]) ? shuffled[3] : "";
                if (userAnswer.empty()) {
                    std::cout << "\nINVALID INPUT - Please enter A, B, C, or D\n\n";
                    continue;
                }

                bool correctAnswer = (userAnswer == correct);
                points += correctAnswer ? 5 : 0;
                results.push_back({userAnswer, correctAnswer});
                validInput = true;
            }
        }
    }

endGame:
    int timeTaken = std::time(0) - startTime;
    int correctAnswers = results.size() > 0 ? std::count_if(results.begin(), results.end(), [](const auto& r) { return r.second; }) : 0;
    std::cout << "\n";
    printLine();
    printCentered("RESULT");
    printLine();
    std::cout << "\nSCORE- " << correctAnswers << "/" << numQuestions << "\t" << "POINTS- " << points << "/" << numQuestions * 5 << "\t" << "TIME- " << formatTime(timeTaken) << "\n\n";

    for (int i = 0; i < numQuestions; i++) {
        std::cout << "\nQuestion " << i + 1 << "\n\n";
        if (i < results.size() && !results[i].first.empty()) {
            std::cout << results[i].first << " - " << (results[i].second ? "✅ CORRECT" : "❌ INCORRECT") << "\n\n\n";
            if (!results[i].second) std::cout << "ANSWER- " << selectedQuestions[i].correct << "\n\n\n";
        } else {
            std::cout << "ANSWER- " << selectedQuestions[i].correct << "\n\n\n";
        }
    }

    //Save score prompt
    bool validSaveChoice = false;
    while (!validSaveChoice) {
        printLine();
        printCentered("SAVE SCORE?");
        printLine();
        std::cout << "\n\n1) YES  \n\n2) NO\n\n> ";
        std::getline(std::cin, input);
        input = toLower(input);
        if (input == "1") {
            bool validName = false;
            while (!validName) {
                std::cout << "\nINPUT NAME\n\n> ";
                std::getline(std::cin, input);
                std::vector<Score> leaderboard = loadLeaderboard();
                bool nameTaken = false;
                for (auto& s : leaderboard) {
                    if (s.name == input) {
                        std::cout << "\nNAME IS ALREADY TAKEN - Please try again\n\n";
                        nameTaken = true;
                        break;
                    }
                }
                if (!nameTaken) {
                    validName = true;
                    Score newScore;
                    newScore.name = input;
                    newScore.points = points;
                    newScore.time = timeTaken;
                    saveScore(leaderboard, newScore);
                }
            }

            //Display leaderboard prompt
            bool validRankingChoice = false;
            while (!validRankingChoice) {
                std::cout << "\nDISPLAY RANKING? \n\n1) YES  \n\n2) NO\n\n> ";
                std::getline(std::cin, input);
                input = toLower(input);
                std::cout << "\n";
                if (input == "1") {
                    displayLeaderboard(loadLeaderboard());
                    std::cout << "\nGOODBYE\n\n";
                    std::exit(0);
                } else if (input == "2") {
                    std::cout << "\nGOODBYE\n\n";
                    validRankingChoice = true;
                } else {
                    std::cout << "\nINVALID INPUT - Please enter 1 or 2\n\n";
                    continue;
                }
            }
            validSaveChoice = true;
        } else if (input == "2") {
            std::cout << "\nGOODBYE\n\n";
            validSaveChoice = true;
        } else {
            std::cout << "\nINVALID INPUT - Please enter 1 or 2\n\n";
            continue;
        }
    }
}

void runTests(std::vector<Question>& questions) {
    std::cout << "Running tests...\n";
    std::cout << "Can read from CSV? " << (questions.size() > 0 ? "YES" : "NO") << "\n";
}

int main() {
    std::default_random_engine rng(std::time(0));
    std::vector<Question> questions = loadQuestions("basic_geography_questions.csv");
    runTests(questions);

    std::string input;
    bool quitProgram = false;
    while (!quitProgram) {
        std::cout << "\n";
        printLine();
        printCentered("🌍 GEOGRAPHY QUIZ GAME 🌍");
        printLine();
        std::cout << "\n1) PLAY GAME\n\n2) VIEW LEADERBOARD\n\n3) QUIT\n\n> ";
        std::getline(std::cin, input);
        input = toLower(input);
        std::cout << "\n";
        if (input == "1") {
            playGame(questions, rng);
        } else if (input == "2") {
            displayLeaderboard(loadLeaderboard());
            std::cout << "\nGOODBYE\n\n";
            quitProgram = true;
        } else if (input == "3") {
            std::cout << "\nGOODBYE\n\n";
            quitProgram = true;
        } else {
            std::cout << "\nINVALID INPUT - Please enter 1, 2, or 3\n\n";
            continue;
        }
    }
    return 0;
}