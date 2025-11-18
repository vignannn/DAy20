#include <stdio.h>
#define MAX 20
int productID[MAX];
int quantity[MAX];
int price[MAX];
int count = 0;

void add_Product();
void search_Product();
void update_Quantity();
void rack_Report();
void calculate_Stock_Value();
void display_All_Products();

int main() {
    int choice;

    while (1) {
        printf("\n===== SMART WAREHOUSE ANALYTICS SYSTEM =====\n");
        printf("1. Add Product\n");
        printf("2. Search Product\n");
        printf("3. Update Quantity\n");
        printf("4. Generate Rack Report\n");
        printf("5. Calculate Stock Value\n");
        printf("6. Display All Products\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addProduct(); break;
            case 2: searchProduct(); break;
            case 3: updateQuantity(); break;
            case 4: rackReport(); break;
            case 5: calculateStockValue(); break;
            case 6: displayAllProducts(); break;
            case 7: printf("Exiting...\n"); return 0;
            default: printf("Invalid choice!\n");
        }
    }
}

void add_Product() {
    if (count >= MAX) {
        printf("Warehouse full! Cannot add more products.\n");
        return;
    }

    int id, qty, pr, duplicate = 0;
    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    // Check duplicate
    for (int i = 0; i < count; i++) {
        if (productID[i] == id) {
            duplicate = 1;
            break;
        }
    }

    if (duplicate) {
        printf("Error: Duplicate Product ID!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &qty);
    printf("Enter Price: ");
    scanf("%d", &pr);

    if (qty <= 0 || pr <= 0) {
        printf("Error: Quantity and Price must be positive!\n");
        return;
    }

    productID[count] = id;
    quantity[count] = qty;
    price[count] = pr;
    count++;

    printf("Product added successfully!\n");
}
void search_Product() {
    int id;
    printf("\nEnter Product ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (productID[i] == id) {
            printf("Product Found!\n");
            printf("ID: %d | Quantity: %d | Price: %d\n", productID[i], quantity[i], price[i]);
            return;
        }
    }
    printf("Not Found.\n");
}

void update_Quantity() {
    int id, ch, amt;
    printf("\nEnter Product ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (productID[i] == id) {
            printf("1. Increase Stock\n");
            printf("2. Decrease Stock\n");
            printf("Enter choice: ");
            scanf("%d", &ch);
            printf("Enter amount: ");
            scanf("%d", &amt);

            if (ch == 1) {
                quantity[i] += amt;
                printf("Stock Updated.\n");
            } else if (ch == 2) {
                if (quantity[i] - amt < 0) {
                    printf("Error! Quantity cannot be negative.\n");
                } else {
                    quantity[i] -= amt;
                    printf("Stock Updated.\n");
                }
            } else {
                printf("Invalid option!\n");
            }
            return;
        }
    }
    printf("Product ID not found!\n");
}

void rack_Report() {
    int rack[3][3];
    int max, min, total = 0, maxR = 0, maxC = 0, minR = 0, minC = 0;

    printf("\nEnter 3x3 Rack Matrix:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            scanf("%d", &rack[i][j]);
        }
    }

    max = rack[0][0];
    min = rack[0][0];

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (rack[i][j] > max) {
                max = rack[i][j];
                maxR = i;
                maxC = j;
            }
            if (rack[i][j] < min) {
                min = rack[i][j];
                minR = i;
                minC = j;
            }
            total += rack[i][j];
        }
    }

    printf("\n=== Rack Report ===\n");
    printf("Maximum stock: %d at (%d,%d)\n", max, maxR, maxC);
    printf("Minimum stock: %d at (%d,%d)\n", min, minR, minC);
    printf("Total stock in racks: %d\n", total);
}

void calculate_Stock_Value() {
    if (count == 0) {
        printf("No products available!\n");
        return;
    }

    int maxVal = -1, minVal = 999999, total = 0;
    int maxID = -1, minID = -1;

    printf("\nID   Quantity  Price  StockValue\n");
    for (int i = 0; i < count; i++) {
        int value = quantity[i] * price[i];
        printf("%d   %d        %d      %d\n", productID[i], quantity[i], price[i], value);

        if (value > maxVal) {
            maxVal = value;
            maxID = productID[i];
        }
        if (value < minVal) {
            minVal = value;
            minID = productID[i];
        }

        total += value;
    }

    printf("\nHighest Stock Value: %d (Product ID: %d)\n", maxVal, maxID);
    printf("Lowest Stock Value: %d (Product ID: %d)\n", minVal, minID);
    printf("Total Warehouse Value: %d\n", total);
}

void display_All_Products() {
    if (count == 0) {
        printf("No products available!\n");
        return;
    }

    printf("\nID   Quantity  Price\n");
    for (int i = 0; i < count; i++) {
        printf("%d   %d        %d\n", productID[i], quantity[i], price[i]);
    }
}
