# Parking Lot Manager

A menu-driven C program that parks vehicles, releases them, and calculates the charge. It was built in six versions as the final project for **CSE 115L (Programming Language I Lab)** at North South University.

## Features

- Park a vehicle in one of 10 slots
- Release a vehicle and print a receipt
- Show free slots
- Search parked vehicles by full number, or by the first few characters
- Show the day’s earnings
- List all records, sorted by charge
- Report vehicle type by time of day (2D array)
- Delete a record
- Save records to a text file and load them at startup

## Charging rules

| Vehicle | Rate per hour |
|---------|---------------|
| Car     | 30 taka |
| Bike    | 20 taka |
| Bicycle | 10 taka |

- A part hour is rounded up: `(minutes + 59) / 60`. So 60 minutes is 1 hour and 61 minutes is 2 hours.
- If the exit time is earlier than the entry time, the vehicle stayed overnight, and the charge is capped at 300 taka.
- Times are entered as minutes after midnight (0–1439). For example, 10:00 AM is `600`.

## How to run

With GCC:

```bash
cd v6
gcc -std=c99 -Wall v6.c -o parking
./parking
```

On Windows, run `parking.exe` instead of `./parking`. In Code::Blocks, open `v6/v6.c` and press **F9**.

Records are stored in `parking.txt` in the folder the program runs from. Vehicle numbers can be up to 11 characters, without spaces.

## How to use

When the program starts, type a menu number and press **Enter**. Answer each question the same way. Type numbers where a number is asked for, because letters can make the program loop.

| Option | What it does | What you type |
|--------|--------------|---------------|
| 1 | Park a vehicle | Slot, vehicle number, type (1 Car, 2 Bike, 3 Bicycle), entry minute, date |
| 2 | Release and charge | Vehicle number, exit minute |
| 3 | Show free slots | Nothing |
| 4 | Search by vehicle number | Full vehicle number |
| 5 | Day’s earnings | Nothing |
| 6 | List records, highest charge first | Nothing |
| 7 | Report by vehicle type and time of day | Nothing |
| 8 | Save to file | Nothing |
| 9 | Delete a record | Vehicle number |
| 10 | Search by the start of a number | First few characters |
| 0 | Save and exit | Nothing |

Vehicle numbers are case-sensitive: `AB1234` and `ab1234` are different.

### Converting time to minutes

Minutes = hours × 60 + minutes, using the 24-hour clock.

| Time | Type this |
|------|-----------|
| 8:30 AM | `510` |
| 10:00 AM | `600` |
| 2:15 PM | `855` |
| 11:00 PM | `1380` |

## Sample run

A car parks at 10:00 AM (menu shortened):

```text
Choose an option: 1
Slot number (1-10): 1
Vehicle number: AB1234

1. Car
2. Bike
3. Bicycle
Vehicle type: 1
Minute in (0-1439): 600
Parking date (DD MM YYYY): 27 12 2026

Vehicle parked successfully!
Rate: 30.00 taka per hour
```

It leaves at 11:01 AM. The 61 minutes are billed as 2 hours:

```text
Choose an option: 2
Vehicle number: AB1234
Minute out (0-1439): 661

--------------- RECEIPT ----------------
Slot no.       : 1
Vehicle number : AB1234
Vehicle type   : 1
Parking date   : 27/12/2026
Minute in      : 600
Minute out     : 661
Time parked    : 61 min
Billed hours   : 2
Charge         : 60.00 taka
----------------------------------------
```

### More examples to try

| Vehicle | In | Out | Billed | Charge |
|---------|----|-----|--------|--------|
| Car | 600 | 645 | 1 hour | 30 taka |
| Car | 600 | 660 | 1 hour | 30 taka |
| Bike | 615 | 750 | 3 hours | 60 taka |
| Bicycle | 480 | 570 | 2 hours | 20 taka |
| Car (overnight) | 1200 | 480 | 12 hours | 300 taka (capped) |

## Versions

| Folder | What was added |
|--------|----------------|
| `v1`   | Welcome screen, menu and a sample record using `printf` |
| `v2`   | Input with `scanf` and arithmetic |
| `v3`   | Functions |
| `v4`   | Menu loop, `switch` and input validation (with a test log) |
| `v5`   | Parallel arrays, strings, pointers and file storage |
| `v6`   | Array of structures with a nested `Date` |

## Team

| Name | Student ID |
|------|------------|
| Raiyan Bin Zaman | 2631911042 |
| Ayash | *add full name and ID* |
| Daiyan Tasif  | 2633079042 |
| Rafin Ahsan Dhrubo | 2632366042 |

## License

Released under the [MIT License](LICENSE).
