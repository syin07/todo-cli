#include "todo_log.h"

#include <charconv>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "todo_list.h"

std::vector<std::string> Split(const std::string& line, char separator) {
  std::vector<std::string> fields;
  size_t start = 0;
  size_t end = line.find(separator);
  while (end != std::string::npos) {
    fields.push_back(line.substr(start, end - start));
    start = end + 1;
    end = line.find(separator, start);
  }
  fields.push_back(line.substr(start));
  return fields;
}

std::optional<int64_t> ParseId(const std::string& text) {
  int64_t id;
  const char* first = text.data();
  const char* last = text.data() + text.size();
  std::from_chars_result res = std::from_chars(first, last, id);
  if (res.ptr == last && res.ec == std::errc())
    return id;
  else
    return std::nullopt;
}

std::optional<TodoList> Load(Log log) {
  TodoList list;
  std::vector<std::string> lines = log.ReadAll();

  for (const auto& line : lines) {
    std::vector<std::string> fields = Split(line, '\t');
    if (fields[0] == "add") {
      std::optional<int64_t> id = ParseId(fields[1]);
      if (!id) {
        return std::nullopt;
      }
      const std::string& category = fields[2];
      std::string text{fields[3]};
      std::optional<int64_t> parent_id = ParseId(fields[4]);
      if (parent_id == 0) parent_id = std::nullopt;

      list.Restore(text, category, id.value(), parent_id);
    } else if (fields[0] == "done") {
      if (fields.size() != 2) {
        return std::nullopt;
      }
      std::optional<int64_t> id = ParseId(fields[1]);
      if (!id) {
        return std::nullopt;
      }
      list.MarkDone(id.value());
    } else {
      return std::nullopt;
    }
  }

  return list;
}

bool Write(Log log, const std::vector<std::string>& fields) {
  std::string line;
  for (size_t i = 0; i < fields.size(); i++) {
    const std::string& field = fields[i];
    line += field + ((i < fields.size() - 1) ? "\t" : "");
  }
  return log.Append(line);
}
