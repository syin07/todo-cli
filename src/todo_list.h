#ifndef TODO_TODO_LIST_H_
#define TODO_TODO_LIST_H_

#include <cstdint>
#include <string>
#include <vector>

struct ListItem {
  int64_t id;
  std::string text;
  std::string category;
  bool done{false};
  std::vector<ListItem> subitems;
};

class TodoList {
 public:
  int64_t Add(std::string text, std::string category,
              std::optional<int64_t> parent_id);
  void Restore(std::string text, std::string category, int64_t id,
               std::optional<int64_t> parent_id);
  bool MarkDone(int64_t id);
  void clear();
  const std::vector<ListItem>& items() const { return items_; }

 private:
  std::vector<ListItem> items_;
  int64_t next_id_{1};
};

#endif  // TODO_TODO_LIST_H_
