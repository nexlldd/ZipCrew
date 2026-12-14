/*
    INFO: Planned Extra Features
    
    1. Employee ID Sorter
    2. Duplicate Last Name Detector
    3. Employee Data Encryption
*/

#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <stdlib.h>

// 1 - 5
void addEmployee();
void viewEmployee();
void searchEmployee();
void updateEmployee();
void deleteEmployee();

//6 - 10
void assignSchedule();
void viewSchedule();
void viewEmpSched();
void updateSched();
void deleteSched();

//11 - 14
void empAvailChecker();
void schedConflictDetector();
void monthlyWorkTracker();

//Extra
int convertTimeFormat();

char empFile[] = "../res/employees.txt";
char tempFile[] = "../res/temp.txt";
char schedFile[] = "../res/schedules.txt";
char workloadFile[] = "../res/workload.txt";

int main(){

    int menuChoice = 0;

    do{

        printf("==========================================\n");
        printf("\tFAST FOOD SCHEDULER SYSTEM\n");
        printf("==========================================");
        printf("\n\n");
        printf("\tEMPLOYEE MANAGEMENT");
        printf("\n\n");
        printf("[1]  Add Employee \n");
        printf("[2]  View All Employees \n");
        printf("[3]  Search Employee \n");
        printf("[4]  Update Employee \n");
        printf("[5]  Delete Employee \n");
        printf("\n\n");
        printf("\tSCHEDULE MANAGEMENT");
        printf("\n\n");
        printf("[6]  Assign Employee Schedule \n");
        printf("[7]  View All Schedules \n");
        printf("[8]  View Employee Schedule\n");
        printf("[9]  Update Schedule\n");
        printf("[10] Delete Schedule\n");
        printf("\n\n");
        printf("SMART SCHEDULING FEATURES");
        printf("\n\n");
        printf("[11] Employee Availability Checker \n");
        printf("[12] Schedule Conflict Detector\n");
        printf("[13] Monthly Workload Tracker\n");
        printf("[14] Shift Coverage Checker\n");
        printf("\n\n");
        printf("\tREPORTS");
        printf("\n\n");
        printf("[15] View Schedule Reports\n");
        printf("[16] View Employee Work Summary\n");
        printf("\n\n");
        printf("[17] Exit");
        printf("\n\n");
        printf("==========================================\n");
        printf("Enter your choice: ");

        scanf("%d", &menuChoice);

        switch(menuChoice){

            case 1:
                addEmployee();
                break;
            case 2:
                viewEmployee();
                break;
            case 3:
                searchEmployee();
                break;
            case 4:
                updateEmployee();
                break;
            case 5:
                deleteEmployee();
                break;
            case 6:
                assignSchedule();
                break;
            case 7:
                viewSchedule();
                break;
            case 8:
                viewEmpSched();
                break;
            case 9:
                updateSched();
                break;
            case 10:
                deleteSched();
                break;
            case 11:
                empAvailChecker();
                break;
            case 12:
                schedConflictDetector();
                break;
            case 13:
                monthlyWorkTracker();
            case 17:
                printf("Closing the system...");
                break;
            default:
                printf("Invalid Choice! Try again!");      

        }

    } while (menuChoice != 17);

}

void addEmployee(){

    int c;
    int empID = 0;
    char name[50];
    char line[50];

    while((c = getchar()) != '\n' && c != EOF);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d", &empID);

    }

    fclose(employeeRead);

    empID++;

    FILE *employee = fopen(empFile, "a");

    printf("Enter Employee Name (Last Name, First Name): ");
    if(fgets(name, sizeof(name), stdin) != NULL){

        name[strcspn(name, "\n")] = '\0';

    }

    fprintf(employee, "%d, %s\n", empID, name);

    fclose(employee);

}

void viewEmployee(){

    int empID;
    char name[50];
    char line[50];
    char temp[10];

    printf("ID:\tName:\n");

    FILE *employeeRead = fopen(empFile, "r");

    if(employeeRead == NULL){

        printf("\nNo Employees Found!\n\n");
        return;

    }

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^\n]", &empID, &name);
        printf("%d\t%s\n", empID, name);

    }

    fclose(employeeRead);

    printf("Press any key to continue...\n");
    _getch();
}

void searchEmployee(){

// TODO: If there is a duplicate last name, show all the duplicates

    int empID;
    char targetLastName[50];
    char firstName[50];
    char lastName[50];
    char line[50];

    printf("Enter Employee Last Name: ");
    scanf("%s", targetLastName);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^,], %49[^\n]", &empID, &lastName, &firstName);

        if(strcmp(lastName, targetLastName) == 0){

            printf("ID:\tName:\n");
            printf("%d\t%s, %s\n\n", empID, lastName, firstName);

            printf("Press any key to continue...\n");
            _getch();
            return;

        }

    }

    printf("\nEmployee Not Found!\n\n");
    printf("Press any key to continue...\n");
    _getch();
    
    fclose(employeeRead);

}

void updateEmployee(){

    int empID;
    int targetID;
    int choice;
    int found = 0;
    char firstName[50];
    char lastName[50];
    char line[50];

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");
    FILE *employeeTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^,], %49[^\n]", &empID, &lastName, &firstName);

        if(empID == targetID){

            found = 1;

            printf("ID:\tName:\n");
            printf("%d\t%s, %s\n", empID, lastName, firstName);
            printf("\n[1] Name\n");
            printf("Choose information to update: ");
            scanf("%d", &choice);

            switch(choice){

                case 1:

                    char newFirstName[50];
                    char newLastName[50];

                    printf("Enter Employee Name (Last Name, First Name): ");
                    scanf(" %49[^,], %49[^\n]", &newLastName, &newFirstName);
                    strcpy(firstName, newFirstName);
                    strcpy(lastName, newLastName);
                    break;

            }

            fprintf(employeeTemp, "%d, %s, %s\n", empID, lastName, firstName);

        } else {

            fputs(line, employeeTemp);

        }

    }

    fclose(employeeTemp); 
    fclose(employeeRead);

    remove(empFile);
    rename(tempFile, empFile);

    if(found == 0){

        printf("\nEmployee not found!\n\n");
        printf("Press any key to continue...\n");
        _getch();
        return;

    }

    printf("Employee %d has been updated!\n", empID);
    printf("Press any key to continue...\n");
    _getch();

}

void deleteEmployee(){

    int empID;
    int targetID;
    int found = 0;
    char lastName[50];
    char firstName[50];
    char line[50];

    printf("Enter Employee ID to delete: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");
    FILE *employeeTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^,], %49[^\n]", &empID, &lastName, &firstName);

        if(empID != targetID){

            fputs(line, employeeTemp);

        } else {

            found = 1;

        }

    }

    fclose(employeeRead);
    fclose(employeeTemp);

    remove(empFile);
    rename(tempFile, empFile);

    if(found == 0){

        printf("\nEmployee not found!\n\n");
        printf("Press any key to continue...\n");
        _getch();
        return;

    }

    printf("\nEmployee %d deleted!\n", empID);

    printf("Press any key to continue...\n");
    _getch();

}

void assignSchedule(){

    int empID;
    int targetID;
    int schedID = 1000;
    int empFound = 0;
    char name[50];
    char day[15];
    char start[15];
    char end[15];
    char line[50];

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^\n]", &empID, &name);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s\n\n", name);
            break;

        }

    }

    fclose(employeeRead);

    if(empFound == 0){

        printf("\nEmployee Not Found!\n\n");
        printf("Press any key to continue...\n");
         _getch();
        return;

    }

    printf("Enter Day: ");
    scanf("%s", day);

    printf("Enter Start Time (e.g 8:00): ");
    scanf(" %49[^\n]", start);

    printf("Enter End Time (e.g 17:00): ");
    scanf(" %49[^\n]", end);

    FILE *schedRead = fopen(schedFile, "r");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%*d, %d", &schedID);

    }

    fclose(schedRead);

    schedID++;

    FILE *schedWrite = fopen(schedFile, "a");

    fprintf(schedWrite, "%d, %d, %s, %s - %s\n", empID, schedID, day, start, end);

    fclose(schedWrite);

}

void viewSchedule(){

    int empID;
    int schedID;
    char day[15];
    char time[30];
    char line[50];

    printf("========== ALL EMPLOYEE SCHEDULES ==========");
    printf("\n\n");
    printf("ID    EMPLOYEE ID    DAY          TIME\n");

    FILE *schedRead = fopen(schedFile, "r");

    if(!schedRead){

        printf("No Employee Schedules Found!");
        printf("Press any key to continue...\n");
        _getch();
        return;
        
    }

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%d, %d, %19[^,], %19[^\n]", &empID, &schedID, &day, &time);

        printf("%-6d %-14d %-12s %s\n", empID, schedID, day, time);

    }

    fclose(schedRead);

    printf("Press any key to continue...\n");
    _getch();

}

void viewEmpSched(){

    int empID;
    int targetID;
    int empFound = 0;
    char name[50];
    char day[15];
    char time[30];
    char line[50];

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^\n]", &empID, &name);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s\n\n", name);
            break;

        }

    }

    fclose(employeeRead);

    if(empFound == 0){

        printf("\nEmployee Not Found!\n\n");
        printf("Press any key to continue...\n");
         _getch();
        return;

    }

    printf("DAY          WORKING HOURS\n");

    FILE *schedRead = fopen(schedFile, "r");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%d, %*d, %14[^,], %29[^\n]", &empID, &day, &time);

        if(empID == targetID){

            printf("%-12s %s\n", day, time);

        }

    }

    fclose(schedRead);
    printf("Press any key to continue...\n");
    _getch();
    

}

void updateSched(){

    int empID;
    int schedID;
    int targetID;
    char day[15];
    char time[30];
    char line[50];

    printf("========== UPDATE SCHEDULE ==========");
    printf("\n\n");
    printf("Enter Schedule ID: ");
    scanf("%d", &targetID);

    FILE *schedRead = fopen(schedFile, "r");
    FILE *schedTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%d, %d, %14[^,], %29[^\n]", &empID, &schedID, &day, &time);

        if(schedID == targetID){

            char newDay[15];
            char newStart[15];
            char newEnd[15];
            char newTime[30];

            printf("Current Schedule:\n");
            printf("%s, %s", day, time);
            printf("\n\n");

            printf("Enter New Day: ");
            scanf("%s", newDay);

            printf("Enter New Start Time (e.g. 8:00): ");
            scanf(" %14[^\n]", newStart);

            printf("Enter New End Time (e.g. 17:00): ");
            scanf(" %14[^\n]", newEnd);

            strcpy(day, newDay);
            
            sprintf(newTime, "%s - %s", newStart, newEnd);

            strcpy(time, newTime);

            fprintf(schedTemp, "%d, %d, %s, %s", empID, schedID, day, time);

        } else {

            fputs(line, schedTemp);

        }

    }

    fclose(schedTemp);
    fclose(schedRead);

    remove(schedFile);
    rename(tempFile, schedFile);

}

void deleteSched(){

    int schedID;
    int targetID;
    char day[15];
    char time[30];
    char line[50];
    
    printf("========== DELETE SCHEDULE ==========");
    printf("\n\n");

    printf("Enter Schedule ID: ");
    scanf("%d", &targetID);

    FILE *schedRead = fopen(schedFile, "r");
    FILE *schedTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%*d, %d, %14[^,], %29[^\n]", &schedID, &day, &time);

        if(schedID != targetID){

            fputs(line, schedTemp);

        }
    }

    fclose(schedTemp);
    fclose(schedRead);

    remove(schedFile);
    rename(tempFile, schedFile);

}

void empAvailChecker(){

    int empID;
    int targetID;
    int start, end;
    int targetStart, targetEnd;
    int empFound = 0;
    int dayFound = 0;
    char uTargetStart[15], uTargetEnd[15];
    char targetTime[30];
    char targetDay[15];
    char name[50];
    char day[15];
    char time[30];
    char line[50];
    

    printf("========== EMPLOYEE AVAILABILITY CHECKER ==========");
    printf("\n\n");

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^\n]", &empID, &name);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s\n\n", name);
            break;

        }

    }

    fclose(employeeRead);

    if(empFound == 0){

        printf("\nEmployee Not Found!\n\n");
        printf("Press any key to continue...\n");
         _getch();
        return;

    }

    printf("Enter Day: ");
    scanf("%s", targetDay);

    printf("Enter Start Time: ");
    scanf("%s", uTargetStart);

    printf("Enter End Time: ");
    scanf("%s", uTargetEnd);

    sprintf(targetTime, "%s - %s", uTargetStart, uTargetEnd);

    convertTimeFormat(targetTime, &targetStart, &targetEnd);

    FILE *schedRead = fopen(schedFile, "r");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%d, %*d, %14[^,], %29[^\n]", &empID, &day, &time);

        if(empID == targetID){

            if(strcmp(day, targetDay) == 0){

                dayFound = 1;

                convertTimeFormat(time, &start, &end);

                if(targetStart >= start && targetEnd <= end){

                    printf("\nEmployee is Available!\n\n");

                } else {

                    printf("\nEmployee is not available!\n\n");

                }

            }

        }

    }

    if(dayFound == 0){

        printf("\nEmployee is not available on this day!\n\n");

    }

    fclose(schedRead);

    printf("Press any key to continue...\n");
    _getch();

}

void schedConflictDetector(){

    int empID;
    int targetID;
    int start, end;
    int targetStart, targetEnd;
    int empFound = 0;
    int dayFound = 0;
    char uTargetStart[15], uTargetEnd[15];
    char targetTime[30];
    char targetDay[15];
    char name[50];
    char day[15];
    char time[30];
    char line[50];
    

    printf("========== SCHEDULE CONFLICT DETECTOR ==========");
    printf("\n\n");

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^\n]", &empID, &name);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s\n\n", name);
            break;

        }

    }

    fclose(employeeRead);

    if(empFound == 0){

        printf("\nEmployee Not Found!\n\n");
        printf("Press any key to continue...\n");
         _getch();
        return;

    }

    printf("Enter Day: ");
    scanf("%s", targetDay);

    printf("Enter Start Time: ");
    scanf("%s", uTargetStart);

    printf("Enter End Time: ");
    scanf("%s", uTargetEnd);

    sprintf(targetTime, "%s - %s", uTargetStart, uTargetEnd);

    convertTimeFormat(targetTime, &targetStart, &targetEnd);

    FILE *schedRead = fopen(schedFile, "r");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%d, %*d, %14[^,], %29[^\n]", &empID, &day, &time);

        if(empID == targetID){

            if(strcmp(day, targetDay) == 0){

                dayFound = 1;

                convertTimeFormat(time, &start, &end);

                if(targetStart < end && targetEnd > start){

                    printf("\nSchedule Conflict Found!\n\n");

                } else {

                    printf("\nNo Schedule Conflicts Found!\n\n");

                }

            } else {

                printf("\nEmployee has no schedule on this day\n\n");
                fclose(schedRead);
                return;

            }

        }

    }

    if(dayFound == 0){

        printf("\nEmployee has No Schedule on this day\n\n");

    }

    fclose(schedRead);

    printf("Press any key to continue...\n");
    _getch();

}

void monthlyWorkTracker(){

    int empID;
    int targetID;
    int schedID;
    int year, month, day;
    int yearChoice;
    int start, end;
    int totalMin = 0;
    int empFound = 0;
    int monthChoice;
    char date[15];
    char time[30];
    char name[50];
    char line[50];

    printf("========== MONTHLY WORKLOAD TRACKER ==========");
    printf("\n\n");

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^\n]", &empID, &name);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s\n\n", name);
            break;

        }

    }

    fclose(employeeRead);

    if(empFound == 0){

        printf("\nEmployee Not Found!\n\n");
        printf("Press any key to continue...\n");
         _getch();
        return;

    }

    printf("Enter Month (e.g. 12): ");
    scanf("%d", &monthChoice);

    printf("Enter Year (e.g. 2026): ");
    scanf("%d", &yearChoice);

    printf("\nEmployee Workload\n\n");
    printf("Employee ID    Name          Total Hours\n");

    FILE *workloadRead = fopen(workloadFile, "r");

    while(fgets(line, sizeof(line), workloadRead) !=  NULL){

        sscanf(line, "%d, %d, %14[^,], %29[^\n]", &empID, &schedID, &date, &time);

        sscanf(date, "%d-%d-%d", &year, &month, &day);

        if(empID == targetID && year == yearChoice && month == monthChoice){

            convertTimeFormat(time, &start, &end);

            totalMin += end - start;

        }

    }

    fclose(workloadRead);

    printf("%-15d %-20s %-12d\n", empID, name, totalMin / 60);

    printf("Press any key to continue...\n");
    _getch();

}

int convertTimeFormat(char time[], int *start, int *end){

    int startHour, startMin;
    int endHour, endMin;

    if(sscanf(time, "%d:%d - %d:%d", &startHour, &startMin, &endHour, &endMin) != 4){
        return 0;
    }

    if (startHour < 0 || startHour > 23 || endHour < 0 || endHour > 23 ||
        startMin < 0 || startMin > 59 || endMin < 0 || endMin > 59) {
        return 0;
    }

    *start = startHour * 60 + startMin;
    *end = endHour * 60 + endMin;

    return 1;

}