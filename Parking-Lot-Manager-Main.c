
#include <stdio.h>
#include <string.h>

#define MAX 100

/* parallel arrays--> A */
int slotno[MAX];
char number[MAX][12];
int type[MAX];
int minutein[MAX];
int minuteout[MAX];      /* -1 = still parked */
double charge[MAX];
int n = 0;

/* Function Prototypes */
void Banner(void);
void Menu(void);
int read_number(void);
int calc_hours(int minutes);
double get_rate(int type);
double calc_charge(int hours, double rate);
void show_receipt(int slot, char number[], int type,
                  int minutein, int minuteout,
                  int minutes, int hours, double charge);
int slot_taken(int slot);
void search(char key[], int *pos, int *found);
void swap_records(int a, int b);
void sort_by_charge(void);
void show_records(void);
void report_table(void);
void save_to_file(void);
void load_from_file(void);


void delete_record(void);//in case 9

void search_partial(void);//in case 10

int main(void)
{
    int choice;
    int slot, vtype, tin, tout;
    int minutes, hours;
    int overnight;
    int pos, found;
    int i, freeslots;
    char key[12];//using it as a key to search vehicle number in the main number string
    double rate;
    double amount;
    double earnings;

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

                rate = get_rate(vtype);

                slotno[n] = slot;
                strcpy(number[n], key);
                type[n] = vtype;
                minutein[n] = tin;
                minuteout[n] = -1;
                charge[n] = 0.0;
                n++;

                printf("\nVehicle parked successfully!\n");
                printf("Rate: %.2f taka per hour\n", rate);

                break;

            case 2:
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

                if(tout == minutein[pos])
                {
                    printf("Invalid parking duration!\n");
                    break;
                }

                if(tout < minutein[pos])
                {
                    minutes = (1440 - minutein[pos]) + tout;
                    overnight = 1;
                }
                else
                {
                    minutes = tout - minutein[pos];
                    overnight = 0;
                }

                hours = calc_hours(minutes);
                rate = get_rate(type[pos]);

                amount = calc_charge(hours, rate);

                if(overnight == 1 && amount > 300.0)
                {
                    amount = 300.0;
                }

                minuteout[pos] = tout;
                charge[pos] = amount;

                show_receipt(slotno[pos], number[pos], type[pos],
                             minutein[pos], tout,
                             minutes, hours, amount);

                break;

            case 3:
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

            case 4:
                printf("Enter vehicle number: ");
                scanf("%11s", key);

                search(key, &pos, &found);

                if(found == 1)
                {
                    printf("Vehicle found!\n");
                    printf("Slot number: %d\n", slotno[pos]);
                    printf("Vehicle number: %s\n", number[pos]);
                }
                else
                {
                    printf("Vehicle not found!\n");
                }

                break;

            case 5:
                earnings = 0.0;
                for(i = 0; i < n; i++)
                {
                    if(minuteout[i] != -1)
                        earnings = earnings + charge[i];
                }
                printf("Vehicles parked: %d\n", n);
                printf("Day's earnings: %.2f taka\n", earnings);

                break;

            case 6:
                sort_by_charge();
                show_records();

                break;

            case 7:
                report_table();

                break;

            case 8:
                save_to_file();

                break;
           case 9:              //Ayash
                  delete_record();
                 break;

           case 10:             //Ayash
               search_partial();
                break;

            case 0:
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
    return hours * rate;
}

/* Receipt Function */
void show_receipt(int slot, char number[], int type,
                  int minutein, int minuteout,
                  int minutes, int hours, double charge)
{
    printf("\n--------------- RECEIPT ----------------\n");
    printf("Slot no.       : %d\n", slot);
    printf("Vehicle number : %s\n", number);
    printf("Vehicle type   : %d\n", type);
    printf("Minute in      : %d\n", minutein);
    printf("Minute out     : %d\n", minuteout);
    printf("Time parked    : %d min\n", minutes);
    printf("Billed hours   : %d\n", hours);
    printf("Charge         : %.2f taka\n", charge);
    printf("----------------------------------------\n");
}

/* returns 1 if a parked vehicle is using this slot */
int slot_taken(int slot)
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(slotno[i] == slot && minuteout[i] == -1)
            return 1;
    }
    return 0;
}

/* Search Function
   the position and whether it was found.*/
void search(char key[], int *pos, int *found)
{
    int i;

    *found = 0;
    *pos = -1;

    for(i = 0; i < n; i++)
    {
        if(strcmp(number[i], key) == 0 && minuteout[i] == -1)
        {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

/* swap record a and b in ALL the arrays */
void swap_records(int a, int b)
{
    int t;
    double d;
    char s[12];

    t = slotno[a];     slotno[a] = slotno[b];         slotno[b] = t;
    t = type[a];       type[a] = type[b];             type[b] = t;
    t = minutein[a];   minutein[a] = minutein[b];     minutein[b] = t;
    t = minuteout[a];  minuteout[a] = minuteout[b];   minuteout[b] = t;
    d = charge[a];     charge[a] = charge[b];         charge[b] = d;

    strcpy(s, number[a]);
    strcpy(number[a], number[b]);
    strcpy(number[b], s);
}

/* bubble sort - biggest charge first */
void sort_by_charge(void)
{
    int i, j;

    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - 1 - i; j++)
        {
            if(charge[j] < charge[j + 1])
                swap_records(j, j + 1);
        }
    }
}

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
        printf("%-5d %-12s %-5d %-6d ", slotno[i], number[i], type[i], minutein[i]);

        if(minuteout[i] == -1)
            printf("%-6s parked\n", "-");
        else
            printf("%-6d %.2f\n", minuteout[i], charge[i]);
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
        count[type[i] - 1][minutein[i] / 360]++;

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

/* save all records to a text file */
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
        fprintf(fp, "%d %s %d %d %d %.2f\n",
                slotno[i], number[i], type[i],
                minutein[i], minuteout[i], charge[i]);
    }

    fclose(fp);
    printf("Saved %d record(s).\n", n);
}

/* load records */
void load_from_file(void)
{
    FILE *fp;

    n = 0;
    fp = fopen("parking.txt", "r");

    if(fp == NULL)
        return;                  /* no file yet */

    while(n < MAX && fscanf(fp, "%d%11s%d%d%d%lf",
                            &slotno[n], number[n], &type[n],
                            &minutein[n], &minuteout[n], &charge[n]) == 6)
    {
        n++;
    }

    fclose(fp);
    printf("Loaded %d record(s) from the file.\n", n);
}



/* Delete a vehicle record-->(a) */
void delete_record(void)
{
    char key[12];
    int i;

    printf("Enter vehicle number: ");
    scanf("%11s", key);

    for(i = 0; i < n; i++)
    {
        if(strcmp(number[i], key) == 0)
        {
            slotno[i] = slotno[n-1];
            strcpy(number[i], number[n-1]);
            type[i] = type[n-1];
            minutein[i] = minutein[n-1];
            minuteout[i] = minuteout[n-1];
            charge[i] = charge[n-1];

            n--;

            printf("Record deleted!\n");
            return;
        }
    }

    printf("Vehicle not found!\n");
}




void search_partial(void)
{
    char key[12];
    int i, j, found = 0;

    printf("Enter vehicle number: ");
    scanf("%11s", key);

    for(i = 0; i < n; i++)
    {
        if(minuteout[i] == -1)
        {
            j = 0;

            while(key[j] != '\0' && number[i][j] == key[j])
            {
                j++;
            }

            if(key[j] == '\0')
            {
                printf("Vehicle: %s\n", number[i]);
                printf("Slot: %d\n", slotno[i]);
                found = 1;
            }
        }
    }

    if(found == 0)
    {
        printf("Vehicle not found\n");
    }
}


