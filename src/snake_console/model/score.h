#pragma once
#include <string>

namespace s21 {

int loadTopScore(const std::string& filePath);
void saveTopScore(const std::string& filePath, int score);

}  // namespace s21
