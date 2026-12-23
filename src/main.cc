#include <iostream>

#include "todo_list.h"

int main() {
  TodoList todo_list;

  todo_list.Add("eat breakfast", "daily");
  todo_list.Add("buy food", "school");

  todo_list.MarkDone(1);

  for (const auto& item : todo_list.items()) {
    std::cout << item.id << ". [" << (item.done ? "x" : " ") << "] "
              << item.text << " (" << item.category << ")" << "\n";
  }

  return 0;
}
