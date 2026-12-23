#ifndef TODO_TODO_LOG_H_
#define TODO_TODO_LOG_H_

#include <optional>
#include <string>
#include <vector>

#include "log.h"
#include "todo_list.h"

std::optional<TodoList> Load(Log log);

bool Write(Log log, const std::vector<std::string>& fields);

std::optional<int64_t> ParseId(const std::string& text);

#endif  // TODO_TODO_LOG_H_
