#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "log.h"
#include "todo_list.h"
#include "todo_log.h"

void PrintItems(const std::vector<ListItem>& items) {
  for (const auto& item : items) {
    std::cout << item.id << ". [" << (item.done ? "X" : " ") << "] "
              << item.text
              << (!item.category.empty() ? (" (" + item.category + ")") : "")
              << "\n";
  }
}

int main(int argc, char* argv[]) {
  std::vector<std::string> args(argv + 1, argv + argc);

  if (args.empty()) {
    std::cerr << "usage: todo add <text> [--category name]\n";
    return 1;
  }

  const char* home = std::getenv("HOME");
  if (home == nullptr) {
    std::cerr << "HOME is not set\n";
    return 1;
  }
  Log log(std::string(home) + "/.todo.log");
  std::optional<TodoList> load_result = Load(log);
  if (!load_result) {
    std::cerr << "loading from log failed\n";
    return 1;
  }
  TodoList todo_list = load_result.value();

  if (args[0] == "add") {
    if (args.size() == 4) {
      if (args[2] != "--category") {
        std::cerr << "expected [--category] but got '" << args[2] << "'"
                  << "\n";
        return 1;
      }
    } else if (args.size() != 2) {
      std::cerr << "usage: todo add <text> [--category name]\n";
      return 1;
    }
    if (args[1].empty()) {
      std::cerr << "item text cannot be empty\n";
      return 1;
    }

    const std::string& text = args[1];
    std::string category{args.size() == 4 ? args[3] : ""};
    if (text.find("\n") != std::string::npos ||
        category.find("\n") != std::string::npos ||
        text.find("\t") != std::string::npos ||
        category.find("\t") != std::string::npos) {
      std::cerr << "arguments may not contain a new-line character\n";
      return 1;
    }

    int64_t id = todo_list.Add(text, category);
    std::vector<std::string> fields;
    fields.push_back("add");
    fields.push_back(std::to_string(id));
    fields.push_back(category);
    fields.push_back(text);
    if (Write(log, fields)) {
      std::cout << "Added item " << id << "\n";
    }
  } else if (args[0] == "done") {
    if (args.size() != 2) {
      std::cerr << "usage: done [id]\n";
      return 1;
    }

    std::optional<int64_t> parse_result = ParseId(args[1]);
    if (!parse_result) {
      std::cerr << "invalid id: '" << args[1] << "'\n";
      return 1;
    }

    int64_t id = parse_result.value();
    if (todo_list.MarkDone(id)) {
      if (Write(log, args)) {
        std::cout << "Marked item " << id << " as done\n";
      }
    } else {
      std::cerr << "no unfinished item with id " << id << "\n";
      return 1;
    }

  } else if (args[0] == "list") {
    PrintItems(todo_list.items());
  } else {
    std::cerr << "unknown command: '" << args[0] << "'\n";
    return 1;
  }

  return 0;
}
