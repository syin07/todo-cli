#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "log.h"
#include "todo_list.h"
#include "todo_log.h"

int WriteToLog(Log log, std::vector<ListItem>& list_items,
               int64_t parent_id = 0, int pos = 1) {
  for (ListItem& item : list_items) {
    std::vector<std::string> fields;
    fields.push_back("add");
    fields.push_back(std::to_string(pos));
    fields.push_back(item.text());
    fields.push_back(std::to_string(parent_id));
    Write(log, fields);
    if (item.done()) {
      Write(log, {"done", std::to_string(pos)});
    }
    if (!item.items().empty()) {
      pos = WriteToLog(log, item.items(), pos, pos + 1);
    } else {
      pos++;
    }
  }
  return pos;
}

void PrintItems(std::vector<ListItem>& items, std::string indent = "") {
  size_t pos = 1;
  for (auto& item : items) {
    std::cout << item.id() << " ";
    std::cout << indent;

    if (pos == 1) {  // first one
      std::cout << (items.size() == 1 ? "\u2500" : "\u250C");
    } else if (pos == items.size()) {  // last one
      std::cout << "\u2514";
    } else {
      std::cout << "\u251C";
    }  // middle
    std::cout << "\u2500";

    std::cout << " [" << (item.done() ? "X" : " ") << "] " << item.text()
              << "\n";
    if (!item.items().empty()) {
      std::string ind{pos == items.size() ? "    " : "\u2502   "};
      PrintItems(item.items(), indent + ind);
    }
    pos++;
  }
}

int main(int argc, char* argv[]) {
  std::vector<std::string> args(argv + 1, argv + argc);

  if (args.empty()) {
    std::cerr << "usage: todo add <text> [-p id]\n";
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
      if (args[2] != "-p") {
        std::cerr << "expected [-p] but got '" << args[2] << "'" << "\n";
        return 1;
      }
    } else if (args.size() != 2) {
      std::cerr << "usage: todo add <text> [--category name] [--parent id]\n";
      return 1;
    }
    if (args[1].empty()) {
      std::cerr << "item text cannot be empty\n";
      return 1;
    }

    const std::string& text = args[1];
    std::optional<int64_t> parent_id{args.size() == 4 ? ParseId(args[3])
                                                      : std::nullopt};
    if (text.find("\n") != std::string::npos ||
        text.find("\t") != std::string::npos) {
      std::cerr << "arguments may not contain a new-line character\n";
      return 1;
    }
    todo_list.Add(text, parent_id);
    std::cout << "Added item" << '\n';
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
      std::cout << "Marked item " << id << " as done\n";
    } else {
      std::cerr << "no unfinished item with id " << id << "\n";
      return 1;
    }

  } else if (args[0] == "list") {
    PrintItems(todo_list.items());
  } else if (args[0] == "clear") {
    todo_list.clear();
  } else {
    std::cerr << "unknown command: '" << args[0] << "'\n";
    return 1;
  }

  std::filesystem::remove(std::string(home) + "/.todo.log");
  WriteToLog(log, todo_list.items());

  return 0;
}
