
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_HABITS 100

// Structure to store habit information
struct Habit {
    char name[50];
    int completed;
    int streak;
    int lastCompletedDay;
    int lastCompletedMonth;
    int lastCompletedYear;
};

// Function to save habits into a file
void saveHabits(struct Habit habits[], int count) {

    FILE *file = fopen("habits.txt", "w");

    if (file == NULL) {
        printf("\nError saving habits!\n");
        return;
    }

    for (int i = 0; i < count; i++) {

        fprintf(file, "%s|%d|%d|%d|%d|%d\n",
            habits[i].name,
            habits[i].completed,
            habits[i].streak,
            habits[i].lastCompletedDay,
            habits[i].lastCompletedMonth,
            habits[i].lastCompletedYear);
    }

    fclose(file);

    printf("\nHabits saved successfully!\n");
}

// Function to load saved habits
int loadHabits(struct Habit habits[]) {

    FILE *file = fopen("habits.txt", "r");

    if (file == NULL) {
        return 0;
    }

    int count = 0;
    char line[256];

    while (count < MAX_HABITS &&
           fgets(line, sizeof(line), file) != NULL) {

        int result = sscanf(line,
            "%49[^|]|%d|%d|%d|%d|%d",
            habits[count].name,
            &habits[count].completed,
            &habits[count].streak,
            &habits[count].lastCompletedDay,
            &habits[count].lastCompletedMonth,
            &habits[count].lastCompletedYear);

        if (result == 6) {
            count++;
        }
    }

    fclose(file);

    return count;
}

// Function to add a new habit
void addHabit(struct Habit habits[], int *count) {

    if (*count >= MAX_HABITS) {
        printf("\nHabit limit reached!\n");
        return;
    }

    printf("\nEnter habit name: ");

    getchar();

    fgets(habits[*count].name, 50, stdin);

    habits[*count].name[
        strcspn(habits[*count].name, "\n")
    ] = '\0';

    habits[*count].completed = 0;
    habits[*count].streak = 0;

    habits[*count].lastCompletedDay = 0;
    habits[*count].lastCompletedMonth = 0;
    habits[*count].lastCompletedYear = 0;

    (*count)++;

    saveHabits(habits, *count);

    printf("\nHabit added successfully!\n");
}

// Function to display all habits
void viewHabits(struct Habit habits[], int count) {

    if (count == 0) {
        printf("\nNo habits added yet!\n");
        return;
    }

    printf("\n------ YOUR HABITS ------\n");

    for (int i = 0; i < count; i++) {

        printf("\n%d. %s", i + 1, habits[i].name);

        if (habits[i].completed == 1)
            printf(" [Completed]");
        else
            printf(" [Pending]");

        printf(" | Streak: %d days\n",
               habits[i].streak);
    }
}

// Function to compare two dates
int isSameDate(struct tm a, struct tm b) {

    return a.tm_mday == b.tm_mday &&
           a.tm_mon == b.tm_mon &&
           a.tm_year == b.tm_year;
}

// Function to check whether a date is yesterday
int isYesterday(struct tm today, struct tm previous) {

    today.tm_mday--;

    mktime(&today);

    return isSameDate(today, previous);
}

// Function to mark a habit as completed
void markCompleted(struct Habit habits[], int count) {

    int number;

    if (count == 0) {
        printf("\nNo habits available!\n");
        return;
    }

    viewHabits(habits, count);

    printf("\nEnter habit number to complete: ");

    scanf("%d", &number);

    if (number < 1 || number > count) {
        printf("\nInvalid habit number!\n");
        return;
    }

    int index = number - 1;

    time_t now = time(NULL);

    struct tm today = *localtime(&now);

    struct tm previous = {0};

    previous.tm_mday = habits[index].lastCompletedDay;
    previous.tm_mon = habits[index].lastCompletedMonth;
    previous.tm_year = habits[index].lastCompletedYear;

    if (habits[index].lastCompletedDay != 0 &&
        isSameDate(today, previous)) {

        printf("\nAlready completed today!\n");
        return;
    }

    if (habits[index].lastCompletedDay == 0) {

        habits[index].streak = 1;

    }
    else if (isYesterday(today, previous)) {

        habits[index].streak++;

    }
    else {

        habits[index].streak = 1;
    }

    habits[index].lastCompletedDay = today.tm_mday;
    habits[index].lastCompletedMonth = today.tm_mon;
    habits[index].lastCompletedYear = today.tm_year;

    habits[index].completed = 1;

    saveHabits(habits, count);

    printf("\n%s marked as completed!\n",
           habits[index].name);

    printf("Current Streak: %d days\n",
           habits[index].streak);
}

// Function to update daily completion status
void updateDailyStatus(struct Habit habits[], int count) {

    time_t now = time(NULL);

    struct tm today = *localtime(&now);

    for (int i = 0; i < count; i++) {

        struct tm previous = {0};

        previous.tm_mday = habits[i].lastCompletedDay;
        previous.tm_mon = habits[i].lastCompletedMonth;
        previous.tm_year = habits[i].lastCompletedYear;

        habits[i].completed =
            habits[i].lastCompletedDay != 0 &&
            isSameDate(today, previous);
    }
}

// Function to calculate habit progress
void viewProgress(struct Habit habits[], int count) {

    int completedCount = 0;

    if (count == 0) {
        printf("\nNo habits available to calculate progress!\n");
        return;
    }

    for (int i = 0; i < count; i++) {

        if (habits[i].completed == 1) {
            completedCount++;
        }
    }

    float percentage =
        ((float)completedCount / count) * 100;

    printf("\n======= YOUR PROGRESS =======\n");

    printf("\nTotal Habits: %d", count);

    printf("\nCompleted Habits: %d",
           completedCount);

    printf("\nPending Habits: %d",
           count - completedCount);

    printf("\nCompletion Percentage: %.2f%%\n",
           percentage);
}

// Main function
int main() {

    struct Habit habits[MAX_HABITS];

    int count = 0;
    int choice;

    // Load previously saved habits
    count = loadHabits(habits);

    printf("\n%d habits loaded successfully!\n", count);

    while (1) {

        updateDailyStatus(habits, count);

        printf("\n==============================\n");
        printf("      HABIT STREAK TRACKER\n");
        printf("==============================\n");

        printf("\n1. Add Habit");
        printf("\n2. View Habits");
        printf("\n3. Mark Habit as Completed");
        printf("\n4. View Progress");
        printf("\n5. Exit");

        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {

            printf("\nInvalid input!\n");
            break;
        }

        switch (choice) {

            case 1:
                addHabit(habits, &count);
                break;

            case 2:
                viewHabits(habits, count);
                break;

            case 3:
                markCompleted(habits, count);
                break;

            case 4:
                viewProgress(habits, count);
                break;

            case 5:
                saveHabits(habits, count);

                printf("\nThank you for using Habit Tracker!\n");

                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
