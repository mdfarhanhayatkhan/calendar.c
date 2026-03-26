#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 200
#define MAX_TEXT 100
#define DATA_FILE "tasks.txt"

typedef struct
{
    int day;
    int month;
    int year;
    char text[MAX_TEXT];
} Task;

Task tasks[MAX_TASKS];
int taskCount = 0;

int isLeapYear(int year)
{
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int daysInMonth(int month, int year)
{
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year))
        return 29;
    return days[month - 1];
}

int dayOfWeek(int day, int month, int year)
{
    if (month < 3)
    {
        month += 12;
        year--;
    }

    int k = year % 100;
    int j = year / 100;

    int h = (day + (13 * (month + 1)) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;

    return (h + 6) % 7;
}

void loadTasks()
{
    FILE *file = fopen(DATA_FILE, "r");
    if (file == NULL)
        return;

    taskCount = 0;

    while (taskCount < MAX_TASKS &&
           fscanf(file, "%d %d %d|%99[^\n]\n",
                  &tasks[taskCount].day,
                  &tasks[taskCount].month,
                  &tasks[taskCount].year,
                  tasks[taskCount].text) == 4)
    {
        taskCount++;
    }

    fclose(file);
}

void saveTasks()
{
    FILE *file = fopen(DATA_FILE, "w");
    if (file == NULL)
    {
        printf("Error saving tasks.\n");
        return;
    }

    for (int i = 0; i < taskCount; i++)
    {
        fprintf(file, "%d %d %d|%s\n",
                tasks[i].day,
                tasks[i].month,
                tasks[i].year,
                tasks[i].text);
    }

    fclose(file);
}

void showCalendar(int month, int year)
{
    const char *months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"};

    printf("\n      %s %d\n", months[month - 1], year);
    printf(" Sun Mon Tue Wed Thu Fri Sat\n");

    int startDay = dayOfWeek(1, month, year);
    int totalDays = daysInMonth(month, year);

    for (int i = 0; i < startDay; i++)
        printf("    ");

    for (int day = 1; day <= totalDays; day++)
    {
        printf("%4d", day);
        if ((startDay + day) % 7 == 0)
            printf("\n");
    }
    printf("\n");
}

void addTask()
{
    if (taskCount >= MAX_TASKS)
    {
        printf("Task limit reached.\n");
        return;
    }

    int day, month, year;
    char text[MAX_TEXT];

    printf("Enter day month year: ");
    scanf("%d %d %d", &day, &month, &year);
    getchar();

    if (month < 1 || month > 12 || day < 1 || day > daysInMonth(month, year))
    {
        printf("Invalid date.\n");
        return;
    }

    printf("Enter task: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    tasks[taskCount].day = day;
    tasks[taskCount].month = month;
    tasks[taskCount].year = year;
    strcpy(tasks[taskCount].text, text);

    taskCount++;
    saveTasks();

    printf("Task added successfully.\n");
}

void viewTasksByDate()
{
    int day, month, year;
    int found = 0;

    printf("Enter day month year: ");
    scanf("%d %d %d", &day, &month, &year);

    printf("\nTasks for %02d/%02d/%04d:\n", day, month, year);

    for (int i = 0; i < taskCount; i++)
    {
        if (tasks[i].day == day && tasks[i].month == month && tasks[i].year == year)
        {
            printf("%d. %s\n", i + 1, tasks[i].text);
            found = 1;
        }
    }

    if (!found)
        printf("No tasks found.\n");
}

void deleteTask()
{
    int day, month, year;
    int foundIndexes[MAX_TASKS];
    int foundCount = 0;

    printf("Enter day month year: ");
    scanf("%d %d %d", &day, &month, &year);

    printf("\nTasks for %02d/%02d/%04d:\n", day, month, year);

    for (int i = 0; i < taskCount; i++)
    {
        if (tasks[i].day == day && tasks[i].month == month && tasks[i].year == year)
        {
            printf("%d. %s\n", foundCount + 1, tasks[i].text);
            foundIndexes[foundCount] = i;
            foundCount++;
        }
    }

    if (foundCount == 0)
    {
        printf("No tasks found.\n");
        return;
    }

    int choice;
    printf("Enter task number to delete: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > foundCount)
    {
        printf("Invalid choice.\n");
        return;
    }

    int actualIndex = foundIndexes[choice - 1];

    for (int i = actualIndex; i < taskCount - 1; i++)
        tasks[i] = tasks[i + 1];

    taskCount--;
    saveTasks();

    printf("Task deleted successfully.\n");
}

int main()
{
    int choice, month, year;

    loadTasks();

    do
    {
        printf("\n===== Calendar To-Do List =====\n");
        printf("1. Show Calendar\n");
        printf("2. Add Task\n");
        printf("3. View Tasks by Date\n");
        printf("4. Delete Task\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter month and year: ");
            scanf("%d %d", &month, &year);

            if (month < 1 || month > 12)
                printf("Invalid month.\n");
            else
                showCalendar(month, year);
            break;

        case 2:
            addTask();
            break;

        case 3:
            viewTasksByDate();
            break;

        case 4:
            deleteTask();
            break;

        case 5:
            printf("Goodbye.\n");
            break;

        default:
            printf("Invalid choice.\n");
        }

    } while (choice != 5);

    return 0;
}
