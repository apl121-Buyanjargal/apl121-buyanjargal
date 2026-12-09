#include <stdio.h>
#include <string.h>

#define MAX 366
#define FILE_NAME "data/weather.txt"

typedef struct {
    char date[11];
    float temp;
    float wind;
    char note[100];
} Weather;

int readLine(char s[], int size);
float readNumber(char prompt[], float min, float max);
int validDate(char date[]);
int findDate(Weather a[], int n, char date[]);
void addWeather(Weather a[], int *n);
void printWeather(Weather w);
void showAll(Weather a[], int n);
void searchWeather(Weather a[], int n);
void sortWeather(Weather a[], int n);
float monthlySum(Weather a[], int n, char month[], int *count);
void monthlyReport(Weather a[], int n);
int loadWeather(Weather a[]);
int saveWeather(Weather a[], int n);

int main(void) {
    Weather a[MAX];
    int n = loadWeather(a), choice;
    float x;
    if (n < 0) return 1;
    printf("Loaded %d record(s).\n", n);
    do {
        printf("\n--- WEATHER DIARY ---\n");
        printf("1. Add record\n2. Show records\n3. Search by date\n");
        printf("4. Sort by temperature\n5. Monthly average\n0. Save and exit\n");
        x = readNumber("Choice: ", 0, 5);
        if (x == -999) choice = 0;
        else if (x != (int)x) choice = -1;
        else choice = (int)x;
        switch (choice) {
            case 1: addWeather(a, &n); break;
            case 2: showAll(a, n); break;
            case 3: searchWeather(a, n); break;
            case 4: sortWeather(a, n); showAll(a, n); break;
            case 5: monthlyReport(a, n); break;
            case 0: if (!saveWeather(a, n)) return 1; break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}

// Read a line, even if it contains spaces.
int readLine(char s[], int size) {
    int c;
    if (fgets(s, size, stdin) == NULL) return 0;
    if (strchr(s, '\n') == NULL) {
        c = getchar();
        if (c != '\n' && c != EOF) {
            while (c != '\n' && c != EOF) c = getchar();
            return -1;
        }
    }
    s[strcspn(s, "\r\n")] = '\0';
    return 1;
}

float readNumber(char prompt[], float min, float max) {
    char line[100], extra;
    float x;
    int r;
    while (1) {
        printf("%s", prompt);
        r = readLine(line, sizeof(line));
        if (r == 0) return -999;
        if (r == 1 && sscanf(line, "%f %c", &x, &extra) == 1 &&
            x >= min && x <= max) return x;
        printf("Invalid number. Try again.\n");
    }
}

int validDate(char date[]) {
    int y, m, d;
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-') return 0;
    for (int i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) return 0;
    }
    sscanf(date, "%d-%d-%d", &y, &m, &d);
    if (y < 1 || m < 1 || m > 12) return 0;
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) days[1] = 29;
    return d >= 1 && d <= days[m-1];
}

int findDate(Weather a[], int n, char date[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].date, date) == 0) return i;
    }
    return -1;
}

void addWeather(Weather a[], int *n) {
    Weather w;
    char date[100];
    int r;
    if (*n == MAX) { puts("Diary is full."); return; }
    printf("Date (YYYY-MM-DD): ");
    r = readLine(date, sizeof(date));
    if (r != 1 || !validDate(date)) { puts("Invalid date."); return; }
    if (findDate(a, *n, date) != -1) { puts("Date already exists."); return; }
    strcpy(w.date, date);
    w.temp = readNumber("Temperature (C): ", -60, 50);
    if (w.temp == -999) return;
    w.wind = readNumber("Wind (m/s): ", 0, 100);
    if (w.wind == -999) return;
    printf("Note: ");
    r = readLine(w.note, sizeof(w.note));
    if (r != 1 || strlen(w.note) == 0 || strchr(w.note, '|')) {
        puts("Invalid note. Record was not added."); return;
    }
    a[*n] = w;
    (*n)++;
    puts("Record added.");
}

void printWeather(Weather w) {
    char *category, *advice;
    if (w.temp >= 0) { category = "Warm"; advice = "Light shirt"; }
    else if (w.temp >= -10) { category = "Cool"; advice = "Warm shirt"; }
    else if (w.temp >= -20) { category = "Cold"; advice = "Jacket"; }
    else if (w.temp >= -30) { category = "Very cold"; advice = "Thick winter coat"; }
    else { category = "Extreme cold"; advice = "Avoid going outside if possible"; }
    printf("%s | %.2f C | %.2f F | %.2f m/s | %s | %s | %s\n",
           w.date, w.temp, w.temp * 9.0 / 5 + 32, w.wind, category, advice, w.note);
}

void showAll(Weather a[], int n) {
    int coldest = 0;
    if (n == 0) { puts("No records."); return; }
    puts("Date | Celsius | Fahrenheit | Wind | Category | Advice | Note");
    for (int i = 0; i < n; i++) {
        printWeather(a[i]);
        if (a[i].temp < a[coldest].temp) coldest = i;
    }
    printf("Coldest: %s (%.2f C)\n", a[coldest].date, a[coldest].temp);
}

void searchWeather(Weather a[], int n) {
    char date[100];
    printf("Search date: ");
    if (readLine(date, sizeof(date)) != 1 || !validDate(date)) {
        puts("Invalid date."); return;
    }
    int i = findDate(a, n, date);
    if (i == -1) puts("Date not found.");
    else printWeather(a[i]);
}

// Bubble sort
void sortWeather(Weather a[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (a[j].temp > a[j+1].temp) {
                Weather t = a[j];
                a[j] = a[j+1];
                a[j+1] = t;
            }
        }
    }
}

// Recursive sum for the selected month
float monthlySum(Weather a[], int n, char month[], int *count) {
    if (n == 0) return 0;
    if (strncmp(a[n-1].date, month, 7) == 0) {
        (*count)++;
        return a[n-1].temp + monthlySum(a, n-1, month, count);
    }
    return monthlySum(a, n-1, month, count);
}

void monthlyReport(Weather a[], int n) {
    char month[100], date[11];
    int count = 0;
    printf("Month (YYYY-MM): ");
    if (readLine(month, sizeof(month)) != 1 || strlen(month) != 7) {
        puts("Invalid month."); return;
    }
    strcpy(date, month);
    strcat(date, "-01");
    if (!validDate(date)) { puts("Invalid month."); return; }
    float sum = monthlySum(a, n, month, &count);
    if (count == 0) puts("No records for this month.");
    else printf("%s: %d record(s), average %.2f C\n", month, count, sum/count);
}

int loadWeather(Weather a[]) {
    FILE *f = fopen(FILE_NAME, "r");
    int n = 0, r;
    char line[200], extra;
    Weather w;
    if (f == NULL) {
        f = fopen(FILE_NAME, "a");
        if (f == NULL) { puts("Cannot open data file."); return -1; }
        fclose(f);
        f = fopen(FILE_NAME, "r");
        if (f == NULL) return -1;
    }
    while ((r = fscanf(f, "%199[^\n]", line)) == 1) {
        int end = fgetc(f);
        line[strcspn(line, "\r")] = '\0';
        if (n == MAX || (end != '\n' && end != EOF) ||
            sscanf(line, "%10[^|]|%f|%f|%99[^|\r\n]%c", w.date, &w.temp, &w.wind, w.note, &extra) != 4 ||
            !validDate(w.date) || !(w.temp >= -60 && w.temp <= 50) ||
            !(w.wind >= 0 && w.wind <= 100) || findDate(a, n, w.date) != -1) {
            fclose(f); puts("Invalid data file."); return -1;
        }
        a[n++] = w;
    }
    if (ferror(f) || r != EOF) { fclose(f); puts("Invalid data file."); return -1; }
    fclose(f);
    return n;
}

int saveWeather(Weather a[], int n) {
    FILE *f = fopen(FILE_NAME, "w");
    if (f == NULL) { puts("Cannot save data."); return 0; }
    for (int i = 0; i < n; i++) {
        if (fprintf(f, "%s|%.9g|%.9g|%s\n", a[i].date, a[i].temp, a[i].wind, a[i].note) < 0) {
            fclose(f); puts("Cannot save data."); return 0;
        }
    }
    if (fclose(f) != 0) { puts("Cannot save data."); return 0; }
    puts("Saved. Goodbye!");
    return 1;
}
