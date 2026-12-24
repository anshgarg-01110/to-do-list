// TaskKeeper - SIT102 HD Project
// A to-do list that saves to and loads from tasks.txt (File I/O)

#include "splashkit.h"
#include <fstream>
#include <string>
#include <vector>

using std::ifstream;
using std::ofstream;
using std::string;
using std::vector;

const string TASK_FILE = "tasks.txt";

struct task_data
{
    string description;
    bool done;
};

string read_string(string prompt)
{
    write(prompt);
    return read_line();
}

int read_integer(string prompt)
{
    string line = read_string(prompt);
    while (!is_integer(line))
    {
        write_line("Please enter a whole number.");
        line = read_string(prompt);
    }
    return convert_to_integer(line);
}

int read_integer(string prompt, int min, int max)
{
    int result = read_integer(prompt);
    while (result < min || result > max)
    {
        write_line("Please enter a number between " + std::to_string(min) + " and " + std::to_string(max) + ".");
        result = read_integer(prompt);
    }
    return result;
}

void load_tasks(vector<task_data> &tasks)
{
    ifstream file(TASK_FILE);

    // First run: file doesn't exist yet
    if (!file)
    {
        write_line("No saved tasks found. Starting a new list.");
        return;
    }

    string line;
    // Each line: <done flag>|<description>
    while (getline(file, line))
    {
        if (!line.empty() && line[line.length() - 1] == '\r')
        {
            line = line.substr(0, line.length() - 1);
        }

        if (line.length() < 3 || line[1] != '|')
        {
            continue;
        }

        task_data task;
        task.done = (line[0] == '1');
        task.description = line.substr(2); // everything after "0|"
        tasks.push_back(task);
    }

    file.close();
    write_line("Loaded " + std::to_string(tasks.size()) + " task(s) from " + TASK_FILE);
}

bool save_tasks(const vector<task_data> &tasks)
{
    ofstream file(TASK_FILE);

    if (!file)
    {
        write_line("Error: could not open " + TASK_FILE + " for saving.");
        return false;
    }

    for (int i = 0; i < (int)tasks.size(); i++)
    {
        file << (tasks[i].done ? "1" : "0") << "|" << tasks[i].description << std::endl;
    }

    file.close();
    write_line("Saved " + std::to_string(tasks.size()) + " task(s) to " + TASK_FILE);
    return true;
}

void view_tasks(const vector<task_data> &tasks)
{
    if (tasks.size() == 0)
    {
        write_line("No tasks yet!");
        return;
    }

    write_line("Your tasks:");
    for (int i = 0; i < (int)tasks.size(); i++)
    {
        string box = tasks[i].done ? "[x]" : "[ ]";
        write_line(" " + std::to_string(i + 1) + ". " + box + " " + tasks[i].description);
    }
}

void add_task(vector<task_data> &tasks)
{
    string description = read_string("Task description: ");

    while (description.find_first_not_of(" \t") == string::npos)
    {
        write_line("The description cannot be empty.");
        description = read_string("Task description: ");
    }

    task_data task;
    task.description = description;
    task.done = false;
    tasks.push_back(task);

    write_line("Added: " + description);
}

int select_task(const vector<task_data> &tasks, string prompt)
{
    view_tasks(tasks);
    if (tasks.size() == 0)
    {
        return -1;
    }

    int number = read_integer(prompt, 1, tasks.size());
    return number - 1;
}

void mark_done(vector<task_data> &tasks)
{
    int index = select_task(tasks, "Task number to mark as done: ");
    if (index == -1)
    {
        return;
    }

    if (tasks[index].done)
    {
        write_line("That task is already done.");
    }
    else
    {
        tasks[index].done = true;
        write_line("Marked as done: " + tasks[index].description);
    }
}

void delete_task(vector<task_data> &tasks)
{
    int index = select_task(tasks, "Task number to delete: ");
    if (index == -1)
    {
        return;
    }

    string description = tasks[index].description;
    tasks.erase(tasks.begin() + index);
    write_line("Deleted: " + description);
}

int read_menu_choice()
{
    write_line("");
    write_line("1. View tasks");
    write_line("2. Add task");
    write_line("3. Mark task as done");
    write_line("4. Delete task");
    write_line("0. Save & quit");
    return read_integer("> ", 0, 4);
}

int main()
{
    vector<task_data> tasks;

    write_line("=== TaskKeeper ===");
    load_tasks(tasks);

    int choice;
    do
    {
        choice = read_menu_choice();
        write_line("");

        switch (choice)
        {
        case 1:
            view_tasks(tasks);
            break;
        case 2:
            add_task(tasks);
            save_tasks(tasks); // auto-save after every change
            break;
        case 3:
            mark_done(tasks);
            save_tasks(tasks);
            break;
        case 4:
            delete_task(tasks);
            save_tasks(tasks);
            break;
        case 0:
            if (save_tasks(tasks))
            {
                write_line("Bye!");
            }
            else
            {
                write_line("Warning: your latest changes were NOT saved.");
            }
            break;
        }
    } while (choice != 0);

    return 0;
}