#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Main Pointer: A global or system-level pointer Student *studentList must point
// to the dynamically allocated block of memory holding all records.

// Counter: An integer variable int recordCount must track the current number of
// students in the array.

// Dynamic Allocation: Use realloc() every time a record is added to or deleted
// from the list to adjust the memory size efficiently.

// Cleanup: The program must call free(studentList) before exiting to release
// allocated memory.


typedef struct {
    Student *studentList = NULL;
    char studentID[10]; // Unique identitfier 2026-12345
    char lastName[50];
    char firstName[50];
    char sex;
    int age;
    char course[20];
    float GWA;
    int recordCount = 0;
} Student;
int menuNum;

int recordCounter(int arrayNatin){
    //counts teh number of student in the class array
}

// void realloc(void){
//     //function to be used when appending records
// }

int loadRecords(int smth){
    // StartUp Routine
    // Reads data from initial file 
}

int displayAllRecords(int smth){
    if (studentList == NULL){
        loadRecords(smth);
    if (studentList == NULL) {
        printf("\nNo Records Found!\n");
        return 0;
    }
}
for (int i = 0; i < recordCount; i++) {
printf("%s | %s | %s | %c | %d | %s | %f\n",
    studentList[i].studentID,
    studentList[i].lastName,
    studentList[i].firstName,
    studentList[i].sex,
    studentList[i].age,
    studentList[i].course,
    studentList[i].GWA);
    }
    return 0;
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

int addStudent(int smth){
    //
}
int deleteRecord(int smth){
    //
}

int summarizeRecords(int smth){
    
    printf("Statistical Overview of Students\n");
    printf("------------------------------\n");

    int totalStudents(int smth){
        //
    }
    int totalMales(int smth){
        //
    }

    int totalFemale(int smth){
        //
    }



    // Age Statistics

    int meanAges(int smth){
        //
    }

    int medianAges(int smth){
        //
    }

    int modeAges(int smth){
        //
    }


    // Top Academic Honor

    int valedictorian(int smth){
        // WhoFunction()

        //GWA display ()
    }

    int latinCounter(int smth){
        // Summa

        // Magna

        // Cum
    }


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

int gwa(int smth){
    //
}

int saveRecords(int smth){
    //
}

int menu(){
    printf("Please Select the function to perform\n");
    printf("------------------------------\n");
    printf("[1] Load Records\n[2] Display All Records\n[3] Sort Records GWA or by LastName\n[4] Search Record by ID\n[5] Edit Record\n[6] Add a student\n[7] Delete a Record by ID\n[8] Statistical Overview\n[9] Save Records and Exit\n");
    printf("------------------------------\n");
    
    scanf("%d", &menuNum);
    switch (menuNum){
        case 1:
            loadRecords(1);
            break;
        case 2:
            displayAllRecords(1);
            break;
        case 3:
            sortRecords(1);
            break;
        case 4:
            searchRecord(1);
            break;
        case 5:
            editRecord(1);
            break;
        case 6:
            addStudent(1);
            break;
        case 7:
            deleteRecord(1);
            break;
        case 8:
            summarizeRecords(1);
            break;
        case 9:
            summarizeRecords(1);
            break;
        default:
            printf("Please Enter Valid Function!\n");
            menu();
    }
}

int main() {

    menu();
    return 0;
}
