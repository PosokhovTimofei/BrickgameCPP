#include "score.h"
#include <fstream>

namespace s21 {

int loadTopScore(const std::string& filePath) {
    std::ifstream file(filePath);
    int topScore = 0;
    if (file.is_open()) {
        file >> topScore;
        file.close();
    }
    return topScore;
}

void saveTopScore(const std::string& filePath, int score) {
    std::ofstream file(filePath);
    if (file.is_open()) {
        file << score;
        file.close();
    }
}

}  // namespace s21
