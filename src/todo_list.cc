#include "todo_list.h"

#include <cstdint>
#include <string>
#include <vector>

void ListItem::Add(std::string text, int64_t parent_id, int64_t id) {
  if (parent_id == id_) {
    subitems_.emplace_back(ListItem(id, text));
    return;
  }
  for (ListItem& item : subitems_) {
    item.Add(text, parent_id, id);
  }
}

bool ListItem::MarkDone(int64_t id) {
  if (id == id_) {
    done_ = true;
    return true;
  }
  bool found;
  for (ListItem& item : subitems_) {
    found = item.MarkDone(id);
    if (found) {
      return true;
    }
  }
  return false;
}
void ListItem::clear() {
  std::erase_if(subitems_, [](ListItem l) { return l.done(); });
  for (ListItem& item : subitems_) {
    item.clear();
  }
}
int64_t TodoList::Add(std::string text, std::optional<int64_t> parent_id) {
  if (!parent_id) {
    items_.push_back(ListItem(next_id_, text));
  } else {
    for (ListItem& item : items_) {
      item.Add(text, parent_id.value(), next_id_);
    }
  }
  return next_id_++;
}
void TodoList::Restore(std::string text, int64_t id,
                       std::optional<int64_t> parent_id) {
  if (!parent_id) {
    items_.push_back(ListItem(id, text));
  } else {
    for (ListItem& item : items_) {
      item.Add(text, parent_id.value(), id);
    }
  }
}
bool TodoList::MarkDone(int64_t id) {
  bool found;
  for (ListItem& item : items_) {
    found = item.MarkDone(id);
    if (found) {
      return true;
    }
  }
  return false;
}
void TodoList::clear() {
  std::erase_if(items_, [](ListItem l) { return l.done(); });
  for (ListItem& item : items_) {
    item.clear();
  }
}
