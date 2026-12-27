# C++ To-Do CLI

A simple command-line to-do app written in C++17 with no external libraries. Add tasks, list them, mark them as done and remove them. Tasks are saved to a text file, so they are still there the next time you run the program.

## Features

- Add, list, complete and remove tasks
- Tasks are saved automatically to `tasks.txt`
- Input validation: bad commands and invalid task numbers show a helpful message instead of crashing
- Single source file, no dependencies

## Example

```
To-Do App. Type 'help' for commands.
> add Buy milk
Added: Buy milk
> add Learn C++ pointers
Added: Learn C++ pointers
> list
1. [ ] Buy milk
2. [ ] Learn C++ pointers
> done 2
Marked as done: Learn C++ pointers
> remove 1
Removed: Buy milk
> list
1. [x] Learn C++ pointers
> quit
Goodbye!
```

## Commands

| Command | What it does |
|---|---|
| `add <text>` | Add a new task |
| `list` | Show all tasks |
| `done <n>` | Mark task number `n` as done |
| `remove <n>` | Delete task number `n` |
| `help` | Show the list of commands |
| `quit` | Save and exit |

## Build and run

You need a C++17 compiler such as `g++`, `clang++` or Visual Studio.

```
g++ -std=c++17 -O2 main.cpp -o todo
./todo
```

On Windows with Visual Studio, create a Console App, paste in the contents of `main.cpp` and press Ctrl + F5.

## How it works

- **`Task` struct** holds the task text and whether it is done.
- **`std::vector<Task>`** stores all tasks in memory.
- **`loadTasks` / `saveTasks`** read and write `tasks.txt`, one task per line. A leading `1` or `0` marks done or not done.
- **`parseTaskNumber`** safely converts the text a user types into a position in the list.
- **Main loop** reads a line, splits it into a command and an argument, and runs the matching action.

## Concepts practised

Structs, `std::vector`, functions, references and `const`, string parsing with `std::istringstream`, file I/O with `std::ifstream` and `std::ofstream`, exception handling and input validation.

## Ideas for improvement

- An `undo` command
- Task priorities (high, medium, low)
- A `clear` command that removes all finished tasks
- Due dates and sorting
- Unit tests with Catch2 or GoogleTest
