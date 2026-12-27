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
