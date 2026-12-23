#include "log.h"

#include <fstream>
#include <string>

Log::Log(std::string path) : path_(path) {}

bool Log::Append(const std::string& line) {
  std::ofstream file(path_, std::ios::app);
  if (!file) {
    return false;
  }
  file << line << "\n";
  file.flush();
  return file.good();
}

std::vector<std::string> Log::ReadAll() const {
  std::vector<std::string> out;

  std::ifstream file(path_);
  std::string line;
  while (std::getline(file, line)) {
    out.push_back(line);
  }
  return out;
}
