#include <stdio.h>
#include <string.h>

#define MAX 100

/* Version 6: one structure stores one complete parking record. */
struct Date
{
    int day, month, year;
};

struct ParkingRecord
{
    int slotno;
    char number[12];       /* Vehicle number is the record ID. */
    int type;
    int minutein;
    int minuteout;         /* -1 = still parked */
    double charge;
    struct Date date;      /* Nested structure */
};

/* One array of structures replaces the Version 5 parallel arrays. */
struct ParkingRecord records[MAX];
int n = 0;

/* Function Prototypes */
void Banner(void);
void Menu(void);
int read_number(void);
int calc_hours(int minutes);
double get_rate(int type);
double calc_charge(int hours, double rate);
struct ParkingRecord create_record(int slot, char number[], int type,
                                   int minutein, struct Date date);
void show_receipt(struct ParkingRecord record, int minutes, int hours);
int slot_taken(int slot);
void search(char key[], int *pos, int *found);
double calculate_earnings(int index);
void swap_records(int a, int b);
void sort_by_charge(void);
void show_records(void);
void report_table(void);
void save_to_file(void);
void load_from_file(void);
void delete_record(void);
void search_partial(void);

int main(void)
{
    int choice;
    int slot, vtype, tin, tout;
    int minutes, hours;
    int overnight;
    int pos, found;
    int i, freeslots;
    char key[12];
    double rate;
    double amount;
    double earnings;
    struct Date date;

    Banner();
    load_from_file();

    do
    {
        Menu();

        printf("Choose an option: ");
        choice = read_number();

        switch(choice)
        {
            case 1:                  //Ayash
                if(n >= MAX)
                {
                    printf("Record list is full!\n");
                    break;
                }

                printf("Slot number (1-10): ");
                slot = read_number();

                if(slot < 1 || slot > 10)
                {
                    printf("Invalid slot number!\n");
                    break;
                }

                if(slot_taken(slot) == 1)
                {
                    printf("Parking slot is occupied!\n");
                    break;
                }

                printf("Vehicle number: ");
                scanf("%11s", key);

                search(key, &pos, &found);
                if(found == 1)
                {
                    printf("This vehicle is already parked!\n");
                    break;
                }

                printf("\n1. Car\n");
                printf("2. Bike\n");
                printf("3. Bicycle\n");

                printf("Vehicle type: ");
                vtype = read_number();

                if(vtype < 1 || vtype > 3)
                {
                    printf("Invalid vehicle type!\n");
                    break;
                }

                printf("Minute in (0-1439): ");
                tin = read_number();

                if(tin < 0 || tin > 1439)
                {
                    printf("Invalid entry time!\n");
                    break;
                }

                printf("Parking date (DD MM YYYY): ");
                scanf("%d%d%d", &date.day, &date.month, &date.year);

                /* create_record returns one complete structure. */
                records[n] = create_record(slot, key, vtype, tin, date);
                n++;

                rate = get_rate(vtype);
                printf("\nVehicle parked successfully!\n");
                printf("Rate: %.2f taka per hour\n", rate);

                break;

            case 2:  //DAIYAN
                printf("Vehicle number: ");
                scanf("%11s", key);

                search(key, &pos, &found);

                if(found == 0)
                {
                    printf("No such vehicle is parked!\n");
                    break;
                }

                printf("Minute out (0-1439): ");
                tout = read_number();

                if(tout < 0 || tout > 1439)
                {
                    printf("Invalid exit time!\n");
                    break;
                }

                if(tout == records[pos].minutein)
                {
                    printf("Invalid parking duration!\n");
                    break;
                }

                if(tout < records[pos].minutein)
                {
                    minutes = (1440 - records[pos].minutein) + tout;
                    overnight = 1;
                }
                else
                {
                    minutes = tout - records[pos].minutein;
                    overnight = 0;
                }

                hours = calc_hours(minutes);
                rate = get_rate(records[pos].type);

                amount = calc_charge(hours, rate);

                if(overnight == 1 && amount > 300.0)
                {
                    amount = 300.0;
                }

                records[pos].minuteout = tout;
                records[pos].charge = amount;

                show_receipt(records[pos], minutes, hours);

                break;

            case 3: //raiyan
                freeslots = 0;
                printf("Free slots:");
                for(i = 1; i <= 10; i++)
                {
                    if(slot_taken(i) == 0)
                    {
                        printf(" %d", i);
                        freeslots++;
                    }
                }
                printf("\nTotal free: %d\n", freeslots);

                break;

            case 4://raiyan
                printf("Enter vehicle number: ");
                scanf("%11s", key);

                search(key, &pos, &found);

                if(found == 1)
                {
                    printf("Vehicle found!\n");
                    printf("Slot number: %d\n", records[pos].slotno);
                    printf("Vehicle number: %s\n", records[pos].number);
                }
                else
                {
                    printf("Vehicle not found!\n");
                }

                break;

            case 5://dhrubho
                earnings = calculate_earnings(0);
                printf("Vehicles parked: %d\n", n);
                printf("Day's earnings: %.2f taka\n", earnings);

                break;

            case 6://raiyan
                sort_by_charge();
                show_records();

                break;

            case 7://DAIYAN
                report_table();

                break;

            case 8://dhrubo
                save_to_file();

                break;

            case 9:              //Ayash
                delete_record();
                break;

            case 10:             //Ayash
                search_partial();
                break;

            case 0://dhrobho
                save_to_file();
                printf("Thank you! Goodbye.\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 0);

    return 0;
}

/* Banner Function */
void Banner(void)
{
    printf("========================================\n");
    printf("        PARKING LOT MANAGER\n");
    printf("   Cars in, cars out, fair charges\n");
    printf("========================================\n");
}

/* Menu Function */
void Menu(void)
{
    printf("\n---------------- MENU ------------------\n");
    printf("1. Park a vehicle\n");
    printf("2. Release and charge\n");
    printf("3. Show free slots\n");
    printf("4. Search by vehicle number\n");
    printf("5. Day's earnings\n");
    printf("6. List all records (sorted by charge)\n");
    printf("7. Report: vehicle type by time of day\n");
    printf("8. Save to file\n");
    printf("9. Delete a record\n");
    printf("10.Search by a part of Vehicle number\n");
    printf("0. Exit\n");
    printf("----------------------------------------\n");
}

/* Input Function */
int read_number(void)
{
    int value;
    scanf("%d", &value);
    return value;
}

/* Calculate Hours */
int calc_hours(int minutes)
{
    return (minutes + 59) / 60;
}

/* Vehicle Rate Function */
double get_rate(int type)
{
    if(type == 1)
        return 30.0;

    else if(type == 2)
        return 20.0;

    else
        return 10.0;
}

/* Calculate Charge */
double calc_charge(int hours, double rate)
{
    return (double)hours * rate;
}

/* Create and return one complete parking record. */
struct ParkingRecord create_record(int slot, char number[], int type,
                                   int minutein, struct Date date)
{
    struct ParkingRecord record;

    record.slotno = slot;
    strcpy(record.number, number);
    record.type = type;
    record.minutein = minutein;
    record.minuteout = -1;
    record.charge = 0.0;
    record.date = date;

    return record;
}

/* Receipt Function: receives the whole record as one parameter. */
void show_receipt(struct ParkingRecord record, int minutes, int hours)
{
    printf("\n--------------- RECEIPT ----------------\n");
    printf("Slot no.       : %d\n", record.slotno);
    printf("Vehicle number : %s\n", record.number);
    printf("Vehicle type   : %d\n", record.type);
    printf("Parking date   : %02d/%02d/%04d\n",
           record.date.day, record.date.month, record.date.year);
    printf("Minute in      : %d\n", record.minutein);
    printf("Minute out     : %d\n", record.minuteout);
    printf("Time parked    : %d min\n", minutes);
    printf("Billed hours   : %d\n", hours);
    printf("Charge         : %.2f taka\n", record.charge);
    printf("----------------------------------------\n");
}

/* returns 1 if a parked vehicle is using this slot */
int slot_taken(int slot)
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(records[i].slotno == slot && records[i].minuteout == -1)
            return 1;
    }
    return 0;
}

/* Search for an active vehicle using a simple loop. */
void search(char key[], int *pos, int *found)
{
    int i;

    *pos = -1;
    *found = 0;

    for(i = 0; i < n; i++)
    {
        if(strcmp(key, records[i].number) == 0 && records[i].minuteout == -1)
        {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

/* Recursive function to add all parking charges. */
double calculate_earnings(int index)
{
    if(index == n)
        return 0.0;

    if(records[index].minuteout != -1)
        return records[index].charge + calculate_earnings(index + 1);

    return calculate_earnings(index + 1);
}

/* Swap two complete records with one structure assignment sequence. */
void swap_records(int a, int b)
{
    struct ParkingRecord temp;

    temp = records[a];
    records[a] = records[b];
    records[b] = temp;
}

/* bubble sort - biggest charge first (same as Version 5) */
void sort_by_charge(void)
{
    int i, j;

    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - 1 - i; j++)
        {
            if(records[j].charge < records[j + 1].charge)
                swap_records(j, j + 1);
        }
    }
}

/* Display all parking records. */
void show_records(void)
{
    int i;

    if(n == 0)
    {
        printf("No records yet.\n");
        return;
    }

    printf("\nSlot  Vehicle      Type  In     Out    Charge\n");

    for(i = 0; i < n; i++)
    {
        printf("%-5d %-12s %-5d %-6d ", records[i].slotno,
               records[i].number, records[i].type, records[i].minutein);

        if(records[i].minuteout == -1)
            printf("%-6s parked\n", "-");
        else
            printf("%-6d %.2f\n", records[i].minuteout, records[i].charge);
    }
}

/* 2D array report: row = vehicle type, column = part of the day */
void report_table(void)
{
    int count[3][4];
    char names[3][8] = {"Car", "Bike", "Bicycle"};
    int r, c, i, total;

    for(r = 0; r < 3; r++)
    {
        for(c = 0; c < 4; c++)
            count[r][c] = 0;
    }

    for(i = 0; i < n; i++)
        count[records[i].type - 1][records[i].minutein / 360]++;

    printf("\n          00-06  06-12  12-18  18-24  Total\n");

    for(r = 0; r < 3; r++)
    {
        total = 0;
        printf("%-9s", names[r]);

        for(c = 0; c < 4; c++)
        {
            printf("%5d  ", count[r][c]);
            total = total + count[r][c];
        }
        printf("%5d\n", total);
    }
}

/* save all records to a text file, one complete record per line */
void save_to_file(void)
{
    FILE *fp;
    int i;

    fp = fopen("parking.txt", "w");

    if(fp == NULL)
    {
        printf("Cannot open the file.\n");
        return;
    }

    for(i = 0; i < n; i++)
    {
        fprintf(fp, " SLOT NO. :%d\n Vehicle Number:%s\n Vehicle Type:%d\n Minute IN:%d\n Minute OUT:%d\n Charge:%.2f\n Date:%d-%d-%d",
                records[i].slotno, records[i].number, records[i].type,
                records[i].minutein, records[i].minuteout, records[i].charge,
                records[i].date.day, records[i].date.month, records[i].date.year);
    }

    fclose(fp);
    printf("Saved %d record(s).\n", n);
}

/* load records. Old Version 5 lines (without a date) still work. */
void load_from_file(void)
{
    FILE *fp;
    char rest[100];

    n = 0;
    fp = fopen("parking.txt", "r");

    if(fp == NULL)
        return;                  /* no file yet */

    while(n < MAX && fscanf(fp, "%d%11s%d%d%d%lf",
                            &records[n].slotno, records[n].number,
                            &records[n].type, &records[n].minutein,
                            &records[n].minuteout, &records[n].charge) == 6)
    {
        /* Read the optional date values remaining on this same line. */
        records[n].date.day = 0;
        records[n].date.month = 0;
        records[n].date.year = 0;

        if(fgets(rest, sizeof(rest), fp) != NULL)
        {
            sscanf(rest, "%d%d%d", &records[n].date.day,
                   &records[n].date.month, &records[n].date.year);
        }

        n++;
    }

    fclose(fp);
    printf("Loaded %d record(s) from the file.\n", n);
}

/* Delete a vehicle record */
/* Delete a record by vehicle number. */
void delete_record(void)
{
    char key[12];
    int i;

    printf("Enter vehicle number: ");
    scanf("%11s", key);

    for(i = 0; i < n; i++)
    {
        if(strcmp(records[i].number, key) == 0)
        {
            records[i] = records[n - 1];
            n--;

            printf("Record deleted!\n");
            return;
        }
    }

    printf("Vehicle not found!\n");
}

/* Find active vehicles whose number starts with the entered text. */
void search_partial(void)
{
    char key[12];
    int i, j, found = 0;

    printf("Enter vehicle number: ");
    scanf("%11s", key);

    for(i = 0; i < n; i++)
    {
        if(records[i].minuteout == -1)
        {
            j = 0;

            while(key[j] != '\0' && records[i].number[j] == key[j])
            {
                j++;
            }

            if(key[j] == '\0')
            {
                printf("Vehicle: %s\n", records[i].number);
                printf("Slot: %d\n", records[i].slotno);
                found = 1;
            }
        }
    }

    if(found == 0)
    {
        printf("Vehicle not found\n");
    }
}
