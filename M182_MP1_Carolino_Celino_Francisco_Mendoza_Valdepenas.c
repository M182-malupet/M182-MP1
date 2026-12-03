#include <stdio.h>
#include <string.h>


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

int realloc(int smth){
    //function to be used when appending records
}

int loadRecords(int smth){
    // StartUp Routine
    // Reads data from initial file 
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

typedef struct {
    char studentID[10]; // Unique identitfier 2026-12345
    char lastName[50];
    char firstName[50];
    char sex;
    int age;
    char course[20];
    float GWA;
} Student;

int main() {


    return 0;
}