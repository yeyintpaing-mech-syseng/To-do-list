// A simple command-line to-do app.
// Commands: add, list, done, remove, help, quit.
// Tasks are saved to tasks.txt so they are still there next time.
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// ---------- 1. Data: what is a task? ----------
struct Task {
    std::string text;
    bool done = false;
};

const std::string FILE_NAME = "tasks.txt";

// ---------- 2. Saving and loading ----------
// File format: one task per line, "0 buy milk" or "1 buy milk".
// The first character says whether the task is done.
void saveTasks(const std::vector<Task>& tasks) {
    std::ofstream file(FILE_NAME);
    if (!file) {
        std::cout << "Warning: could not save to " << FILE_NAME << "\n";
        return;
    }
    for (const Task& task : tasks) {
        file << (task.done ? 1 : 0) << " " << task.text << "\n";
    }
}

std::vector<Task> loadTasks() {
    std::vector<Task> tasks;
    std::ifstream file(FILE_NAME);
    if (!file) return tasks;  // no file yet: start with an empty list

    std::string line;
    while (std::getline(file, line)) {
        if (line.size() < 3) continue;  // skip broken or empty lines
        Task task;
        task.done = (line[0] == '1');
        task.text = line.substr(2);  // everything after "0 " or "1 "
        tasks.push_back(task);
    }
    return tasks;
}

// ---------- 3. The actions ----------
void showHelp() {
    std::cout << "Commands:\n"
        << "  add <text>   add a new task\n"
        << "  list         show all tasks\n"
        << "  done <n>     mark task number n as done\n"
        << "  remove <n>   delete task number n\n"
        << "  help         show this message\n"
        << "  quit         save and exit\n";
}

void listTasks(const std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "No tasks yet. Add one with: add <text>\n";
        return;
    }
    for (std::size_t i = 0; i < tasks.size(); i++) {
        std::cout << (i + 1) << ". [" << (tasks[i].done ? "x" : " ") << "] "
            << tasks[i].text << "\n";
    }
}

// Turn the text the user typed ("3") into an index in the vector (2).
// Returns false if it is not a valid task number.
bool parseTaskNumber(const std::string& input, std::size_t taskCount,
    std::size_t& index) {
    try {
        std::size_t used = 0;
        int number = std::stoi(input, &used);
        if (used != input.size()) return false;  // e.g. "3abc"
        if (number < 1 || number > static_cast<int>(taskCount)) return false;
        index = static_cast<std::size_t>(number - 1);
        return true;
    }
    catch (...) {
        return false;  // not a number at all
    }
}

// ---------- 4. Main: the command loop ----------
int main() {
    std::vector<Task> tasks = loadTasks();

    std::cout << "To-Do App. Type 'help' for commands.\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;  // input ended (Ctrl+D / Ctrl+Z)

        // Split the line into the command and the rest.
        std::istringstream stream(line);
        std::string command;
        stream >> command;
        std::string argument;
        std::getline(stream >> std::ws, argument);  // the rest, minus leading spaces

        if (command.empty()) continue;  // user just pressed Enter

        if (command == "add") {
            if (argument.empty()) {
                std::cout << "Please write the task: add <text>\n";
            }
            else {
                tasks.push_back({ argument, false });
                saveTasks(tasks);
                std::cout << "Added: " << argument << "\n";
            }
        }
        else if (command == "list") {
            listTasks(tasks);
        }
        else if (command == "done" || command == "remove") {
            std::size_t index;
            if (!parseTaskNumber(argument, tasks.size(), index)) {
                std::cout << "Please give a valid task number, e.g. " << command
                    << " 1\n";
            }
            else if (command == "done") {
                tasks[index].done = true;
                saveTasks(tasks);
                std::cout << "Marked as done: " << tasks[index].text << "\n";
            }
            else {
                std::cout << "Removed: " << tasks[index].text << "\n";
                tasks.erase(tasks.begin() + static_cast<std::ptrdiff_t>(index));
                saveTasks(tasks);
            }
        }
        else if (command == "help") {
            showHelp();
        }
        else if (command == "quit") {
            break;
        }
        else {
            std::cout << "Unknown command '" << command << "'. Type 'help'.\n";
        }
    }

    saveTasks(tasks);
    std::cout << "Goodbye!\n";
    return 0;
}