/*
    INFO: Planned Extra Features
    
    1. Employee ID Sorter
    2. Duplicate Last Name Detector
    3. Employee Data Encryption (IMPORTANT)
    4. Workload adder (for simulation)
    5. Schedule duplicate detector

    IMPORTANT EXTRA FEATURES:
    Schedule Conflict Detector in setup
    Workload adder
*/

#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <ctype.h>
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
void shiftCoverChecker();

//15 - 16
void viewSchedReport();
void viewWorkSummary();

//Extra
int convertTimeFormat(char time[], int *start, int *end);
void toLowerCase(char *text);
void toUpperCase(char *text);

char empFile[] = "../res/employees.txt";
char tempFile[] = "../res/temp.txt";
char schedFile[] = "../res/schedules.txt";
char workloadFile[] = "../res/workload.txt";

int reqMorningEmp = 3;
int reqNoonEmp = 5;
int reqEveEmp = 2;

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
                break;
            case 14:
                shiftCoverChecker();
                break;
            case 15:
                viewSchedReport();
                break;
            case 16:
                viewWorkSummary();
                break;
            case 17:
                printf("Closing the system...\n");
                break;
            default:
                printf("Invalid Choice! Try again!");
                printf("Press any key to continue...\n");
                _getch();

        }

    } while (menuChoice != 17);

}

// Need more employee information

void addEmployee(){

    int c;
    int empID = 0;
    char name[50];
    char pos[30];
    char empType[15];
    char line[100];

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

    printf("Enter position (e.g. Cashier): ");
    if(fgets(pos, sizeof(pos), stdin) != NULL){

        pos[strcspn(pos, "\n")] = '\0';

    }

    printf("Enter Employment Type (e.g.Full-time): ");
    if(fgets(empType, sizeof(empType), stdin) != NULL){

        empType[strcspn(empType, "\n")] = '\0';

    }

    fprintf(employee, "%d, %s, %s, %s\n", empID, name, pos, empType);

    fclose(employee);

}

void viewEmployee(){

    int empID;
    char firstName[25];
    char lastName[25];
    char pos[30];
    char empType[15];
    char line[100];
    char temp[10];

    printf("%-5s %-22s %-17s %-15s\n", "ID", "Name", "Position", "Employment Type");

    FILE *employeeRead = fopen(empFile, "r");

    if(employeeRead == NULL){

        printf("\nNo Employees Found!\n\n");
        return;

    }

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %24[^,], %24[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);
        printf("%-5d %-8s, %-18s %-17s %-15s\n", empID, lastName, firstName, pos, empType);

    }

    fclose(employeeRead);

    printf("Press any key to continue...\n");
    _getch();
}

void searchEmployee(){

// TODO: If there is a duplicate last name, show all the duplicates

    int empID;
    char targetLastName[50];
    char firstName[25];
    char lastName[25];
    char pos[30];
    char empType[15];
    char line[100];

    printf("Enter Employee Last Name: ");
    scanf("%s", targetLastName);

    toUpperCase(targetLastName);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^,], %49[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);

        toUpperCase(lastName);
        if(strcmp(lastName, targetLastName) == 0){

            printf("ID:\tName:\t\t\tPosition:\tEmployment Type:\n");
            printf("%d\t%s, %s\t\t%s\t\t%s\n\n", empID, lastName, firstName, pos, empType);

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
    char firstName[25];
    char lastName[25];
    char pos[30];
    char empType[15];
    char line[100];

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");
    FILE *employeeTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %24[^,], %24[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);

        if(empID == targetID){

            found = 1;

            printf("ID:\tName:\t\t\tPosition:\tEmployment Type:\n");
            printf("%d\t%s, %s\t%s\t\t%s\n", empID, lastName, firstName, pos, empType);
            printf("\n[1] Name\n");
            printf("[2] Position\n");
            printf("[3] Employment Type\n");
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

                case 2:
                    char newPos[30];
                    int c;

                    while((c = getchar()) != '\n' && c != EOF);

                    printf("Enter New Position (e.g. Cashier): ");
                    if(fgets(newPos, sizeof(newPos), stdin) != NULL){
                        newPos[strcspn(newPos, "\n")] = '\0';
                    }
                    strcpy(pos, newPos);
                    break;

                case 3:
                    char newEmpType[15];
                    int ch;

                    while((ch = getchar()) != '\n' && ch != EOF);

                    printf("Enter New Employment Type (e.g. Full-time): ");
                    if(fgets(newEmpType, sizeof(newEmpType), stdin) != NULL){
                        newEmpType[strcspn(newEmpType, "\n")] = '\0';
                    }
                    strcpy(empType, newEmpType);
                    break;

            }

            fprintf(employeeTemp, "%d, %s, %s, %s, %s\n", empID, lastName, firstName, pos, empType);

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
    char pos[30];
    char empType[15];
    char line[50];

    printf("Enter Employee ID to delete: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");
    FILE *employeeTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^,], %49[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);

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
    char firstName[25];
    char lastName[25];
    char pos[30];
    char empType[15];
    char day[15];
    char start[15];
    char end[15];
    char line[50];

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %24[^,], %24[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s, %s\n\n", lastName, firstName);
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
    char day[15];
    char time[30];
    char line[50];
    char firstName[25];
    char lastName[25];
    char pos[30];
    char empType[15];

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %24[^,], %24[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s, %s\n\n", lastName, firstName);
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
    char firstName[25];
    char lastName[25];
    char pos[30];
    char empType[15];
    char day[15];
    char time[30];
    char line[50];
    

    printf("========== EMPLOYEE AVAILABILITY CHECKER ==========");
    printf("\n\n");

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %24[^,], %24[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s, %s\n\n", lastName, firstName);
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

    toLowerCase(targetDay);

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

            toLowerCase(day);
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
    char firstName[25];
    char lastName[25];
    char pos[30];
    char empType[15];
    char day[15];
    char time[30];
    char line[50];
    

    printf("========== SCHEDULE CONFLICT DETECTOR ==========");
    printf("\n\n");

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %24[^,], %24[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s, %s\n\n", lastName, firstName);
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

    toLowerCase(targetDay);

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

            toLowerCase(day);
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
    char firstName[25];
    char lastName[25];
    char pos[30];
    char empType[15];
    char line[50];

    printf("========== MONTHLY WORKLOAD TRACKER ==========");
    printf("\n\n");

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %24[^,], %24[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s, %s\n\n", lastName, firstName);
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

    printf("%-15d %s,%-10s %-12d\n", empID, lastName, firstName, totalMin / 60);

    printf("Press any key to continue...\n");
    _getch();

}

void shiftCoverChecker(){

    int morningEmp = 0;
    int noonEmp = 0;
    int eveEmp = 0;
    int start, end;
    char day[15];
    char targetDay[15];
    char time[30];
    char line[50];

    printf("\n========== SHIFT COVERAGE CHECKER ===========");
    printf("\n\n");

    printf("Select Day: ");
    scanf("%s", targetDay);
    toLowerCase(targetDay);

    FILE *schedRead = fopen(schedFile, "r");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%*d, %*d, %15[^,], %29[^\n]", &day, &time);

        toLowerCase(day);
        if(strcmp(day, targetDay) == 0){

            convertTimeFormat(time, &start, &end);

            //printf("Start: %d, End: %d", start, end);

            if(start < 720 && end > 480){

                morningEmp++;

            }
            if (start < 1080 && end > 720){

                noonEmp++;

            } 
            if (start < 1380 && end > 1080){

                eveEmp++;

            }

        }

    }

    fclose(schedRead);

    printf("Morning Shift (8:00 - 12:00):\n");
    printf("Required Employees: %d\n", reqMorningEmp);
    printf("Assigned Employees: %d\n", morningEmp);
    printf("Status: ");

    if(morningEmp < reqMorningEmp){

        printf("Understaffed");

    } else if (morningEmp == reqMorningEmp){

        printf("Fully Staffed");

    } else {

        printf("Overstaffed");

    }

    printf("\n\n");

    printf("Afternoon Shift (12:00 - 18:00):\n");
    printf("Required Employees: %d\n", reqNoonEmp);
    printf("Assigned Employees: %d\n", noonEmp);
    printf("Status: ");

    if(noonEmp < reqNoonEmp){

        printf("Understaffed");

    } else if (noonEmp == reqNoonEmp){

        printf("Fully Staffed");

    } else {

        printf("Overstaffed");

    }

    printf("\n\n");

    printf("Evening Shift (18:00 - 23:00):\n");
    printf("Required Employees: %d\n", reqEveEmp);
    printf("Assigned Employees: %d\n", eveEmp);
    printf("Status: ");

    if(eveEmp < reqEveEmp){

        printf("Understaffed");

    } else if (eveEmp == reqEveEmp){

        printf("Fully Staffed");

    } else {

        printf("Overstaffed");

    }

    printf("\n\n");

    printf("Press any key to continue...\n");
    _getch();

}

void viewSchedReport(){

    int empID;
    int empIDs[100];
    int empCount = 0;
    int monthChoice;
    int yearChoice;
    int year, month, day;
    int start, end;
    int totalWorkdays = 0;
    int totalWorkhours = 0;
    char date[15];
    char time[15];
    char line[50];
    char line2[50];

    printf("\n========== SCHEDULE REPORTS =================");
    printf("\n\n");

    printf("Enter Month (e.g. 12): ");
    scanf("%d", &monthChoice);

    printf("Enter Year (e.g. 2026): ");
    scanf("%d", &yearChoice);

    FILE *workloadRead = fopen(workloadFile, "r");

    while(fgets(line, sizeof(line), workloadRead) != NULL){

        sscanf(line, "%d, %*d, %[^,], %[^\n]", &empID, date, time);

        sscanf(date, "%d-%d-%d", &year, &month, &day);

        if(year == yearChoice && month == monthChoice){

            int found = 0;

            for(int i = 0; i < empCount; i++){

                if(empIDs[i] == empID){

                    found = 1;
                    break;

                }

            }

            if (found == 0){

                empIDs[empCount] = empID;
                empCount++;

            }

            totalWorkdays++;

            convertTimeFormat(time, &start, &end);

            totalWorkhours += (end - start) / 60;

        }

    }

    fclose(workloadRead);

    printf("===============================================================\n");
    printf("                    MONTHLY SCHEDULE REPORT\n");
    printf("===============================================================\n");
    printf("Date: %d/%d", monthChoice, yearChoice);
    printf("\n\n");
    printf("SCHEDULE STATISTICS\n");
    printf("---------------------------------------------------------------\n");
    printf("Total Employees Scheduled: %d\n", empCount);
    printf("Total Employee Workdays: %d\n", totalWorkdays);
    printf("Total Employee Work Hours: %d\n", totalWorkhours);
    printf("---------------------------------------------------------------\n");
    printf("Press any key to continue...\n");
    _getch();

}

void viewWorkSummary(){

    int empID;
    int targetID;
    int empFound = 0;
    int monthChoice;
    int yearChoice;
    int year, month, day;
    int start, end;
    int totalWorkdays = 0;
    int totalHourworks = 0;
    char firstName[25];
    char lastName[25];
    char pos[30];
    char empType[15];
    char date[15];
    char time[15];
    char workloadStatus[15];
    char line[50];

    printf("===============================================================\n");
    printf("                  EMPLOYEE WORK SUMMARY\n");
    printf("===============================================================");
    printf("\n\n");

    printf("Enter Month (e.g. 12): ");
    scanf("%d", &monthChoice);

    printf("Enter Year (e.g. 2026): ");
    scanf("%d", &yearChoice);

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %24[^,], %24[^,], %29[^,], %14[^\n]", &empID, lastName, firstName, pos, empType);

        if(targetID == empID){

            empFound = 1;

            printf("\nEmployee: %s, %s\n\n", lastName, firstName);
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

    printf("MONTHLY WORK SUMMARY\n\n");

    FILE *workloadRead = fopen(workloadFile, "r");

    while(fgets(line, sizeof(line), workloadRead) != NULL){

        sscanf(line, "%d, %*d, %14[^,], %14[^\n]", &empID, date, time);

        sscanf(date, "%d-%d-%d", &year, &month, &day);

        if(month == monthChoice && year == yearChoice){

            if(targetID == empID){

                totalWorkdays++;

                convertTimeFormat(time, &start, &end);

                totalHourworks += (end - start) / 60;

            }

        }

    }

    printf("Total Shifts Worked: %d\n", totalWorkdays);
    printf("Total Hours Worked: %d\n", totalHourworks);
    printf("\n--------------------------------------------------------\n");

    if(totalHourworks < 120){

        strcpy(workloadStatus, "LOW");

    } else if(totalHourworks >= 120 && totalHourworks <= 176){

        strcpy(workloadStatus, "NORMAL");

    } else {

        strcpy(workloadStatus, "HIGH");

    }

    printf("WORKLOAD STATUS: %s\n\n", workloadStatus);

    fclose(workloadRead);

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

void toLowerCase(char *text){

    for(int i = 0; text[i] != '\0'; i++){

        text[i] = tolower((unsigned char) text[i]);

    }

}

void toUpperCase(char *text){

    for(int i = 0; text[i] != '\0'; i++){

        text[i] = toupper((unsigned char) text[i]);

    }

}