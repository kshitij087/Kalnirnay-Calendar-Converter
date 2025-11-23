#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure for storing date conversion information
typedef struct DateNode {
    int gregorianDay;
    int gregorianMonth;
    int gregorianYear;
    char hindiMonth[30];
    char hindiDate[50];
    char paksha[20];
    char tithi[30];
    int samvatYear;
    struct DateNode *next;
} DateNode;

// Hindi month names
const char *hindiMonths[] = {
    "Chaitra", "Vaishakha", "Jyeshtha", "Ashadha",
    "Shravana", "Bhadrapada", "Ashwin", "Kartik",
    "Margashirsha", "Pausha", "Magha", "Phalguna"
};

// Tithi names
const char *tithiNames[] = {
    "Pratipada", "Dwitiya", "Tritiya", "Chaturthi", "Panchami",
    "Shashthi", "Saptami", "Ashtami", "Navami", "Dashami",
    "Ekadashi", "Dwadashi", "Trayodashi", "Chaturdashi", "Purnima"
};

// Global head pointer for linked list
DateNode *head = NULL;

// Function prototypes
void displayHeader();
void displayMenu();
DateNode* createNode(int day, int month, int year);
void insertNode(DateNode *newNode);
void convertGregorianToHindi(int day, int month, int year);
void displayConversionHistory();
void searchDate(int day, int month, int year);
void clearHistory();
void displayCalendar(int month, int year);
void clearScreen();
void pressEnterToContinue();
int isLeapYear(int year);
int getDaysInMonth(int month, int year);
void printLine(char ch, int length);

// Main function
int main() {
    int choice, day, month, year;
    
    while(1) {
        displayMenu();
        printf("Enter your choice: ");
        
        if(scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); // Clear input buffer
            printf("\nInvalid input! Please enter a number.\n");
            pressEnterToContinue();
            continue;
        }
        
        switch(choice) {
            case 1:
                printf("\n");
                printLine('=', 50);
                printf("\n   CONVERT GREGORIAN TO HINDI CALENDAR\n");
                printLine('=', 50);
                printf("\nEnter date (DD MM YYYY): ");
                scanf("%d %d %d", &day, &month, &year);
                
                if(day < 1 || day > 31 || month < 1 || month > 12 || year < 1900 || year > 2100) {
                    printf("\n[ERROR] Invalid date! Please try again.\n");
                } else {
                    convertGregorianToHindi(day, month, year);
                }
                pressEnterToContinue();
                break;
                
            case 2:
                displayConversionHistory();
                pressEnterToContinue();
                break;
                
            case 3:
                printf("\n");
                printLine('=', 50);
                printf("\n   SEARCH DATE IN HISTORY\n");
                printLine('=', 50);
                printf("\nEnter date to search (DD MM YYYY): ");
                scanf("%d %d %d", &day, &month, &year);
                searchDate(day, month, year);
                pressEnterToContinue();
                break;
                
            case 4:
                printf("\nEnter month and year (MM YYYY): ");
                scanf("%d %d", &month, &year);
                if(month >= 1 && month <= 12 && year >= 1900 && year <= 2100) {
                    displayCalendar(month, year);
                } else {
                    printf("\n[ERROR] Invalid month or year!\n");
                }
                pressEnterToContinue();
                break;
                
            case 5:
                clearHistory();
                printf("\n[SUCCESS] Conversion history cleared successfully!\n");
                pressEnterToContinue();
                break;
                
            case 6:
                printf("\n");
                printLine('=', 50);
                printf("\n   Thank you for using Kalnirnay!\n");
                printf("   Namaste!\n");
                printLine('=', 50);
                printf("\n");
                exit(0);
                
            default:
                printf("\n[ERROR] Invalid choice! Please select 1-6.\n");
                pressEnterToContinue();
        }
    }
    
    return 0;
}

// Print a line of characters
void printLine(char ch, int length) {
    for(int i = 0; i < length; i++) {
        printf("%c", ch);
    }
}

// Display header
void displayHeader() {
    printf("\n");
    printLine('*', 60);
    printf("\n");
    printf("*                                                          *\n");
    printf("*              KALNIRNAY CALENDAR CONVERTER                *\n");
    printf("*                                                          *\n");
    printf("*        Gregorian to Hindi Calendar Conversion            *\n");
    printf("*              (Using Linked List)                         *\n");
    printf("*                                                          *\n");
    printLine('*', 60);
    printf("\n");
}

// Display menu
void displayMenu() {
    clearScreen();
    displayHeader();
    printf("\n");
    printLine('-', 60);
    printf("\n                        MAIN MENU\n");
    printLine('-', 60);
    printf("\n");
    printf("  1. Convert Gregorian Date to Hindi Calendar\n");
    printf("  2. View Conversion History\n");
    printf("  3. Search for a Specific Date\n");
    printf("  4. Display Monthly Calendar\n");
    printf("  5. Clear Conversion History\n");
    printf("  6. Exit\n");
    printf("\n");
    printLine('-', 60);
    printf("\n");
}

// Create a new node
DateNode* createNode(int day, int month, int year) {
    DateNode *newNode = (DateNode*)malloc(sizeof(DateNode));
    if(newNode == NULL) {
        printf("[ERROR] Memory allocation failed!\n");
        return NULL;
    }
    
    newNode->gregorianDay = day;
    newNode->gregorianMonth = month;
    newNode->gregorianYear = year;
    newNode->next = NULL;
    
    return newNode;
}

// Insert node at the beginning of linked list
void insertNode(DateNode *newNode) {
    if(head == NULL) {
        head = newNode;
    } else {
        newNode->next = head;
        head = newNode;
    }
}

// Convert Gregorian to Hindi calendar
void convertGregorianToHindi(int day, int month, int year) {
    DateNode *newNode = createNode(day, month, year);
    if(newNode == NULL) return;
    
    // Calculate Vikram Samvat year (approximately 57 years ahead)
    int samvatYear;
    if(month >= 3) { // After Chaitra (March-April)
        samvatYear = year + 57;
    } else {
        samvatYear = year + 56;
    }
    newNode->samvatYear = samvatYear;
    
    // Simplified conversion logic
    // Calculate lunar month (approximate mapping)
    int lunarMonth = (month + 10) % 12;
    strcpy(newNode->hindiMonth, hindiMonths[lunarMonth]);
    
    // Calculate Paksha and Tithi (simplified)
    int tithiIndex = (day - 1) % 15;
    if(day <= 15) {
        strcpy(newNode->paksha, "Shukla Paksha");
    } else {
        strcpy(newNode->paksha, "Krishna Paksha");
        tithiIndex = (day - 16) % 15;
    }
    
    strcpy(newNode->tithi, tithiNames[tithiIndex]);
    
    // Format Hindi date
    sprintf(newNode->hindiDate, "%s %s, Vikram Samvat %d", 
            newNode->paksha, newNode->tithi, newNode->samvatYear);
    
    // Insert into linked list
    insertNode(newNode);
    
    // Display conversion result
    printf("\n");
    printLine('=', 60);
    printf("\n           CONVERSION SUCCESSFUL!\n");
    printLine('=', 60);
    
    printf("\n--- GREGORIAN DATE ---\n");
    printf("  Date: %02d/%02d/%04d\n", day, month, year);
    
    printf("\n--- HINDI CALENDAR ---\n");
    printf("  Hindu Month    : %s\n", newNode->hindiMonth);
    printf("  Paksha         : %s\n", newNode->paksha);
    printf("  Tithi          : %s\n", newNode->tithi);
    printf("  Vikram Samvat  : %d\n", newNode->samvatYear);
    printf("  Complete Date  : %s\n", newNode->hindiDate);
    printf("\n");
    printLine('=', 60);
    printf("\n");
}

// Display conversion history
void displayConversionHistory() {
    clearScreen();
    printf("\n");
    printLine('=', 60);
    printf("\n              CONVERSION HISTORY\n");
    printLine('=', 60);
    printf("\n");
    
    if(head == NULL) {
        printf("  [INFO] No conversion history available.\n\n");
        return;
    }
    
    DateNode *temp = head;
    int count = 1;
    
    printLine('-', 60);
    printf("\n No.  Gregorian Date    Hindi Calendar Details\n");
    printLine('-', 60);
    printf("\n");
    
    while(temp != NULL) {
        printf(" %-3d  %02d/%02d/%04d        %s\n", 
               count++, temp->gregorianDay, temp->gregorianMonth, 
               temp->gregorianYear, temp->hindiMonth);
        printf("                       %s\n", temp->hindiDate);
        printf("\n");
        temp = temp->next;
    }
    
    printLine('-', 60);
    printf("\n");
}

// Search for a specific date
void searchDate(int day, int month, int year) {
    DateNode *temp = head;
    int found = 0;
    
    while(temp != NULL) {
        if(temp->gregorianDay == day && temp->gregorianMonth == month && 
           temp->gregorianYear == year) {
            found = 1;
            printf("\n[SUCCESS] Date found in history!\n\n");
            printf("Gregorian Date : %02d/%02d/%04d\n", day, month, year);
            printf("Hindi Calendar : %s\n", temp->hindiDate);
            printf("Month          : %s\n", temp->hindiMonth);
            printf("Paksha         : %s\n", temp->paksha);
            printf("Tithi          : %s\n", temp->tithi);
            printf("\n");
            break;
        }
        temp = temp->next;
    }
    
    if(!found) {
        printf("\n[INFO] Date not found in conversion history.\n");
        printf("Converting now...\n");
        convertGregorianToHindi(day, month, year);
    }
}

// Clear conversion history
void clearHistory() {
    DateNode *temp;
    while(head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Display monthly calendar
void displayCalendar(int month, int year) {
    const char *monthNames[] = {"", "January", "February", "March", "April", "May", 
                                 "June", "July", "August", "September", "October", 
                                 "November", "December"};
    
    printf("\n");
    printLine('=', 40);
    printf("\n      %s %d\n", monthNames[month], year);
    printLine('=', 40);
    printf("\n");
    
    printf(" Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");
    printLine('-', 40);
    printf("\n");
    
    // Calculate first day of month
    struct tm timeinfo = {0};
    timeinfo.tm_year = year - 1900;
    timeinfo.tm_mon = month - 1;
    timeinfo.tm_mday = 1;
    mktime(&timeinfo);
    
    int startDay = timeinfo.tm_wday;
    int daysInMonth = getDaysInMonth(month, year);
    
    // Print leading spaces
    for(int i = 0; i < startDay; i++) {
        printf("     ");
    }
    
    // Print days
    for(int day = 1; day <= daysInMonth; day++) {
        printf(" %3d ", day);
        if((day + startDay) % 7 == 0) {
            printf("\n");
        }
    }
    printf("\n\n");
    printLine('-', 40);
    printf("\n");
}

// Check if year is leap year
int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Get days in month
int getDaysInMonth(int month, int year) {
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if(month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month];
}

// Clear screen
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Press enter to continue
void pressEnterToContinue() {
    printf("\nPress Enter to continue...");
    while(getchar() != '\n'); // Clear input buffer
    getchar(); // Wait for Enter
}