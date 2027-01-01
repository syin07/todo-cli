#ifndef TODO_TODO_LIST_H_
#define TODO_TODO_LIST_H_

#include <cstdint>
#include <string>
#include <vector>

class ListItem {
 public:
  ListItem(int64_t id, std::string text) : id_(id), text_(text), done_(false) {}
  void Add(std::string text, int64_t parent_id, int64_t id);
  bool MarkDone(int64_t id);
  void clear();

  std::string text() { return text_; }
  int64_t id() { return id_; }
  bool done() { return done_; }
  std::vector<ListItem>& items() { return subitems_; }

 private:
  int64_t id_;
  std::string text_;
  bool done_;
  std::vector<ListItem> subitems_;
};

class TodoList {
 public:
  int64_t Add(std::string text, std::optional<int64_t> parent_id);
  void Restore(std::string text, int64_t id, std::optional<int64_t> parent_id);
  bool MarkDone(int64_t id);
  void clear();
  std::vector<ListItem>& items() { return items_; }

 private:
  std::vector<ListItem> items_;
  int64_t next_id_{1};
};

#endif  // TODO_TODO_LIST_H_
