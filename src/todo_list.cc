#include "todo_list.h"

#include <cstdint>
#include <string>
#include <vector>

int64_t TodoList::Add(std::string text, std::string category,
                      std::optional<int64_t> parent_id) {
  ListItem list_item{.id = next_id_, .text = text, .category = category};
  if (!parent_id)
    items_.push_back(list_item);
  else {
    for (ListItem& li : items_) {
      if (li.id == parent_id.value()) {
        li.subitems.push_back(list_item);
      }
    }
  }
  return next_id_++;
}

void TodoList::Restore(std::string text, std::string category, int64_t id,
                       std::optional<int64_t> parent_id) {
  ListItem list_item{.id = id, .text = text, .category = category};
  if (!parent_id)
    items_.push_back(list_item);
  else {
    for (ListItem& li : items_) {
      if (li.id == parent_id.value()) {
        li.subitems.push_back(list_item);
      }
    }
  }
  next_id_ = id + 1;
}

void TodoList::clear() {
  std::erase_if(items_, [](ListItem l) { return l.done; });
  for (auto& item : items_) {
    std::erase_if(item.subitems, [](ListItem l) { return l.done; });
  }
}

bool TodoList::MarkDone(int64_t id) {
  for (auto& item : items_) {
    if (item.id == id) {
      if (item.done) return false;
      item.done = true;
      return true;
    }
    for (auto& subitem : item.subitems) {
      if (subitem.done) return false;
      subitem.done = true;
      return true;
    }
  }
  return false;
}
