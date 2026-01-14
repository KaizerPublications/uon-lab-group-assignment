/* ABSALOM MAGERO - SCS3/150471/2025 */
/* ASMAN MUSA     - SCS3/2500/2025   */
/* DENNIS KURIA   - SCS3/149580/2025 */
/* CLIVE KAMAU    - SCS3/150508/2025 */
/* FAIZA MOHAMED  - SCS3/150992/2025 */

/* github repo:
 * https://github.com/KaizerPublications/uon-lab-group-assignment.git */

#include <stdio.h>
#include <string.h>

void AddNewItems();
void SellItems();
void RestockItems();
void ViewItems();

typedef struct {
        char name[50];
        int quantity;
        float price;

} item;

item items;

int main() {
        int choice;

        printf("Welcome to the inventory management system!\n");
        do {
                printf("\nEnter choice\n");

                printf("1: Add new items\n");
                printf("2: Sell items\n");
                printf("3: Restock items\n");
                printf("4: View items\n");
                printf("5: Exit\n");

                scanf("%d", &choice);

                switch (choice) {
                case 1:
                        AddNewItems();
                        break;
                case 2:
                        SellItems();
                        break;
                case 3:
                        RestockItems();
                        break;
                case 4:
                        ViewItems();
                        break;
                case 5:
                        printf("Exit\n");
                        break;
                default:
                        printf("Invalid choice\n");
                }
        } while (choice != 5);

        return 0;
}

void AddNewItems() {

        printf("Enter item name\n");
        scanf(" %49[^\n]", items.name);
        printf("Enter item quantity\n");
        scanf("%d", &items.quantity);
        printf("Enter item price\n");
        scanf("%f", &items.price);

        FILE *files;
        files = fopen("stock.txt", "a");
        if (files == NULL) {
                printf("File could not be opened");
                return;
        }
        fprintf(files, "%s\t\t %d\t\t %.2f\n", items.name, items.quantity,
                items.price);
        fclose(files);
}

void SellItems() {
        char searchName[50];
        int sellQuantity;
        int found = 0;
        FILE *files;
        FILE *temp;
        files = fopen("stock.txt", "r");
        temp = fopen("temp.txt", "w");
        if (files == NULL || temp == NULL) {
                printf("Could not open file\n");
                return;
        }
        printf("Enter item to sell\n");
        scanf(" %49[^\n]", searchName);

        while (fscanf(files, "%s %d %f", items.name, &items.quantity,
                      &items.price) == 3) {
                if (strcmp(items.name, searchName) == 0) {
                        printf("Enter quantity to sell\n");
                        scanf("%d", &sellQuantity);

                        found = 1;

                        if (items.quantity >= sellQuantity) {
                                items.quantity -= sellQuantity;
                                printf("\nItem successfully sold\n");
                        } else {
                                printf("\nNot enough stock\n");
                        }
                }
                fprintf(temp, "%s\t\t %d\t\t %.2f\n", items.name,
                        items.quantity, items.price);
        }

        if (found != 1) {
                printf("\nItem not found\n");
        }

        fclose(files);
        fclose(temp);
        remove("stock.txt");
        rename("temp.txt", "stock.txt");
}

void RestockItems() {
        char searchName[50];
        int found = 0;
        int addQuantity;
        FILE *files;
        FILE *temp;
        files = fopen("stock.txt", "r");
        temp = fopen("temp.txt", "w");
        if (files == NULL || temp == NULL) {
                printf("Could not open file\n");
                return;
        }
        printf("Enter item to restock\n");
        scanf(" %49[^\n]", searchName);

        while (fscanf(files, "%s %d %f", items.name, &items.quantity,
                      &items.price) == 3) {
                if (strcmp(items.name, searchName) == 0) {
                        printf("Enter quantity to add\n");
                        scanf("%d", &addQuantity);

                        items.quantity += addQuantity;

                        printf("\nItem successfully restocked\n");
                        found = 1;
                }

                fprintf(temp, "%s\t\t %d\t\t %.2f\n", items.name,
                        items.quantity, items.price);
        }

        if (found != 1) {
                printf("\nItem not found\n\n");
        }

        fclose(files);
        fclose(temp);
        remove("stock.txt");
        rename("temp.txt", "stock.txt");
}

void ViewItems() {
        char lines[1000];

        FILE *files;
        files = fopen("stock.txt", "r");
        if (files == NULL) {

                printf("File could not be opened\n");
                return;
        }
        printf("\n-------CURRENT INVENTORY---------\n");
        printf("Name\t\tQuantity\tPrice\n");

        while (fgets(lines, sizeof(lines), files)) {
                printf("%s", lines);
        }

        printf("\n");
        fclose(files);
}
