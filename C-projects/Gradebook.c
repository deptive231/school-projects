

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct
{
    int weight;
    int points; // max allocated points
    float mark; // earned points
    char name[50];
} Comp;

typedef struct
{
    char *letterGrade;
    int compNum;
    int finalGrade;
    char name[50];
    Comp *comp;
} Student;

static int studentArraySize = 0;
// prototypes
void clear();

void validate(float *fNum, int *iNum, int choice, Student *students, Comp *comps, int compNum, int fail);

Comp *components(Student *students, int single, int compNum);

Student *score(int choice);

float weightedFinal(int elm, int sNum, Student *students, int size);

char *numToGrade(float numGrade);

void sum(Student *student, int sNum);

void insertionSort(Student *students);

void search(Student *students, char *target);

int main()
{
    Student *students = NULL;
    // dec of int and float values used for while loops and inputs
    char target[50];
    int exit = 0;
    int userChoice = 0;
    int singleStudent = 0;
    float fNan = NAN;
    while (exit != 1)
    {
        printf("\n======================================\n");
        printf("Weighted Grade Calculation Program\n");
        printf("======================================\n");
        printf("1. Single Student\n2. Multiple Students\n3. Sort Students by Grade\n4. Search for a Student\n5. Exit\nEnter your choice (1/2/3/4/5):");

        if (scanf("%d", &userChoice) == 0)
            validate(&fNan, &userChoice, 2, students, NULL, 0, 1);
        else
            validate(&fNan, &userChoice, 2, students, NULL, 0, 0);

        // switch case
        switch (userChoice)
        {
        case 1: // single student
            students = score(1);
            singleStudent = 1;
            break;
        case 2: // multiple students
            singleStudent = 0;
            studentArraySize = 0;
            students = score(0);
            break;
        case 3: // exit
            if (singleStudent == 0)
                insertionSort(students);
            else
            {
                printf("======================================\nSorting students by final grade...\n======================================\nClass Ranking:\n");
                printf("1. %s - %d (%s)", students[0].name, students[0].finalGrade, students[0].letterGrade);
            }
            break;
        case 4: // exit
            if (singleStudent == 0)
            {
                printf("Enter student name to search: ");
                scanf(" %[^\n]", target);
                search(students, target);
            }
            else
            {
                printf("Enter student name to search: ");
                scanf(" %[^\n]", target);
                if (strcmp(students[0].name, target) == 0)
                    printf("Result: %s - %d (%s)", students[0].name, students[0].finalGrade, students[0].letterGrade);
                else
                    printf("Student not found.");
            }
            break;
        case 5: // exit
            exit = 2;
            break;
        default: // unreachable default message
            printf("UNREACHABLE ERROR!");
            break;
        }

        userChoice = -1;
        if (exit == 2)
            exit = 1;
    } // end MAIN while()

    printf("\n--- HAVE A GOOD DAY! ---\n========================");

} // end main()

void clear()
{
    while (getchar() != '\n')
        ;
}

// function that handles all user input validations for entire program
void validate(float *fNum, int *iNum, int choice, Student *students, Comp *comps, int compNum, int fail)
{
    if (fail == 1)
        clear();

    int failAgain = 1;
    if (choice == 1)
    { // make it greater than 0

        while (1)
        {
            if (*iNum <= 0 && isnan(*fNum) == 1)
            {
                printf("\nInput has to be greater than zero. Try Again: ");
                failAgain = scanf("%d", iNum);
            }
            else if (*iNum == -1 && *fNum <= 0)
            {
                printf("\nInput has to be greater than zero. Try Again: ");
                failAgain = scanf("%f", fNum);
            }
            else if (*iNum > 100)
            {
                printf("\nInput has to be less than 99. Try Again: ");
                failAgain = scanf("%d", iNum);
            }
            else
                break;
            if (failAgain == 0)
                clear();
        }
    }
    else if (choice == 2)
    { // make in between 1-5

        while (1)
        {
            if (*iNum < 1 || *iNum > 5)
            {
                printf("\nChoice has to be (1/2/3/4/5) Try Again: ");
                failAgain = scanf("%d", iNum);
            }
            else
                break;
            if (failAgain == 0)
                clear();
        }
    }
    else if (choice == 3)
    { // make it between 1-100
        while (1)
        {
            if ((*iNum < 0 || *iNum > 100))
            {
                printf("\nInput has to be between 1-100. Try Again: ");
                failAgain = scanf("%d", iNum);
            }

            else
                break;
            if (failAgain == 0)
            {

                clear();
            }
        }
    }

    else if (choice == 4)
    { // make it and other weight sum=100

        int comp = 0;
        int sumWeight = 0;

        while (1)
        {
            sumWeight = 0;
            for (int x = 0; x < compNum; x++)
            {
                comp++;
                sumWeight += comps[x].weight;
            }
            if (sumWeight != 100)
            {
                printf("\nYour course weight's don't add up to 100.\nYou have %d points left. Try Again: ", abs(100 - sumWeight));
                failAgain = scanf("%d", iNum);
            }
            else
            {
                sumWeight = 0;
                break;
            }
            if (failAgain == 0)
                clear();
        }
    }
    else if (choice == 5)
    { // check that it is between 0-max amount of points

        while (1)
        {
            if (*fNum < 0 || *fNum > comps[*iNum].points)
            {
                printf("\nInvalid Score. Must be from 0-%d. Try Again: ", comps[*iNum].points);
                failAgain = scanf("%f", fNum);
            }
            else
                break;
            if (failAgain == 0)
                clear();
        }
    }
    else if (choice == 6)
    {
        int weight = 0;
        while (1)
        {
            weight = 0;
            for (int x = 0; x < compNum; x++)
            {
                weight += comps[x].weight;
            }

            if (((*iNum < 1 || *iNum > 100) || weight > 100))
            {

                if (*iNum < 1 || *iNum > 100)
                {
                    printf("\nWeight has to be between 1-100. Try Again: ");
                    failAgain = scanf("%d", iNum);
                }
                else if (weight > 100)
                {
                    printf("\nYour course weight's exceed 100.\nYou are over by %d points. Try Again: ", (weight - 100));
                    failAgain = scanf("%d", iNum);
                }
            }
            else
                break;
            if (failAgain == 0)
            {

                clear();
            }
        }
    } // end validate
}

Comp *components(Student *students, int single, int compNum)
{
    Comp *courseComp = calloc(compNum, sizeof(Comp));
    int minus1 = -1;
    int forCase5 = 0;
    float nanFor3 = NAN;
    for (int i = 0; i < compNum; i++)
    {
        printf("\nComponent %d:\n", i + 1);
        printf("Name: ");
        scanf(" %[^\n]", courseComp[i].name);

        printf("Weight (as percentage): ");
        if (i + 1 != compNum)
        {
            if (scanf("%d", &courseComp[i].weight) == 0)
                validate(&nanFor3, &courseComp[i].weight, 6, students, courseComp, compNum, 1);
            else
                validate(&nanFor3, &courseComp[i].weight, 6, students, courseComp, compNum, 0);
        }
        else
        {
            if (scanf("%d", &courseComp[i].weight) == 0)
                validate(&nanFor3, &courseComp[i].weight, 4, students, courseComp, compNum, 1);
            else
                validate(&nanFor3, &courseComp[i].weight, 4, students, courseComp, compNum, 0);
        }

        printf("Max Allocated Points: ");
        if (scanf("%d", &courseComp[i].points) == 0)
            validate(&nanFor3, &courseComp[i].points, 1, students, courseComp, compNum, 1);
        else
            validate(&nanFor3, &courseComp[i].points, 1, students, courseComp, compNum, 0);

        if (single == 1)
        {
            forCase5 = i;
            courseComp[i].mark = -1;
            printf("Earned Points: ");
            if (scanf("%f", &courseComp[i].mark) == 0)
                validate(&courseComp[i].mark, &forCase5, 5, students, courseComp, compNum, 1);
            else
                validate(&courseComp[i].mark, &forCase5, 5, students, courseComp, compNum, 0);
        }
    }
    return courseComp;
}

// function to create and modify components
Student *score(int choice)
{
    Student *students = NULL;
    float nanFor3 = NAN;
    if (choice == 1)
    {
        students = realloc(students, 1 * sizeof(Student));

        printf("Enter Student's full name: ");
        scanf(" %[^\n]", students[0].name);
        students[0].compNum = -1;
        printf("Enter number of course components: ");
        if (scanf("%d", &students[0].compNum) == 0)
            validate(&nanFor3, &students[0].compNum, 3, students, NULL, 0, 1);
        else
            validate(&nanFor3, &students[0].compNum, 3, students, NULL, 0, 0);

        students[0].comp = components(students, 1, students[0].compNum);
        students[0].finalGrade = (int)round(weightedFinal(0, 0, students, students[0].compNum) * 100);
        students[0].letterGrade = numToGrade(students[0].finalGrade);
        printf("-- Summary of Scores --\nFinal Weighted Grade: %d%%\nLetter Grade: %s", students[0].finalGrade, students[0].letterGrade);
    } // end if
    else
    {
        int compNum = -1;
        float nanFor3 = NAN;
        printf("Enter number of course components: ");
        if (scanf("%d", &compNum) == 0)
            validate(&nanFor3, &compNum, 3, students, NULL, 0, 1);
        else
            validate(&nanFor3, &compNum, 3, students, NULL, 0, 0);

        Comp *multiComp = components(NULL, 0, compNum);
        char userInput[50];
        int loop = 1;
        int elm = -1;
        int forCase5;
        while (loop == 1)
        {
            printf("\nEnter student's full name (or type DONE to stop): ");
            scanf(" %[^\n]", userInput);
            if (strcmp(userInput, "DONE") != 0)
            {
                elm++;
                students = realloc(students, (elm + 1) * sizeof(Student));

                students[elm].comp = calloc(compNum, sizeof(Comp));
                strcpy(students[elm].name, userInput);
                for (int x = 0; x < compNum; x++)
                {
                    students[elm].comp[x] = multiComp[x];
                    forCase5 = x;
                    printf("Score for "
                           "%s"
                           ": ",
                           students[elm].comp[x].name);
                    students[elm].comp[x].mark = -1;
                    if (scanf("%f", &students[elm].comp[x].mark) == 0)
                        validate(&students[elm].comp[x].mark, &forCase5, 5, students, students[elm].comp, 0, 1);
                    else
                        validate(&students[elm].comp[x].mark, &forCase5, 5, students, students[elm].comp, 0, 0);

                    students[elm].finalGrade = (int)round(weightedFinal(0, elm, students, compNum) * 100);
                    students[elm].letterGrade = numToGrade(students[elm].finalGrade);
                }
            }
            else
                break;
        }
        printf("\n-- Class Summary --");
        for (int u = 0; u <= elm; u++)
        {
            printf("\n%s - %d%% (%s)", students[u].name, (int)round(students[u].finalGrade), students[u].letterGrade);
        }
        sum(students, elm + 1);
        studentArraySize = elm + 1;
        free(multiComp);
    } // end else

    return students;
} // end comp

float weightedFinal(int elm, int sNum, Student *students, int size)
{
    if (elm == size)
        return 0;
    float points = students[sNum].comp[elm].points;
    float weight = students[sNum].comp[elm].weight;
    return ((students[sNum].comp[elm].mark / points) * (weight / 100.00) + weightedFinal(elm + 1, sNum, students, size));
}

char *numToGrade(float numGrade)
{

    int roundGrade = (int)round(numGrade);
    char *charGrade = "";

    if (roundGrade >= 90)
    {
        charGrade = "A+";
    }
    else if (roundGrade >= 85)
    {
        charGrade = "A";
    }
    else if (roundGrade >= 80)
    {
        charGrade = "A-";
    }
    else if (roundGrade >= 75)
    {
        charGrade = "B+";
    }
    else if (roundGrade >= 70)
    {
        charGrade = "B";
    }
    else if (roundGrade >= 65)
    {
        charGrade = "C+";
    }
    else if (roundGrade >= 60)
    {
        charGrade = "C";
    }
    else if (roundGrade >= 50)
    {
        charGrade = "D";
    }
    else
        charGrade = "F";

    return charGrade;
}
void sum(Student *students, int sNum)
{

    float finalGrade[sNum];

    for (int x = 0; x < sNum; x++)
    {
        finalGrade[x] = students[x].finalGrade;
    }
    float avg = 0;
    float biggest = finalGrade[0];
    int bigIndex = 0;
    for (int x = 0; x < sNum; x++)
    {
        if ((x + 1 != sNum) && biggest < finalGrade[x + 1])
        {
            biggest = finalGrade[x + 1];
            bigIndex = x + 1;
        }
        avg += finalGrade[x];
    }

    // insertion sort to sort array
    for (int i = 0; i < sNum; i++)
    {
        float key = finalGrade[i];
        int j = i - 1;
        while (j >= 0 && finalGrade[j] > key)
        {
            finalGrade[j + 1] = finalGrade[j];
            j--;
        }
        finalGrade[j + 1] = key;
    }

    float median = 0;
    if (sNum % 2 != 0)
    {
        median = finalGrade[sNum / 2];
    }
    else
    {
        median = (finalGrade[(sNum / 2) - 1] + finalGrade[(sNum / 2)]) / 2;
    }
    printf("\n\nMaximum: %d%% (Students: %s)\n", (int)round(biggest), students[bigIndex].name);
    printf("Average: %.0f%%\n", round(avg / sNum));
    printf("Median: %d%%\n", (int)round(median));
} // end sum

void insertionSort(Student *students)
{
    Student *sortedStudents = students;

    for (int i = 1; i < studentArraySize; i++)
    {
        int key = sortedStudents[i].finalGrade;
        int j = i - 1;
        Student sKey = sortedStudents[i];
        while (j >= 0 && sortedStudents[j].finalGrade < key)
        {
            sortedStudents[j + 1] = sortedStudents[j];
            j--;
        }
        sortedStudents[j + 1] = sKey;
    }
    printf("======================================\nSorting students by final grade...\n======================================\nClass Ranking:\n");
    for (int x = 0; x < studentArraySize; x++)
    {
        printf("%d. %s - %d (%s)\n", x + 1, sortedStudents[x].name, sortedStudents[x].finalGrade, sortedStudents[x].letterGrade);
    }
}

// search method
void search(Student *students, char *target)
{
    int foundTarget = 0;
    int index = 0;
    for (int i = 0; i < studentArraySize; i++)
    {
        if (strcmp(students[i].name, target) == 0)
        {
            foundTarget = 1;
            index = i;
            break;
        }
    }
    if (foundTarget == 1)
    {
        printf("Result: %s - %d (%s)", students[index].name, students[index].finalGrade, students[index].letterGrade);
    }
    else
    {
        printf("Student not found.");
    }
}
