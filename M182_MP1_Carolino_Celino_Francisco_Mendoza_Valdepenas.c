#include <stdio.h>
#include <string.h>


typedef struct {
    char studentID[10]; // Unique identitfier 2026-12345
    char lastName[50];
    char firstName[50];
    char sex;
    int age;
    char course[20];
    float GWA;
} Student;


// Main Pointer: A global or system-level pointer Student *studentList must point
// to the dynamically allocated block of memory holding all records.

// Counter: An integer variable int recordCount must track the current number of
// students in the array.

// Dynamic Allocation: Use realloc() every time a record is added to or deleted
// from the list to adjust the memory size efficiently.

// Cleanup: The program must call free(studentList) before exiting to release
// allocated memory.

int recordCounter(int arrayNatin){
    //counts teh number of student in the class array
}

int append(int smth){
    //function to be used when appending records
    // appendList = realloc(smth, smth);
}

int loadRecords(){
    // StartUp Routine
    // Reads data from initial file 

    FILE *file = fopen("students.csv", "r");

    if (file == NULL){
        printf("Failed to open the csv file.\n");
        return -1;
    }

    Student students[100];

    /* the number of values that were read successfully from each line*/
    int read;

    /* tracks the number of records read on the file*/
    int records = 0;

    do {

        read = fscanf(file,
                    "%10[^,],%49[^,],%49[^,],%c,%d,%19[^,],%lf\n",
                    students[records].studentID,
                    students[records].lastName,
                    students[records].firstName,
                    &students[records].sex,
                    &students[records].age,
                    students[records].course,
                    &students[records].GWA);

    } while (!feof(file));

    
    if (read != EOF && read != 7) {
        printf("File format incorrect.\n");
        fclose(file);
        return -1;
    }

    if (ferror(file)) {
        printf("Error reading the file.\n");
        fclose(file);
        return -1;
    }

    fclose(file);

    printf("\n%d", records);

    for (int i = 0; i < records; i++){
        printf("%s,%s,%s,%c,%d,%s,%lf\n",
                students[i].studentID,
                students[i].lastName,
                students[i].firstName,
                students[i].sex,
                students[i].age,
                students[i].course,
                students[i].GWA);
        printf("\n");
    }
}

int displayAllRecords(int smth){
    //
}

int sortRecords(int smth){
    //
}

int searchRecord(int smth){
    //
}

int editRecord(int smth){
    //
}

int deleteRecord(int smth){
    //
}

int summarizeRecords(int smth){
    
    // ---------------------
    // Statistical Overview of Student Records

    // Total Number of Students: 20
    // Number of Males: 9
    // Number of Females: 11

    // Age Statistics (in Years)
    // Mean Age: 18
    // Median Age: 19
    // Mode Age: 16

    // Top Academic Honor
    // Valedictorian: Izuku Midoriya
    // GWA: 1.03

    // Latin Honors Count
    // Summa cum laude: 2
    // Magna Cum laude: 2
    // Cum laude: 7
    // ---------------------
}

int saveRecords(int smth){
    //
}

int gwaCalculator(int smth){
    //
}


int main() {

    loadRecords();
    return 0;
}