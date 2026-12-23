#include "todo_list.h"

#include <cstdint>
#include <string>
#include <vector>

int64_t TodoList::Add(std::string text, std::string category) {
  ListItem list_item{.id = next_id_, .text = text, .category = category};
  items_.push_back(list_item);
  return next_id_++;
}

bool TodoList::MarkDone(int64_t id) {
  for (auto& item : items_) {
    if (item.id == id) {
      item.done = true;
      return true;
    }
  }
  return false;
}
