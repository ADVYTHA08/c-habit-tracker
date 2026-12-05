# C Habit Streak Tracker

A console-based Habit Streak Tracker developed using the C programming language. The application helps users create daily habits, track completion, monitor streaks, and calculate their overall progress.

## Features

- Add multiple daily habits
- View all saved habits
- Mark habits as completed
- Prevent duplicate completion on the same day
- Track consecutive-day streaks
- Calculate habit completion percentage
- Save habit information using file handling
- Load previously saved habits when the application restarts

## Technologies Used

- C Programming
- Structures and Arrays
- Functions
- Pointers
- Conditional Statements and Loops
- File Handling
- Date and Time Functions

## Project Structure

```text
c-habit-tracker/
├── main.c
├── README.md
└── .gitignore
```

## How to Run

### 1. Clone the repository

```bash
git clone YOUR_REPOSITORY_URL
```

### 2. Navigate to the project directory

```bash
cd c-habit-tracker
```

### 3. Compile the program

```bash
gcc main.c -o habit_tracker
```

### 4. Run the application

On Windows:

```powershell
.\habit_tracker.exe
```

On Linux/macOS:

```bash
./habit_tracker
```

## Application Menu

1. Add Habit
2. View Habits
3. Mark Habit as Completed
4. View Progress
5. Exit

## Data Storage

The application uses a local text file named `habits.txt` to store habit names, completion status, streak counts, and last completion dates.

The file is automatically created when the application saves its first habit.

## Learning Outcomes

This project demonstrates practical implementation of:

- C structures and arrays
- Modular programming using functions
- Pointer-based parameter passing
- File reading and writing
- Date comparison using the time library
- Basic application development and testing

## Future Improvements

- Full daily habit history
- Habit deletion and editing
- Weekly and monthly reports
- Improved streak analytics
- Graphical user interface

---

Developed as part of a four-project mini-project marathon.