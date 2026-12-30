/* Fruit Sales Management System */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STAFF 50
#define MAX_PRODUCTS 50
#define MAX_CART 50

#define MANAGER_ID "manager"
#define MANAGER_PASS "admin123"

#define PRODUCT_FILE "products.dat"
#define ASSIST_FILE "assistants.dat"
#define CASHIER_FILE "cashiers.dat"
#define SALES_FILE "sales.txt"

#define SALE_FORMAT "%10s %49s %d %19s %19s %d %f"

struct Product
{
    char code[20];
    char desc[40];
    float price;
};

struct Staff
{
    char id[20];
    char password[20];
    char name[50];
    int counter;
};

void clearLine(void);
void readWord(char *prompt, char *out);
int readInt(char *prompt, int min, int max);
void getDate(char *out, int daysAgo);

int initProducts(void);
int loadProducts(struct Product list[]);
int findProduct(struct Product list[], int n, char *code);

int loadStaff(char *file, struct Staff list[]);
int login(char *file, struct Staff *user);
int idUsed(char *file, char *id);
int counterUsed(struct Staff list[], int n, int counter);
void registerStaff(char *file, int isCashier);

void printReceipt(FILE *out, char *no, struct Staff *cashier,
                  struct Product list[], int cart[], int qty[], int n);
void saveSale(struct Staff *cashier, struct Product list[],
              int cart[], int qty[], int n);
void checkout(struct Staff *cashier);

void summary(char *title, char *from);
void topProducts(void);
void counterReport(void);

void clearLine(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void readWord(char *prompt, char *out)
{
    printf("%s", prompt);
    scanf("%19s", out);
    clearLine();
}

int readInt(char *prompt, int min, int max)
{
    int num;
    do
    {
        printf("%s (%d-%d): ", prompt, min, max);
        if (scanf("%d", &num) != 1)
            num = min - 1;
        clearLine();
    } while (num < min || num > max);
    return num;
}

void getDate(char *out, int daysAgo)
{
    time_t now = time(NULL);
    time_t selected = now - daysAgo * 86400;
    struct tm *local = localtime(&selected);
    strftime(out, 11, "%Y-%m-%d", local);
}

int initProducts(void)
{
    struct Product list[] = {
        {"F001", "Apple", 1.50f},
        {"F002", "Banana", 0.80f},
        {"F003", "Orange", 1.20f},
        {"F004", "Mango", 3.00f},
        {"F005", "Watermelon", 8.50f},
        {"F006", "Grapes (500g)", 9.90f}
    };

    FILE *file = fopen(PRODUCT_FILE, "rb");
    if (file != NULL)
    {
        fclose(file);
        return 1;
    }

    file = fopen(PRODUCT_FILE, "wb");
    if (file == NULL)
    {
        printf("Error: Cannot create product data.\n");
        return 0;
    }
    fwrite(list, sizeof(struct Product), 6, file);
    fclose(file);
    return 1;
}

int loadProducts(struct Product list[])
{
    int n = 0;
    FILE *file = fopen(PRODUCT_FILE, "rb");
    if (file == NULL)
        return 0;
    while (n < MAX_PRODUCTS &&
           fread(&list[n], sizeof(struct Product), 1, file) == 1)
        n++;
    fclose(file);
    return n;
}

int findProduct(struct Product list[], int n, char *code)
{
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(list[i].code, code) == 0)
            return i;
    return -1;
}

int loadStaff(char *file, struct Staff list[])
{
    int n = 0;
    FILE *fptr = fopen(file, "rb");
    if (fptr == NULL)
        return 0;
    while (n < MAX_STAFF &&
           fread(&list[n], sizeof(struct Staff), 1, fptr) == 1)
        n++;
    fclose(fptr);
    return n;
}

int login(char *file, struct Staff *user)
{
    struct Staff list[MAX_STAFF];
    char id[20];
    char password[20];
    int n = loadStaff(file, list);
    int i;

    readWord("Staff ID: ", id);
    readWord("Password: ", password);

    for (i = 0; i < n; i++)
        if (strcmp(list[i].id, id) == 0 &&
            strcmp(list[i].password, password) == 0)
        {
            strcpy(user->id, list[i].id);
            strcpy(user->password, list[i].password);
            strcpy(user->name, list[i].name);
            user->counter = list[i].counter;
            printf("\nWelcome, %s!\n", user->name);
            return 1;
        }

    printf("Invalid ID or password.\n");
    return 0;
}

int idUsed(char *file, char *id)
{
    struct Staff list[MAX_STAFF];
    int n = loadStaff(file, list);
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(list[i].id, id) == 0)
            return 1;
    return 0;
}

int counterUsed(struct Staff list[], int n, int counter)
{
    int i;
    for (i = 0; i < n; i++)
        if (list[i].counter == counter)
            return 1;
    return 0;
}

void registerStaff(char *file, int isCashier)
{
    struct Staff list[MAX_STAFF] = {0};
    struct Staff *staff;
    int n = loadStaff(file, list);

    if (n == MAX_STAFF)
    {
        printf("Staff list is full.\n");
        return;
    }

    staff = &list[n];
    readWord("New staff ID: ", staff->id);
    while (strcmp(staff->id, MANAGER_ID) == 0 ||
           idUsed(ASSIST_FILE, staff->id) ||
           idUsed(CASHIER_FILE, staff->id))
    {
        printf("ID already used.\n");
        readWord("New staff ID: ", staff->id);
    }

    readWord("Password: ", staff->password);

    printf("Full name: ");
    scanf("%49[^\n]", staff->name);
    clearLine();
    while (strlen(staff->name) == 0)
    {
        printf("Full name: ");
        scanf("%49[^\n]", staff->name);
        clearLine();
    }

    if (isCashier)
    {
        staff->counter = readInt("Counter number", 1, 99);
        while (counterUsed(list, n, staff->counter))
        {
            printf("Counter already assigned.\n");
            staff->counter = readInt("Counter number", 1, 99);
        }
    }
    else
    {
        staff->counter = 0;
    }

    FILE *fptr = fopen(file, "wb");
    if (fptr == NULL)
    {
        printf("Cannot save staff record.\n");
        return;
    }
    fwrite(list, sizeof(struct Staff), n + 1, fptr);
    fclose(fptr);
    printf("%s registered successfully.\n", staff->name);
}

void printReceipt(FILE *out, char *no, struct Staff *cashier,
                  struct Product list[], int cart[], int qty[], int n)
{
    float total = 0;
    int i;

    fprintf(out, "\n============== FRUIT SHOP RECEIPT ==============\n");
    fprintf(out, "Receipt: %s\nCounter: %d\nCashier: %s\n",
            no, cashier->counter, cashier->name);
    fprintf(out, "%-20s %5s %9s %9s\n",
            "Product", "Qty", "Unit(RM)", "Total(RM)");

    for (i = 0; i < n; i++)
    {
        float line = list[cart[i]].price * qty[i];
        total += line;
        fprintf(out, "%-20s %5d %9.2f %9.2f\n",
                list[cart[i]].desc, qty[i],
                list[cart[i]].price, line);
    }
    fprintf(out, "TOTAL: RM %.2f\n", total);
}

void saveSale(struct Staff *cashier, struct Product list[],
              int cart[], int qty[], int n)
{
    char date[11];
    char stamp[20];
    char no[50];
    char path[100];
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    FILE *receipt;
    FILE *sales;
    int i;
    int sequence = 1;

    strftime(stamp, sizeof(stamp), "%Y%m%d-%H%M%S", local);
    getDate(date, 0);
    sprintf(no, "R%s-C%d", stamp, cashier->counter);
    sprintf(path, "receipts/%s.txt", no);

    receipt = fopen(path, "r");
    while (receipt != NULL)
    {
        fclose(receipt);
        sequence++;
        sprintf(no, "R%s-C%d-%d", stamp, cashier->counter, sequence);
        sprintf(path, "receipts/%s.txt", no);
        receipt = fopen(path, "r");
    }

    receipt = fopen(path, "w");
    sales = fopen(SALES_FILE, "a");
    if (receipt == NULL || sales == NULL)
    {
        if (receipt != NULL)
            fclose(receipt);
        if (sales != NULL)
            fclose(sales);
        printf("Error: Sale could not be saved.\n");
        return;
    }

    printReceipt(receipt, no, cashier, list, cart, qty, n);

    for (i = 0; i < n; i++)
        fprintf(sales, "%s %s %d %s %s %d %.2f\n",
                date, no, cashier->counter, cashier->id,
                list[cart[i]].code, qty[i], list[cart[i]].price);

    fclose(receipt);
    fclose(sales);

    printReceipt(stdout, no, cashier, list, cart, qty, n);
    printf("Saved to %s\n", path);
}

void checkout(struct Staff *cashier)
{
    struct Product list[MAX_PRODUCTS];
    int count = loadProducts(list);
    int cart[MAX_CART];
    int qty[MAX_CART];
    int n = 0;
    char code[20];
    int i;

    if (count == 0)
    {
        printf("No products available.\n");
        return;
    }

    for (i = 0; i < count; i++)
        printf("%-6s %-20s RM %.2f\n",
               list[i].code, list[i].desc, list[i].price);

    readWord("Product code (0 to finish): ", code);
    while (strcmp(code, "0") != 0)
    {
        for (i = 0; i < (int)strlen(code); i++)
            code[i] = toupper(code[i]);

        int index = findProduct(list, count, code);
        if (index == -1)
        {
            printf("Product not found.\n");
        }
        else
        {
            int position = 0;
            while (position < n && cart[position] != index)
                position++;

            if (position == MAX_CART)
            {
                printf("Cart is full.\n");
            }
            else
            {
                if (position == n)
                {
                    cart[n] = index;
                    qty[n] = 0;
                    n++;
                }
                qty[position] += readInt("Quantity", 1, 1000);
            }
        }
        readWord("Product code (0 to finish): ", code);
    }

    if (n > 0 &&
        readInt("Confirm sale? 1=Yes 0=No", 0, 1) == 1)
        saveSale(cashier, list, cart, qty, n);
    else
        printf("Sale cancelled.\n");
}

void summary(char *title, char *from)
{
    char date[11];
    char no[50];
    char cashier[20];
    char code[20];
    char last[50] = "";
    int counter;
    int qty;
    float price;
    float total = 0;
    int receipts = 0;
    int items = 0;
    FILE *file = fopen(SALES_FILE, "r");

    if (file == NULL)
    {
        printf("No sales yet.\n");
        return;
    }

    while (fscanf(file, SALE_FORMAT,
                  date, no, &counter, cashier, code, &qty, &price) == 7)
        if (strcmp(date, from) >= 0)
        {
            if (strcmp(no, last) != 0)
            {
                receipts++;
                strcpy(last, no);
            }
            items += qty;
            total += qty * price;
        }
    fclose(file);

    printf("\n--- %s (from %s) ---\n", title, from);
    printf("Transactions: %d\n", receipts);
    printf("Items sold: %d\n", items);
    printf("Total sales: RM %.2f\n", total);
}

void topProducts(void)
{
    struct Product list[MAX_PRODUCTS];
    int count = loadProducts(list);
    int sold[MAX_PRODUCTS] = {0};
    char date[11];
    char no[50];
    char cashier[20];
    char code[20];
    int counter;
    int qty;
    float price;
    int rank;
    int i;
    FILE *file = fopen(SALES_FILE, "r");

    if (file == NULL)
    {
        printf("No sales yet.\n");
        return;
    }

    while (fscanf(file, SALE_FORMAT,
                  date, no, &counter, cashier, code, &qty, &price) == 7)
    {
        int index = findProduct(list, count, code);
        if (index != -1)
            sold[index] += qty;
    }
    fclose(file);

    printf("\n%-20s %8s\n", "Product", "Qty sold");
    for (rank = 0; rank < count; rank++)
    {
        int best = 0;
        for (i = 1; i < count; i++)
            if (sold[i] > sold[best])
                best = i;
        if (sold[best] > 0)
        {
            printf("%-20s %8d\n", list[best].desc, sold[best]);
            sold[best] = 0;
        }
    }
}

void counterReport(void)
{
    char date[11], no[50], cashier[20], code[20], last[50] = "";
    int wanted = readInt("Counter number", 1, 99), counter, qty;
    float price, amount = 0;
    FILE *file = fopen(SALES_FILE, "r");

    if (file == NULL)
    {
        printf("No sales yet.\n");
        return;
    }

    while (fscanf(file, SALE_FORMAT,
                  date, no, &counter, cashier, code, &qty, &price) == 7)
        if (counter == wanted)
        {
            if (strcmp(no, last) != 0)
            {
                if (strlen(last) > 0)
                    printf("%s  RM %.2f\n", last, amount);
                strcpy(last, no);
                amount = 0;
            }
            amount += qty * price;
        }
    fclose(file);

    if (strlen(last) > 0)
        printf("%s  RM %.2f\n", last, amount);
    else
        printf("No transactions for this counter.\n");
}

void managerMenu(void)
{
    int choice;
    char from[11];

    do
    {
        printf("\n== STORE MANAGER ==\n");
        printf("1. Register Assistant Manager\n");
        printf("2. Weekly Report\n");
        printf("3. Monthly Report\n");
        printf("4. Highest-Selling Products\n");
        printf("0. Logout\n");

        choice = readInt("Choice", 0, 4);
        switch (choice)
        {
        case 1:
            registerStaff(ASSIST_FILE, 0);
            break;
        case 2:
            getDate(from, 6);
            summary("Weekly Report", from);
            break;
        case 3:
            getDate(from, 0);
            from[8] = '0';
            from[9] = '1';
            summary("Monthly Report", from);
            break;
        case 4:
            topProducts();
            break;
        default:
            printf("Logged out.\n");
            break;
        }
    } while (choice != 0);
}

void assistantMenu(void)
{
    int choice;
    char today[11];

    do
    {
        printf("\n== ASSISTANT MANAGER ==\n");
        printf("1. Register Cashier\n");
        printf("2. Daily Report\n");
        printf("3. Transactions by Counter\n");
        printf("0. Logout\n");

        choice = readInt("Choice", 0, 3);
        switch (choice)
        {
        case 1:
            registerStaff(CASHIER_FILE, 1);
            break;
        case 2:
            getDate(today, 0);
            summary("Daily Report", today);
            break;
        case 3:
            counterReport();
            break;
        default:
            printf("Logged out.\n");
            break;
        }
    } while (choice != 0);
}

void cashierMenu(struct Staff *user)
{
    int choice;
    do
    {
        printf("\n== CASHIER (Counter %d) ==\n", user->counter);
        choice = readInt("1=New checkout 0=Logout", 0, 1);
        if (choice == 1)
            checkout(user);
    } while (choice != 0);
}

int main(void)
{
    struct Staff user = {0};
    char id[20];
    char password[20];
    int role;
    FILE *test;

    test = fopen("receipts/test.tmp", "w");
    if (test == NULL)
    {
        printf("Create a folder named 'receipts' next to main.exe, then run again.\n");
        return 1;
    }
    fclose(test);
    remove("receipts/test.tmp");

    if (!initProducts())
        return 1;

    do
    {
        printf("\n===== FRUIT SALES SYSTEM =====\n");
        printf("1. Store Manager\n");
        printf("2. Assistant Manager\n");
        printf("3. Cashier\n");
        printf("0. Exit\n");
        role = readInt("Select role", 0, 3);

        if (role == 1)
        {
            readWord("Staff ID: ", id);
            readWord("Password: ", password);
            if (strcmp(id, MANAGER_ID) == 0 &&
                strcmp(password, MANAGER_PASS) == 0)
                managerMenu();
            else
                printf("Invalid ID or password.\n");
        }
        else if (role == 2)
        {
            if (login(ASSIST_FILE, &user))
                assistantMenu();
        }
        else if (role == 3)
        {
            if (login(CASHIER_FILE, &user))
                cashierMenu(&user);
        }
    } while (role != 0);

    return 0;
}
