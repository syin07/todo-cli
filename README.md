# todo-cli

This todo-list CLI is a small hobby project that I built.

I built this to learn C++, coming from Java, and as a warm-up for writing a small database.

## Demo

```console
$ todo add "buy milk" --category home
Added item
$ todo add "finish calculus homework" --category school
Added item
$ todo add "call grandma"
Added item
$ todo done 1
Marked item 1 as done
$ todo add "finish problems 1-5" --category school --parent 2
$ todo list
1 ┌─ [X] buy milk (home)
2 ├─ [ ] finish calculus homework (school)
3 │   ── [ ] finish problems 1-5
4 └─ [ ] call grandma
$ todo clear
$ todo list
1 ┌─ [ ] finish calculus homework (school)
2 │   ── [ ] finish problems 1-5
3 └─ [ ] call grandma
```

## Setup

You need Linux or macOS, CMake 3.20 or newer, and a C++20 compiler. From the project folder:

```bash
cmake -S . -B build
cmake --build build
```

To run it as `todo` from anywhere, link it into a folder on your `PATH`:

```bash
mkdir -p ~/.local/bin
ln -s "$PWD/build/todo" ~/.local/bin/todo
```

## Work in progress

- [X] Clear function
- [X] Nested printing with tree ascii characters with max depth 1
- [ ] Nested printing with tree ascii characters (need to rewrite all todo_list.cc functions as recursive to support arbitrary depth nesting)
- [ ] Undo
