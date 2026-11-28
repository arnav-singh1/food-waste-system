/*
 * ============================================================================
 *  FOOD WASTE & MEAL PLANNING SYSTEM
 * ============================================================================
 *  Purpose : Helps a cafe record how many portions of each food item were
 *            prepared and served, calculates the waste percentage, flags
 *            high-waste days and suggests how much to prepare in future.
 *  SDG     : SDG 12.3 - Halve per-capita food waste (also SDG 2 and SDG 13)
 *  Storage : Records are saved in "food_waste_data.csv" so they are not lost
 *            when the program exits (CSV: date,food,prepared,served).
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 200               /* Maximum number of records stored            */
#define DATE_LEN 11           /* "DD/MM/YYYY" = 10 characters + '\0'         */
#define FOOD_LEN 20           /* Longest food name + '\0'                    */
#define WASTE_LIMIT 15.0      /* Waste % above which a record is "high"      */
#define DATA_FILE "food_waste_data.csv"

/* ---------- Global data (parallel arrays: index i = one record) ---------- */
char date[MAX][DATE_LEN];     /* Date of the record, DD/MM/YYYY              */
char food[MAX][FOOD_LEN];     /* Name of the food item                       */
int  prepared[MAX];           /* Portions prepared                           */
int  served[MAX];             /* Portions served (sold)                      */
int  leftover[MAX];           /* Portions left over = prepared - served      */
float waste[MAX];             /* Waste percentage of that record             */
int  count = 0;               /* Number of records currently stored          */

/* ---------- Function prototypes ---------- */
void addRecord(void);
void displayRecords(void);
void dailySummary(void);
void suggestQuantity(void);
void highWaste(void);
void loadData(void);
void saveRecord(int i);
int  readInt(const char *prompt);
void readWord(const char *prompt, char *dest, int size);
int  validDate(const char *d);
int  equalsIgnoreCase(const char *a, const char *b);

/* ============================== main ===================================== */
int main(void)
{
    int choice;

    loadData();               /* Load previously saved records, if any       */

    do
    {
        printf("\n========================================\n");
        printf(" FOOD WASTE & MEAL PLANNING SYSTEM\n");
        printf("========================================\n");
        printf("1. Add Food Record\n");
        printf("2. Display All Records\n");
        printf("3. Daily Waste Summary\n");
        printf("4. Future Preparation Suggestion\n");
        printf("5. High Waste Report\n");
        printf("6. Exit\n");

        choice = readInt("\nEnter your choice: ");

        switch (choice)
        {
            case 1: addRecord();       break;
            case 2: displayRecords();  break;
            case 3: dailySummary();    break;
            case 4: suggestQuantity(); break;
            case 5: highWaste();       break;
            case 6: printf("\nProgram ended successfully.\n"); break;
            default: printf("\nInvalid choice. Please enter 1 to 6.\n");
        }
    } while (choice != 6);

    return 0;
}

/* ======================= Input helper functions ========================== */

/* Reads one whole line and converts it to an integer.
 * Re-asks until the user types a valid number (fixes the infinite-loop bug
 * that happened when letters were typed where a number was expected). */
int readInt(const char *prompt)
{
    char line[64];
    char *end;
    long value;

    while (1)
    {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL)
            return 6;                      /* End of input: behave like Exit */

        value = strtol(line, &end, 10);
        /* Accept only if at least one digit was read and nothing but
         * whitespace follows it. */
        if (end != line && (*end == '\n' || *end == '\0'))
            return (int)value;

        printf("Invalid input. Please enter a number.\n");
    }
}

/* Reads one word/line safely into dest (never writes more than size bytes).
 * Fixes the buffer-overflow risk of scanf("%s"). */
void readWord(const char *prompt, char *dest, int size)
{
    char line[128];
    int len;

    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        dest[0] = '\0';
        return;
    }
    line[strcspn(line, "\n")] = '\0';      /* Remove trailing newline        */

    /* Trim trailing spaces */
    len = (int)strlen(line);
    while (len > 0 && line[len - 1] == ' ')
        line[--len] = '\0';

    strncpy(dest, line, size - 1);         /* Copy at most size-1 chars      */
    dest[size - 1] = '\0';
}

/* Returns 1 if the string looks like a real date DD/MM/YYYY, else 0. */
int validDate(const char *d)
{
    int dd, mm, yy, i;
    int daysInMonth[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (strlen(d) != 10 || d[2] != '/' || d[5] != '/')
        return 0;
    for (i = 0; i < 10; i++)
        if (i != 2 && i != 5 && !isdigit((unsigned char)d[i]))
            return 0;

    sscanf(d, "%d/%d/%d", &dd, &mm, &yy);
    if (yy < 2000 || yy > 2100 || mm < 1 || mm > 12)
        return 0;
    if (dd < 1 || dd > daysInMonth[mm - 1])
        return 0;
    return 1;
}

/* Case-insensitive string comparison: returns 1 if equal, 0 otherwise. */
int equalsIgnoreCase(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

/* ========================= File handling ================================= */

/* Loads all records from the CSV file (if it exists) at program start. */
void loadData(void)
{
    FILE *fp = fopen(DATA_FILE, "r");
    char line[128];
    char d[DATE_LEN], f[FOOD_LEN];
    int p, s;

    if (fp == NULL)
        return;                            /* No file yet: start empty       */

    while (count < MAX && fgets(line, sizeof(line), fp) != NULL)
    {
        /* Each line: date,food,prepared,served  (header line is skipped
         * automatically because it does not match the pattern) */
        if (sscanf(line, "%10[^,],%19[^,],%d,%d", d, f, &p, &s) == 4
            && validDate(d) && p >= 0 && s >= 0 && s <= p)
        {
            strcpy(date[count], d);
            strcpy(food[count], f);
            prepared[count] = p;
            served[count]   = s;
            leftover[count] = p - s;
            waste[count]    = (p == 0) ? 0 : ((p - s) * 100.0f) / p;
            count++;
        }
    }
    fclose(fp);
    printf("Loaded %d record(s) from %s\n", count, DATA_FILE);
}

/* Appends record number i to the CSV file. */
void saveRecord(int i)
{
    FILE *fp = fopen(DATA_FILE, "a");
    if (fp == NULL)
    {
        printf("Warning: could not save to %s\n", DATA_FILE);
        return;
    }
    fprintf(fp, "%s,%s,%d,%d\n", date[i], food[i], prepared[i], served[i]);
    fclose(fp);
}

/* ========================= Menu option functions ========================= */

/* Option 1: read a new record, compute leftover and waste %, store it. */
void addRecord(void)
{
    int choice;

    if (count >= MAX)
    {
        printf("\nRecord limit reached.\n");
        return;
    }

    printf("\n========== ADD FOOD RECORD ==========\n");

    /* Date: keep asking until a valid DD/MM/YYYY date is typed */
    do
    {
        readWord("Enter date (DD/MM/YYYY): ", date[count], DATE_LEN);
        if (!validDate(date[count]))
            printf("Invalid date. Use DD/MM/YYYY (e.g. 05/11/2026).\n");
    } while (!validDate(date[count]));

    printf("\nSelect Food Item:\n");
    printf("1. Pizza\n2. Pasta\n3. Cold Coffee\n4. Burger\n");
    choice = readInt("Enter choice: ");

    if (choice == 1)      strcpy(food[count], "Pizza");
    else if (choice == 2) strcpy(food[count], "Pasta");
    else if (choice == 3) strcpy(food[count], "Cold Coffee");
    else if (choice == 4) strcpy(food[count], "Burger");
    else
    {
        printf("\nInvalid food choice.\n");
        return;
    }

    prepared[count] = readInt("Enter portions prepared: ");
    served[count]   = readInt("Enter portions served: ");

    /* Validation of quantities */
    if (prepared[count] < 0 || served[count] < 0)
    {
        printf("\nERROR: Portions cannot be negative.\n");
        return;
    }
    if (served[count] > prepared[count])
    {
        printf("\nERROR: Served portions cannot exceed prepared portions.\n");
        return;
    }

    /* Calculations */
    leftover[count] = prepared[count] - served[count];

    if (prepared[count] == 0)              /* Avoid division by zero         */
    {
        waste[count] = 0;
        printf("\nNo food was prepared.\n");
    }
    else
    {
        waste[count] = (leftover[count] * 100.0f) / prepared[count];
    }

    /* Show result */
    printf("\nRecord Added Successfully!\n");
    printf("Food Item : %s\n", food[count]);
    printf("Prepared  : %d portions\n", prepared[count]);
    printf("Served    : %d portions\n", served[count]);
    printf("Leftover  : %d portions\n", leftover[count]);
    printf("Waste     : %.2f%%\n", waste[count]);

    if (waste[count] > WASTE_LIMIT)
        printf("WARNING: High Food Waste!\n");

    saveRecord(count);                     /* Save permanently to the file   */
    count++;
}

/* Option 2: print every stored record. */
void displayRecords(void)
{
    int i;

    if (count == 0)
    {
        printf("\nNo records available.\n");
        return;
    }

    printf("\n========== ALL CAFE RECORDS ==========\n");
    for (i = 0; i < count; i++)
    {
        printf("\nRecord %d\n", i + 1);
        printf("Date     : %s\n", date[i]);
        printf("Food     : %s\n", food[i]);
        printf("Prepared : %d portions\n", prepared[i]);
        printf("Served   : %d portions\n", served[i]);
        printf("Leftover : %d portions\n", leftover[i]);
        printf("Waste    : %.2f%%\n", waste[i]);
        printf("--------------------------------------\n");
    }
}

/* Option 3: show all items of one date plus the total waste for that day. */
void dailySummary(void)
{
    char searchDate[DATE_LEN];
    int i, found = 0;
    int totalPrepared = 0, totalServed = 0, totalLeftover = 0;
    float totalWaste;

    if (count == 0)
    {
        printf("\nNo records available.\n");
        return;
    }

    readWord("\nEnter date (DD/MM/YYYY): ", searchDate, DATE_LEN);

    printf("\n========== DAILY WASTE SUMMARY ==========\n");

    for (i = 0; i < count; i++)
    {
        if (strcmp(date[i], searchDate) == 0)
        {
            found = 1;
            printf("\n%s\n", food[i]);
            printf("Prepared : %d\n", prepared[i]);
            printf("Served   : %d\n", served[i]);
            printf("Leftover : %d\n", leftover[i]);
            printf("Waste    : %.2f%%\n", waste[i]);

            totalPrepared += prepared[i];
            totalServed   += served[i];
            totalLeftover += leftover[i];
        }
    }

    if (!found)
    {
        printf("\nNo records found for this date.\n");
        return;
    }

    totalWaste = (totalPrepared == 0) ? 0
               : (totalLeftover * 100.0f) / totalPrepared;

    printf("\n========== DAILY TOTAL ==========\n");
    printf("Total Prepared : %d portions\n", totalPrepared);
    printf("Total Served   : %d portions\n", totalServed);
    printf("Total Leftover : %d portions\n", totalLeftover);
    printf("Overall Waste  : %.2f%%\n", totalWaste);
}

/* Option 4: suggest how much to prepare next time.
 * Method: average past demand (served), plus a 5% safety buffer, rounded up.
 * This avoids both shortages and over-preparation. */
void suggestQuantity(void)
{
    char name[FOOD_LEN];
    int i, totalDemand = 0, records = 0, suggested;
    float averageDemand;

    if (count == 0)
    {
        printf("\nNo previous data available.\n");
        return;
    }

    printf("\n========== FUTURE PREPARATION ==========\n");
    readWord("Enter food name (Pizza/Pasta/Cold Coffee/Burger): ",
             name, FOOD_LEN);

    for (i = 0; i < count; i++)
    {
        if (equalsIgnoreCase(food[i], name))   /* case-insensitive match */
        {
            totalDemand += served[i];
            records++;
        }
    }

    if (records == 0)
    {
        printf("\nNo previous data available for %s.\n", name);
        return;
    }

    averageDemand = (float)totalDemand / records;
    suggested = (int)(averageDemand * 1.05f + 0.999f);   /* +5%, round up */

    printf("\nFood Item              : %s\n", name);
    printf("Previous Records       : %d\n", records);
    printf("Total Previous Demand  : %d portions\n", totalDemand);
    printf("Average Demand         : %.2f portions\n", averageDemand);
    printf("Suggested Preparation  : %d portions (average + 5%% buffer)\n",
           suggested);
}

/* Option 5: list every record whose waste is above WASTE_LIMIT. */
void highWaste(void)
{
    int i, found = 0;

    if (count == 0)
    {
        printf("\nNo records available.\n");
        return;
    }

    printf("\n========== HIGH WASTE REPORT ==========\n");
    printf("Waste Threshold: %.0f%%\n", WASTE_LIMIT);

    for (i = 0; i < count; i++)
    {
        if (waste[i] > WASTE_LIMIT)
        {
            found = 1;
            printf("\nHIGH WASTE ALERT!\n");
            printf("Date     : %s\n", date[i]);
            printf("Food     : %s\n", food[i]);
            printf("Prepared : %d portions\n", prepared[i]);
            printf("Served   : %d portions\n", served[i]);
            printf("Leftover : %d portions\n", leftover[i]);
            printf("Waste    : %.2f%%\n", waste[i]);
            printf("--------------------------------------\n");
        }
    }

    if (!found)
        printf("\nNo high waste records found.\n");
}
