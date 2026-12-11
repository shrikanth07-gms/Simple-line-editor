
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINES 100
#define MAX_LENGTH 200

char document[MAX_LINES][MAX_LENGTH];
int lineCount = 0;

/* Function Prototypes */

void insertLine();
void deleteLine();
void displayDocument();
void saveDocument();
void loadDocument();
void searchWord();
int readInteger(char message[]);
void readText(char message[], char text[], int size);

/* Main Function */

int main()
{
    int choice;

    while (1)
    {
        printf("\n========== SIMPLE LINE EDITOR ==========\n");
        printf("1. Insert a Line\n");
        printf("2. Delete a Line\n");
        printf("3. Display Document\n");
        printf("4. Save Document\n");
        printf("5. Load Document\n");
        printf("6. Search Word\n");
        printf("7. Exit\n");

        choice = readInteger("\nEnter your choice: ");

        switch (choice)
        {
            case 1:
                insertLine();
                break;

            case 2:
                deleteLine();
                break;

            case 3:
                displayDocument();
                break;

            case 4:
                saveDocument();
                break;

            case 5:
                loadDocument();
                break;

            case 6:
                searchWord();
                break;

            case 7:
                printf("\nExiting Line Editor...\n");
                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}

/* Function to Read Integer */

int readInteger(char message[])
{
    char input[50];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
            return 0;

        value = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
        {
            end++;
        }

        if (end != input && *end == '\0')
            return (int)value;

        printf("Please enter a valid number.\n");
    }
}

/* Function to Read Text */

void readText(char message[], char text[], int size)
{
    printf("%s", message);

    if (fgets(text, size, stdin) == NULL)
    {
        text[0] = '\0';
        return;
    }

    if (strchr(text, '\n') == NULL)
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
    }

    text[strcspn(text, "\n")] = '\0';
}

/* Function to Insert a Line */

void insertLine()
{
    int position;
    int i;
    char text[MAX_LENGTH];

    if (lineCount >= MAX_LINES)
    {
        printf("\nDocument is full!\n");
        return;
    }

    position = readInteger("Enter line number: ");

    if (position < 1 || position > lineCount + 1)
    {
        printf("\nInvalid line number!\n");
        return;
    }

    readText("Enter text: ", text, MAX_LENGTH);

    for (i = lineCount; i >= position; i--)
    {
        strcpy(document[i], document[i - 1]);
    }

    strcpy(document[position - 1], text);

    lineCount++;

    printf("\nLine inserted successfully!\n");
}

/* Function to Delete a Line */

void deleteLine()
{
    int position;
    int i;

    if (lineCount == 0)
    {
        printf("\nDocument is empty!\n");
        return;
    }

    position = readInteger("Enter line number to delete: ");

    if (position < 1 || position > lineCount)
    {
        printf("\nInvalid line number!\n");
        return;
    }

    for (i = position - 1; i < lineCount - 1; i++)
    {
        strcpy(document[i], document[i + 1]);
    }

    lineCount--;

    printf("\nLine deleted successfully!\n");
}

/* Function to Display Document */

void displayDocument()
{
    int i;

    if (lineCount == 0)
    {
        printf("\nDocument is empty!\n");
        return;
    }

    printf("\n========== DOCUMENT ==========\n");

    for (i = 0; i < lineCount; i++)
    {
        printf("%d. %s\n", i + 1, document[i]);
    }

    printf("==============================\n");
}

/* Function to Save Document */

void saveDocument()
{
    FILE *fp;
    int i;

    fp = fopen("document.txt", "w");

    if (fp == NULL)
    {
        printf("\nUnable to save document!\n");
        return;
    }

    for (i = 0; i < lineCount; i++)
    {
        fprintf(fp, "%s\n", document[i]);
    }

    fclose(fp);

    printf("\nDocument saved successfully!\n");
}

/* Function to Load Document */

void loadDocument()
{
    FILE *fp;
    char text[MAX_LENGTH];

    fp = fopen("document.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo saved document found!\n");
        return;
    }

    lineCount = 0;

    while (lineCount < MAX_LINES &&
           fgets(text, sizeof(text), fp) != NULL)
    {
        text[strcspn(text, "\r\n")] = '\0';

        strcpy(document[lineCount], text);

        lineCount++;
    }

    fclose(fp);

    printf("\nDocument loaded successfully!\n");
    printf("Total lines loaded: %d\n", lineCount);
}

/* Function to Search a Word */

void searchWord()
{
    char word[MAX_LENGTH];
    int i;
    int found = 0;

    if (lineCount == 0)
    {
        printf("\nDocument is empty!\n");
        return;
    }

    readText("Enter word or phrase to search: ", word, MAX_LENGTH);

    if (word[0] == '\0')
    {
        printf("\nSearch text cannot be empty!\n");
        return;
    }

    printf("\nSearch Results:\n");

    for (i = 0; i < lineCount; i++)
    {
        if (strstr(document[i], word) != NULL)
        {
            printf("Found at line %d: %s\n", i + 1, document[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("\nWord not found!\n");
    }
}
