# Task-Management-CLI

A simple C++ command-line application to manage daily tasks with persistent CSV storage.

## Features

- Add tasks with:
  - Title
  - Due date (`YYYY-MM-DD`)
  - Priority (`1=High`, `2=Med`, `3=Low`)
- View all tasks in a table format
- Mark tasks as completed
- Delete tasks by ID
- Search tasks by keyword in title
- View task summary (total and completed)
- Sort tasks by priority (high to low, then by due date)
- Save tasks to `tasks.csv` and load them automatically on startup

## Project Structure

- `/home/runner/work/Task-Management-CLI/Task-Management-CLI/TaskManager_CLI.cpp` – main source code
- `/home/runner/work/Task-Management-CLI/Task-Management-CLI/tasks.csv` – task data file
- `/home/runner/work/Task-Management-CLI/Task-Management-CLI/README.md` – documentation

## Requirements

- A C++ compiler with C++11+ support (`g++` recommended)

## Build

From repository root:

```bash
g++ TaskManager_CLI.cpp -o taskmgr
```

## Run

```bash
./taskmgr
```

## Menu Options

1. Add Task  
2. View All Tasks  
3. Mark Complete  
4. Delete Task  
5. Search Tasks (keyword)  
6. View Summary  
7. Sort by Priority  
8. Save & Exit

## Data Storage

- Tasks are stored in `tasks.csv` in CSV format.
- Data is loaded when the program starts.
- Data is written when you choose **Save & Exit**.

## Notes

- Titles containing commas are sanitized during save.
- Task IDs are auto-incremented based on existing data.