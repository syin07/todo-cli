#include "todo_list.h"

#include <cstdint>
#include <string>
#include <vector>

int64_t TodoList::Add(std::string text, std::string category) {
  ListItem list_item{.id = next_id_, .text = text, .category = category};
  items_.push_back(list_item);
  return next_id_++;
}

void TodoList::Restore(std::string text, std::string category, int64_t id) {
  ListItem list_item{.id = id, .text = text, .category = category};
  items_.push_back(list_item);
  next_id_ = id + 1;
}

void TodoList::clear() {
  std::erase_if(items_, [](ListItem l) { return l.done; });
}

bool TodoList::MarkDone(int64_t id) {
  for (auto& item : items_) {
    if (item.id == id) {
      if (item.done) return false;
      item.done = true;
      return true;
    }
  }
  return false;
}
