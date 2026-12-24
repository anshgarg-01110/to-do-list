# To-Do List

A to-do list for the terminal, written in C++. Your tasks are saved to a file, so they are still there the next time you open it.

## Features

- View, add, complete and delete tasks
- Saves automatically after every change
- Rejects empty tasks and invalid menu choices

## Run it

1. Install [SplashKit](https://splashkit.io/installation/), a free library for C++ beginners. It includes the `skm` command used below.
2. Download this project:

   ```bash
   git clone https://github.com/anshgarg-01110/to-do-list.git
   cd to-do-list
   ```

3. Compile and run. On Windows, use the MSYS2 MINGW64 terminal:

   ```bash
   skm clang++ program.cpp -o program
   ./program
   ```

## How tasks are stored

Tasks are kept in `tasks.txt`, one per line. The first character shows whether the task is done:

```text
0|Buy groceries
1|Finish assignment
```

## Built with

C++ (structs, vectors, file input and output) and SplashKit.
