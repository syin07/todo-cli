#ifndef TODO_LOG_H_
#define TODO_LOG_H_

#include <fstream>
#include <string>
#include <vector>

class Log {
 public:
  explicit Log(std::string path);

  bool Append(const std::string& line);

  std::vector<std::string> ReadAll() const;

 private:
  std::string path_;
};

#endif  // TODO_LOG_H_
