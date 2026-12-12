
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[100];
    float price;
    int copies;
};

// Function declarations
struct Book *allocateBooks(int n);
void inputBooks(struct Book *books, int n);
void displayBooks(struct Book *books, int n);
float calculateTotalValue(struct Book *books, int n);
int findMostExpensive(struct Book *books, int n);
float calculateMedianPrice(struct Book *books, int n);
float calculateReorderCost(struct Book *books, int n, int *reorderCount);

struct Book *allocateBooks(int n) {
    struct Book *books;

    books = malloc(n * sizeof(struct Book));

    return books;
}

void inputBooks(struct Book *books, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nEnter details of Book #%d\n", i + 1);

        printf("Enter Book ID: ");
        scanf("%d", &books[i].id);

        getchar();

        printf("Enter Book Title: ");
        fgets(books[i].title, sizeof(books[i].title), stdin);
        books[i].title[strcspn(books[i].title, "\n")] = '\0';

        printf("Enter Book Price: ");
        scanf("%f", &books[i].price);

        printf("Enter copies in stock: ");
        scanf("%d", &books[i].copies);
    }
}

void displayBooks(struct Book *books, int n) {
    printf("\n--------------- BOOK INVENTORY ---------------\n");

    printf("%-10s %-30s %-15s %-10s\n",
           "ID", "TITLE", "PRICE", "QUANTITY");

    for (int i = 0; i < n; i++) {
        printf("%-10d %-30s %-15.2f %-10d\n",
               books[i].id,
               books[i].title,
               books[i].price,
               books[i].copies);
    }
}

float calculateTotalValue(struct Book *books, int n) {
    float total = 0;

    for (int i = 0; i < n; i++) {
        total += books[i].price * books[i].copies;
    }

    return total;
}

int findMostExpensive(struct Book *books, int n) {
    int highest = 0;

    for (int i = 1; i < n; i++) {
        if (books[i].price > books[highest].price) {
            highest = i;
        }
    }

    return highest;
}

float calculateMedianPrice(struct Book *books, int n) {
    float *prices = malloc(n * sizeof(float));

    if (prices == NULL) {
        printf("Memory allocation failed for median!\n");
        return -1;
    }

    // Copy prices
    for (int i = 0; i < n; i++) {
        prices[i] = books[i].price;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (prices[j] > prices[j + 1]) {
                float temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }
        }
    }

    float median;

    if (n % 2 == 1) {
        median = prices[n / 2];
    } else {
        median = (prices[n / 2 - 1] + prices[n / 2]) / 2.0;
    }

    free(prices);

    return median;
}


float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
    float totalCost = 0;

    *reorderCount = 0;

    printf("\n--------------- REORDER REPORT ---------------\n");

    for (int i = 0; i < n; i++) {
        if (books[i].copies < 5) {
            int required = 10 - books[i].copies;

            float cost = required * books[i].price * 0.8;

            (*reorderCount)++;

            totalCost += cost;

            printf("\nBook: %s\n", books[i].title);
            printf("Copies to order: %d\n", required);
            printf("Order cost: Rs. %.2f\n", cost);
        }
    }

    if (*reorderCount == 0) {
        printf("No books need to be reordered.\n");
    }

    return totalCost;
}

int main() {
    int n;
    int reorderCount;

    // Input number of books
    do {
        printf("Enter number of books: ");
        scanf("%d", &n);

        if (n <= 0) {
            printf("Invalid input! Enter a number greater than zero.\n");
        }

    } while (n <= 0);
    struct Book *books = allocateBooks(n);

    if (books == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    inputBooks(books, n);
    displayBooks(books, n);
    float totalValue = calculateTotalValue(books, n);
    int expensiveIndex = findMostExpensive(books, n);
    float median = calculateMedianPrice(books, n);
    printf("\n--------------- INVENTORY ANALYSIS ---------------\n");
    printf("Total Inventory Value: Rs. %.2f\n", totalValue);
    printf("Most Expensive Book: %s\n", books[expensiveIndex].title);
    printf("Price: Rs. %.2f\n", books[expensiveIndex].price);
    if (median != -1) {
        printf("Median Price: Rs. %.2f\n", median);
    }

    float reorderCost = calculateReorderCost(books, n, &reorderCount);
    printf("\nNumber of books to reorder: %d\n", reorderCount);
    printf("Total Reorder Cost: Rs. %.2f\n", reorderCost);
    free(books);
    return 0;
}
