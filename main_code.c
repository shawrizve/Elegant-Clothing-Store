#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

// Structure for clothing item
typedef struct {
    int id;
    char name[50];
    char category[30];
    float price;
    int quantity;
} ClothingItem;

ClothingItem store[MAX_ITEMS];
int itemCount = 0;

// Function prototypes
void addItem();
void displayItems();
void searchItem();
void updateItem();
void deleteItem();
void purchaseItem();

int main() {
    int choice;

    while (1) {
        printf("\n===== Elegant Clothing Store =====\n");
        printf("1. Add Item\n");
        printf("2. Display Items\n");
        printf("3. Search Item\n");
        printf("4. Update Item\n");
        printf("5. Delete Item\n");
        printf("6. Purchase Item\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addItem(); break;
            case 2: displayItems(); break;
            case 3: searchItem(); break;
            case 4: updateItem(); break;
            case 5: deleteItem(); break;
            case 6: purchaseItem(); break;
            case 7: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

// Add a new item
void addItem() {
    if (itemCount >= MAX_ITEMS) {
        printf("Store is full! Cannot add more items.\n");
        return;
    }
    ClothingItem newItem;
    printf("Enter item ID: ");
    scanf("%d", &newItem.id);
    printf("Enter item name: ");
    scanf(" %[^\n]", newItem.name);
    printf("Enter category: ");
    scanf(" %[^\n]", newItem.category);
    printf("Enter price: ");
    scanf("%f", &newItem.price);
    printf("Enter quantity: ");
    scanf("%d", &newItem.quantity);

    store[itemCount++] = newItem;
    printf("Item added successfully!\n");
}

// Display all items
void displayItems() {
    if (itemCount == 0) {
        printf("No items available in the store.\n");
        return;
    }
    printf("\n%-5s %-20s %-15s %-10s %-10s\n", "ID", "Name", "Category", "Price", "Quantity");
    for (int i = 0; i < itemCount; i++) {
        printf("%-5d %-20s %-15s %-10.2f %-10d\n",
               store[i].id, store[i].name, store[i].category,
               store[i].price, store[i].quantity);
    }
}

// Search for an item
void searchItem() {
    int id;
    printf("Enter item ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < itemCount; i++) {
        if (store[i].id == id) {
            printf("Item Found: %s | Category: %s | Price: %.2f | Quantity: %d\n",
                   store[i].name, store[i].category, store[i].price, store[i].quantity);
            return;
        }
    }
    printf("Item not found!\n");
}

// Update item
void updateItem() {
    int id;
    printf("Enter item ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < itemCount; i++) {
        if (store[i].id == id) {
            printf("Enter new name: ");
            scanf(" %[^\n]", store[i].name);
            printf("Enter new category: ");
            scanf(" %[^\n]", store[i].category);
            printf("Enter new price: ");
            scanf("%f", &store[i].price);
            printf("Enter new quantity: ");
            scanf("%d", &store[i].quantity);
            printf("Item updated successfully!\n");
            return;
        }
    }
    printf("Item not found!\n");
}

// Delete item
void deleteItem() {
    int id;
    printf("Enter item ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < itemCount; i++) {
        if (store[i].id == id) {
            for (int j = i; j < itemCount - 1; j++) {
                store[j] = store[j + 1];
            }
            itemCount--;
            printf("Item deleted successfully!\n");
            return;
        }
    }
    printf("Item not found!\n");
}

// Purchase item
void purchaseItem() {
    int id, qty;
    printf("Enter item ID to purchase: ");
    scanf("%d", &id);

    for (int i = 0; i < itemCount; i++) {
        if (store[i].id == id) {
            printf("Enter quantity to purchase: ");
            scanf("%d", &qty);
            if (qty > store[i].quantity) {
                printf("Not enough stock available!\n");
            } else {
                float total = qty * store[i].price;
                store[i].quantity -= qty;
                printf("Purchase successful! Total Bill: %.2f\n", total);
            }
            return;
        }
    }
    printf("Item not found!\n");
}
