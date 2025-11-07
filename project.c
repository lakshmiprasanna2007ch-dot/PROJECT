#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Temple {
    char name[50];
    char location[50];
    char deity[50];
    int establishedYear;
};

void addRecord();
void displayRecords();
void insertRecord();
void deleteRecord();
void searchRecord();
void writeIntro();

int main() {
    int choice;
    writeIntro();
    while (1) {
        printf("\n========== TEMPLES IN INDIA DATA MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Temple Records\n");
        printf("2. Display All Records\n");
        printf("3. Insert New Record\n");
        printf("4. Delete a Record\n");
        printf("5. Search a Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: insertRecord(); break;
            case 4: deleteRecord(); break;
            case 5: searchRecord(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void writeIntro() {
    FILE *fp;
    fp = fopen("temples.txt", "w");
    if (fp == NULL) return;
    fprintf(fp, "Temples in India are known for their divine atmosphere, ancient architecture, and cultural importance.\n");
    fprintf(fp, "Each temple tells a story of devotion, tradition, and history. Below are details of some well-known temples.\n\n");
    fclose(fp);
}

void addRecord() {
    FILE *fp;
    struct Temple t;
    char ch;
    fp = fopen("temples.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    do {
        printf("\nEnter Temple Name (no spaces): ");
        scanf("%s", t.name);
        printf("Enter Location (no spaces): ");
        scanf("%s", t.location);
        printf("Enter Deity Name (no spaces): ");
        scanf("%s", t.deity);
        printf("Enter Year Established: ");
        scanf("%d", &t.establishedYear);
        fprintf(fp, "%s %s %s %d\n", t.name, t.location, t.deity, t.establishedYear);
        printf("Add another record? (y/n): ");
        scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    fclose(fp);
    printf("Record(s) added successfully!\n");
}

void displayRecords() {
    FILE *fp;
    struct Temple t;
    fp = fopen("temples.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    char line[200];
    printf("\n");
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    fclose(fp);
}

void insertRecord() {
    addRecord();
}

void deleteRecord() {
    FILE *fp, *temp;
    struct Temple t;
    char name[50];
    int found = 0;
    fp = fopen("temples.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    char line[200];
    for (int i = 0; i < 2; i++) {
        if (fgets(line, sizeof(line), fp))
            fputs(line, temp);
    }
    printf("Enter Temple Name to delete: ");
    scanf("%s", name);
    while (fscanf(fp, "%s %s %s %d", t.name, t.location, t.deity, &t.establishedYear) == 4) {
        if (strcmp(t.name, name) != 0)
            fprintf(temp, "%s %s %s %d\n", t.name, t.location, t.deity, t.establishedYear);
        else
            found = 1;
    }
    fclose(fp);
    fclose(temp);
    remove("temples.txt");
    rename("temp.txt", "temples.txt");
    if (found)
        printf("Record deleted successfully.\n");
    else
        printf("Record not found.\n");
}

void searchRecord() {
    FILE *fp;
    struct Temple t;
    char name[50];
    int found = 0;
    fp = fopen("temples.txt", "r");
    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }
    char line[200];
    for (int i = 0; i < 2; i++)
        fgets(line, sizeof(line), fp);
    printf("Enter Temple Name to search: ");
    scanf("%s", name);
    while (fscanf(fp, "%s %s %s %d", t.name, t.location, t.deity, &t.establishedYear) == 4) {
        if (strcmp(t.name, name) == 0) {
            printf("\nRecord Found:\n");
            printf("Temple Name: %s\n", t.name);
            printf("Location: %s\n", t.location);
            printf("Deity: %s\n", t.deity);
            printf("Established Year: %d\n", t.establishedYear);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Record not found!\n");
    fclose(fp);
}
