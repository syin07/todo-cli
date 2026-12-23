#include <iostream>
#include <string>
#include <vector>

#include "todo_list.h"

void PrintItems(const std::vector<ListItem>& items) {
  for (const auto& item : items) {
    std::cout << item.id << ". [" << (item.done ? "x" : " ") << "] "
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

  TodoList todo_list;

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
    int64_t id = todo_list.Add(text, category);
    std::cout << "Added item " << id << "\n";
  } else if (args[0] == "list") {
    PrintItems(todo_list.items());
  } else {
    std::cerr << "unknown command: '" << args[0] << "'\n";
    return 1;
  }

  return 0;
}
