#include<stdio.h>
#include<string.h>
#include<stdlib.h>

// Constants
#define MAX_ITEMS 100                // Maximum number of inventory items
#define FILENAME "inventory.txt"     // File to store inventory data
#define MAX_NAME 100
#define MAX_ID 20
#define CATEGORY_COUNT 100
#define MAX_TRANSACTIONS 1000

// Structure to represent each stock item
typedef struct {
    int product_id;    // Unique ID for the product
    int quantity;      // Quantity in stock
    int threshold;     // Threshold to trigger low stock alert
} StockItem;

struct Product {
    int id;
    char name[MAX_NAME];
    float price;
    int quantity;
    char category_id[MAX_ID];
    char supplier_id[MAX_ID];
    struct Product *next;
};

struct CategorySupplier {
    char category_id[MAX_ID];
    char category_name[MAX_NAME];
    char supplier_id[MAX_ID];
};

//Structures
typedef struct 
{
    char userID[30];
    char username[30];
    char password[30];
    char role[10];  // admin or staff
} User;

typedef struct 
{
    char transactionID[30];
    char userID[30];
    char item[50];
    int quantity;
    float price;
    float total;
    char status[20]; // pending or completed
    char date[15];   // YYYY-MM-DD
} Transaction;

typedef struct 
{
    char productID[30];
    char productname[50];
    char supplierID[30];
    char categoryID[30];
    float price;
    int quantity;
} Product;

// Global inventory array and count
StockItem inventory[MAX_ITEMS];
int itemCount = 0;

//Globals
char currentUserID[30];
char currentRole[10];
int transactionCounter = 1000;

// Menus
void showMainMenu();                         // Main system menu
void role1_CoreSystemandProductManagement(); // Role 1
void role2_InventoryManagement();            // Role 2 
void role3_CategorySupplier();               // Role 3
void role4_UserTransaction();                // Role 4

// Product Functions (Role 1)
void addProduct(struct Product **head);
void updateProduct(struct Product *head);
void deleteProduct(struct Product **head);
void viewProducts(struct Product *head);
void saveToFile(struct Product *head);
void loadFromFile(struct Product **head);
struct Product *createProduct(int id, char name[], float price, int quantity, char category_id[], char supplier_id[]);
struct Product *findProductById(struct Product *head, int id);
void freeList(struct Product *head);
int loadCategorySupplier(struct CategorySupplier list[]);
void createDefaultCategoryFileIfNotExist();
int generateNextProductID(struct Product *head);


// Inventory Functions (Role 2)
void loadInventory();                        // Load from inventory.txt
void saveInventory();                        // Save to inventory.txt
void addStockItem();                         // Add new item
void updateStockLevel();                     // Update existing stock
void removeStockItem();                      // Delete item
void viewInventory();                        // View all stock items
void checkLowStock();                        // Show items below threshold
void generateReport();                       // Show total count
int findItemById(int id);                    // Find index by ID

//Catogory & Supplier Function (Role 3)
void addCategoryandSupplier();               // Add New Category and Supplier
void updateCategoryandSupplier();            // Update existing report
void deleteCategoryandSupplier();            // Delete a catogory
void viewCategoryandSupplierDetails();       // View all category and supplier details
void printLine(int length);                            // Print "-" for 100 times 
int category_supplier_main();                // Role 3 main menu function

//
int login();
void addUser();
void updateUser();
void deleteUser();
void viewUsers();
void addTransaction();
void deleteTransaction();
void updateTransactionStatus();
void swap(Transaction *a, Transaction*b);
void viewTransactionHistory();
void adminMenu();
void staffMenu();
int isPending(const char *status);
int userTransactionmain();


// === Main Program Entry Point ===
int main() {
    showMainMenu(); // Start the program by showing the main menu
    return 0;
}

// === MAIN MENU FUNCTION ===
void showMainMenu() {
    int choice;

    while (1) {
        // Display main menu
        printf("\n============================================\n");
        printf(" Welcome to Kimino Retail Store Management System\n");
        printf("============================================\n");
        printf("1. Core System and Product Management\n");
        printf("2. Inventory and Stock Management\n");
        printf("3. Category and Supplier Management\n");
        printf("4. User and Transaction Management\n");
        printf("5. Exit\n");
        printf("--------------------------------------------\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);
        while (getchar() != '\n'); // Clear input buffer

        // Handle role selection
        switch (choice) {
            case 1: role1_CoreSystemandProductManagement(); break;
            case 2: role2_InventoryManagement(); break;
            case 3: role3_CategorySupplier(); break;
            case 4: role4_UserTransaction(); break;
            case 5:
                printf("Exiting system... Thank you for using Kimino!\n");
                return; // Exit program
            default:
                printf("Invalid choice. Please select a valid option (1-5).\n");
        }
    }
}

// === ROLE 1: Core System and Product Management 
void role1_CoreSystemandProductManagement() {
    struct Product *productHead = NULL;
    loadFromFile(&productHead);
    int choice;
    do {
         printf("\n--- Product Management Menu ---\n");
        printf("1. Add Product\n2. View Products\n3. Update Product\n4. Delete Product\n5. Save & Return\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addProduct(&productHead); break;
            case 2: viewProducts(productHead); break;
            case 3: updateProduct(productHead); break;
            case 4: deleteProduct(&productHead); break;
            case 5: saveToFile(productHead); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    freeList(productHead);
}

int generateNextProductID(struct Product *head) {
    int maxID = 100;
    while (head != NULL) {
        if (head->id > maxID) {
            maxID = head->id;
        }
        head = head->next;
    }
    return maxID + 1;
}

void createDefaultCategoryFileIfNotExist() {
    FILE *fp = fopen("category&supplier.txt", "r");
    if (fp) {
        fclose(fp);
        return;
    }
    fp = fopen("category&supplier.txt", "w");
    if (!fp) {
        printf("Failed to create category&supplier.txt\n");
        return;
    }
    fclose(fp);
}

int loadCategorySupplier(struct CategorySupplier list[]) {
    FILE *fp = fopen("category&supplier.txt", "r");
    if (!fp) {
        printf("Cannot open category&supplier.txt\n");
        return 0;
    }

    char line[256];
    int i = 0;
    while (fgets(line, sizeof(line), fp) && i < CATEGORY_COUNT) {
        char *token = strtok(line, ",");
        if (!token) continue;
        strcpy(list[i].category_id, token);

        token = strtok(NULL, ",");
        if (!token) continue;
        strcpy(list[i].category_name, token);

        token = strtok(NULL, ",");
        if (!token) continue;
        strcpy(list[i].supplier_id, token);

        i++;
    }
    fclose(fp);
    return i;
}

struct Product *createProduct(int id, char name[], float price, int quantity, char category_id[], char supplier_id[]) {
    struct Product *newProduct = (struct Product *)malloc(sizeof(struct Product));
    newProduct->id = id;
    strcpy(newProduct->name, name);
    newProduct->price = price;
    newProduct->quantity = quantity;
    strcpy(newProduct->category_id, category_id);
    strcpy(newProduct->supplier_id, supplier_id);
    newProduct->next = NULL;
    return newProduct;
}

void addProduct(struct Product **head) {
    struct CategorySupplier categories[CATEGORY_COUNT];
    int categoryCount = loadCategorySupplier(categories);
    if (categoryCount == 0) {
        printf("No categories available. Please add categories first.\n");
        return;
    }
    
    printf("\n--------------------\n"); 
    printf("Select category:\n");
    for (int i = 0; i < categoryCount; i++) {
        printf("%d. %s\n", i + 1, categories[i].category_name);
    }

    int catChoice;
    printf("Enter choice (1-%d): ", categoryCount);
    scanf("%d", &catChoice);

    if (catChoice < 1 || catChoice > categoryCount) {
        printf("Invalid choice.\n");
        return;
    }

    struct CategorySupplier selected = categories[catChoice - 1];

    int id = generateNextProductID(*head);
    int quantity;
    float price;
    char name[MAX_NAME];

    getchar();
    printf("Enter product name: ");
    fgets(name, MAX_NAME, stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter product price: ");
    scanf("%f", &price);
    if (price < 0) {
        printf("Price cannot be negative.\n");
        return;
    }

    printf("Enter product quantity: ");
    scanf("%d", &quantity);
    if (quantity < 0) {
        printf("Quantity cannot be negative.\n");
        return;
    }

    struct Product *newProduct = createProduct(id, name, price, quantity, selected.category_id, selected.supplier_id);
    newProduct->next = *head;
    *head = newProduct;

    printf("Product added: ID %d, Name: %s, Price: %.2f, Qty: %d\n", id, name, price, quantity);
    printf("Category ID: %s, Supplier ID: %s\n", selected.category_id, selected.supplier_id);
}


void viewProducts(struct Product *head) {
    if (head == NULL) {
        printf("No products to display.\n");
        return;
    }
    printf("\n--- Product List ---\n");
    struct Product *current = head;
    while (current != NULL) {
        printf("ID: %d | Name: %s | Price: %.2f | Quantity: %d | Category ID: %s | Supplier ID: %s\n",
               current->id, current->name, current->price, current->quantity,
               current->category_id, current->supplier_id);
        current = current->next;
    }
}

void updateProduct(struct Product *head) {
    int id;
    printf("Enter product ID to update: ");
    scanf("%d", &id);
    struct Product *prod = findProductById(head, id);
    if (prod == NULL) {
        printf("Product not found.\n");
        return;
    }
    getchar();
    printf("Enter new name: ");
    fgets(prod->name, MAX_NAME, stdin);
    prod->name[strcspn(prod->name, "\n")] = 0;
    printf("Enter new price: ");
    scanf("%f", &prod->price);
    printf("Enter new quantity: ");
    scanf("%d", &prod->quantity);
    printf("Product updated (category & supplier remain unchanged).\n");
}

void deleteProduct(struct Product **head) {
    int id;
    printf("Enter product ID to delete: ");
    scanf("%d", &id);
    struct Product *current = *head;
    struct Product *prev = NULL;
    while (current != NULL && current->id != id) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        printf("Product not found.\n");
        return;
    }
    if (prev == NULL) {
        *head = current->next;
    } else {
        prev->next = current->next;
    }
    free(current);
    printf("Product deleted.\n");
}

void saveToFile(struct Product *head) {
    FILE *fp = fopen("products.txt", "w");
    if (!fp) {
        printf("File could not be opened.\n");
        return;
    }
    struct Product *current = head;
    while (current != NULL) {
        fprintf(fp, "%d %s %s %s %.2f %d\n",
                current->id,
                current->name,
                current->supplier_id,
                current->category_id,
                current->price,
                current->quantity);
        current = current->next;
    }
    fclose(fp);
    printf("Data saved to products.txt.\n");
}

void loadFromFile(struct Product **head) {
    FILE *fp = fopen("products.txt", "r");
    if (!fp) return;
    char line[200];
    while (fgets(line, sizeof(line), fp)) {
        int id, quantity;
        float price;
        char name[MAX_NAME], supplier_id[MAX_ID], category_id[MAX_ID];
        int count = sscanf(line, "%d %s %s %s %f %d",
                           &id, name, supplier_id, category_id, &price, &quantity);
        if (count != 6) continue;
        struct Product *newProduct = createProduct(id, name, price, quantity, category_id, supplier_id);
        newProduct->next = *head;
        *head = newProduct;
    }
    fclose(fp);
}

struct Product *findProductById(struct Product *head, int id) {
    while (head != NULL) {
        if (head->id == id) return head;
        head = head->next;
    }
    return NULL;
}

void freeList(struct Product *head) {
    while (head != NULL) {
        struct Product *temp = head;
        head = head->next;
        free(temp);
    }
}


// === ROLE 2: Inventory and Stock Management ===
void role2_InventoryManagement() {
    loadInventory(); // Load inventory from file

    int choice;
    while (1) {
        // Inventory menu
        printf("\n--- Inventory and Stock Management ---\n");
        printf("1. Add Stock Item\n");
        printf("2. Update Stock Level\n");
        printf("3. Remove Stock Item\n");
        printf("4. View Inventory\n");
        printf("5. Low Stock Alerts\n");
        printf("6. Generate Report\n");
        printf("0. Return to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n'); // Clear buffer

        // Execute user choice
        switch (choice) {
            case 1: addStockItem(); break;
            case 2: updateStockLevel(); break;
            case 3: removeStockItem(); break;
            case 4: viewInventory(); break;
            case 5: checkLowStock(); break;
            case 6: generateReport(); break;
            case 0:
                saveInventory(); // Save before leaving
                printf("Returning to main menu...\n");
                return;
            default:
                printf("Invalid option.\n");
        }
    }
}


// === ROLE 3: Category and Supplier ===
void role3_CategorySupplier() { 
    category_supplier_main();
}
    int category_supplier_main(){
        int select;

    do{
        printf("\n---Category & Supplier Management---\n");
        printf("1. Add Category and Supplier\n");
        printf("2. Update Category And Supplier\n");
        printf("3. Delete Category And Supplier\n");
        printf("4. View All Category and Supplier Details\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d",&select);
        while (getchar() != '\n');

        switch (select) {
            case 1:
                addCategoryandSupplier();
                break;
            case 2:
                updateCategoryandSupplier();
                break;
            case 3:
                deleteCategoryandSupplier();
                break;
            case 4:
                viewCategoryandSupplierDetails();
                break;
            case 0:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }

    }while (select != 0);

    return 0;

}

int isDuplicateID(const char* filename, const char* categoryID, const char* supplierID) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return 0; 
    char line[300];
    while (fgets(line, sizeof(line), fp)) {
        char existingCatID[20], existingCatName[50], existingSuppID[20];
        sscanf(line, "%[^,],%[^,],%[^,]", existingCatID, existingCatName, existingSuppID);

        if ((categoryID && strcmp(existingCatID, categoryID) == 0) ||
            (supplierID && strcmp(existingSuppID, supplierID) == 0)) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

typedef struct {
    char supplier_id[20];
    char supplier_name[50];
    char supplier_company[100];
    char supplier_phone[20];
    char supplier_address[100];
    char categoryID[20];
    char categoryName[50];
} CategorySupplier;

void addCategoryandSupplier() {
    FILE *fp = fopen("category&supplier.txt", "a");
    if (!fp) {
        printf("Error opening category&supplier.txt.\n");
        return;
    }

    CategorySupplier cs;

    printf("\n==== Add New Category And Supplier ====\n");

    while(1){
    printf("Enter New Category ID: ");
    fgets(cs.categoryID, sizeof(cs.categoryID), stdin);
    cs.categoryID[strcspn(cs.categoryID, "\n")] = '\0';

    if(isDuplicateID("category&supplier.txt",cs.categoryID,NULL)) {
        printf("! This Category ID '%s' already exists. Please enter different IDs.\n\n",cs.categoryID);
    } else {
        break;
    }
}

    printf("Enter New Category Name: ");
    fgets(cs.categoryName, sizeof(cs.categoryName), stdin);
    cs.categoryName[strcspn(cs.categoryName, "\n")] = '\0';

        while(1){
    printf("Enter New Supplier ID: ");
    fgets(cs.supplier_id, sizeof(cs.supplier_id), stdin);
    cs.supplier_id[strcspn(cs.supplier_id, "\n")] = '\0';

    if (isDuplicateID("category&supplier.txt", NULL, cs.supplier_id)) {
        printf("!This Supplier ID '%s' already exists. Please enter different IDs.\n\n",cs.supplier_id);
    } else {
        break;
    }
}

    printf("Enter Supplier Name: ");
    fgets(cs.supplier_name, sizeof(cs.supplier_name), stdin);
    cs.supplier_name[strcspn(cs.supplier_name, "\n")] = '\0';

    printf("Enter Supplier Company: ");
    fgets(cs.supplier_company, sizeof(cs.supplier_company), stdin);
    cs.supplier_company[strcspn(cs.supplier_company, "\n")] = '\0';

    printf("Enter Supplier Contact Number: ");
    fgets(cs.supplier_phone, sizeof(cs.supplier_phone), stdin);
    cs.supplier_phone[strcspn(cs.supplier_phone, "\n")] = '\0';

    printf("Enter Supplier Address: ");
    fgets(cs.supplier_address, sizeof(cs.supplier_address), stdin);
    cs.supplier_address[strcspn(cs.supplier_address, "\n")] = '\0';

    fprintf(fp, "%s,%s,%s,%s,%s,%s,%s\n",
        cs.categoryID, cs.categoryName, cs.supplier_id, cs.supplier_name,
        cs.supplier_company, cs.supplier_phone, cs.supplier_address);

    fclose(fp);
    printf("New category and supplier added successfully.\n");
}

void updateCategoryandSupplier(){
    viewCategoryandSupplierDetails();

    char categoryID[20];
    char line[300];
    int found = 0;

    FILE *fp = fopen("category&supplier.txt","r");
    FILE *temp = fopen("temp.txt","w");

    if(!fp || !temp){
        printf("Error opening file.\n");
        return;
    }
    printf("\n==== Update Category And Supplier Details ====\n");
    printf("Enter Category ID to update: ");
    fgets(categoryID, sizeof(categoryID), stdin);
    categoryID[strcspn(categoryID, "\n")] = '\0';

    while (fgets(line, sizeof(line), fp)) {
        char id[20], catName[50], suppID[20], suppName[50], suppCompany[100], suppPhone[20], suppAddress[100];
        sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
               id, catName, suppID, suppName, suppCompany, suppPhone, suppAddress);
        if (strcmp(id, categoryID) == 0) {
            found = 1;
            int updateoption;
            do{
                printf("1. Category Name\n");
                printf("2. Supplier ID\n");
                printf("3. Supplier Name\n");
                printf("4. Supplier Company\n");
                printf("5. Supplier Phone\n");
                printf("6. Supplier Address\n");
                printf("0. Finish Update\n");
                printf("Please choose a detail to update: ");
                scanf("%d",&updateoption);
                getchar();

                switch (updateoption) {
                    case 1:
                        printf("Enter new Category Name: ");
                        fgets(catName, sizeof(catName), stdin);
                        catName[strcspn(catName, "\n")] = '\0';
                        break;
                    case 2:
                        printf("Enter new Supplier ID: ");
                        fgets(suppID, sizeof(suppID), stdin);
                        suppID[strcspn(suppID, "\n")] = '\0';
                        break;
                    case 3:
                        printf("Enter New Supplier Name: ");
                        fgets(suppName, sizeof(suppName), stdin);
                        suppName[strcspn(suppName, "\n")] = '\0';
                        break;
                    case 4:
                        printf("Enter New Supplier Company: ");
                        fgets(suppCompany, sizeof(suppCompany), stdin);
                        suppCompany[strcspn(suppCompany, "\n")] = '\0';
                        break;
                    case 5:
                        printf("Enter New Supplier Contact Number: ");
                        fgets(suppPhone, sizeof(suppPhone), stdin);
                        suppPhone[strcspn(suppPhone, "\n")] = '\0';
                        break;
                    case 6:
                        printf("Enter New Supplier Address: ");
                        fgets(suppAddress, sizeof(suppAddress), stdin);
                        suppAddress[strcspn(suppAddress, "\n")] = '\0';
                        break;
                    case 0:
                        break;
                    default:
                        printf("Invalid choice. Please try again.\n");
                }
            } while (updateoption != 0);

            fprintf(temp, "%s,%s,%s,%s,%s,%s,%s\n",
                    id, catName, suppID, suppName, suppCompany, suppPhone, suppAddress);
        } else {
            fprintf(temp, "%s", line);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("category&supplier.txt");
        rename("temp.txt", "category&supplier.txt");
        printf("Record updated successfully.\n");
    } else {
        remove("temp.txt");
        printf("Category ID not found.\n");
    }
}

void deleteCategoryandSupplier(){
    viewCategoryandSupplierDetails();

    char categoryID[20];
    char line[300];
    int found = 0;

    FILE *fp = fopen("category&supplier.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!fp || !temp) {
        printf("Error opening file.\n");
        return;
    }

    printf("\n==== Delete Category And Supplier ====\n");
    printf("Enter Category ID to delete: ");
    fgets(categoryID, sizeof(categoryID), stdin);
    categoryID[strcspn(categoryID, "\n")] = '\0';

    while (fgets(line, sizeof(line), fp)) {
        char id[20];
        sscanf(line, "%[^,]", id);

        if (strcmp(id, categoryID) != 0) {
            fputs(line, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("category&supplier.txt");
        rename("temp.txt", "category&supplier.txt");
        printf("Record with Category ID '%s' deleted successfully.\n", categoryID);
    } else {
        remove("temp.txt");
        printf("Category ID '%s' not found.\n", categoryID);
    }
}

void printLine(int length){
    for (int i = 0; i < length; i++){
        printf("-");
    }
    printf("\n");
}

void viewCategoryandSupplierDetails(){
    FILE*fp = fopen("category&supplier.txt","r");

    if(!fp){
        printf("Error opening category&supplier.txt.\n");
        return;
    }

    char line[300];
    int row = 1;
    printf("\n============================== CATEGORY & SUPPLIER LIST==================================\n");
    printf("%-4s | %-8s | %-15s | %-8s | %-20s | %-30s | %-15s | %-40s\n",
           "No. " , "CatID", "Cat Name", "SuppID", "Supp Name", "Supp Company", "Supp Phone", "Supp Address");
    printLine(160);

    while (fgets(line, sizeof(line), fp)) {
        char catID[20], catName[50], suppID[20], suppName[50], suppCompany[100], suppPhone[20], suppAddress[100];
        sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
               catID, catName, suppID, suppName, suppCompany, suppPhone, suppAddress);
            
        printf("%-4d | %-8s | %-15s | %-8s | %-20s | %-30s | %-15s | %-40s\n",
               row++, catID, catName, suppID, suppName, suppCompany, suppPhone, suppAddress);
    }

    fclose(fp);
}


    int login() {
        char username[30], password[30];
        User u;
        FILE *file = fopen("users.txt", "r");
    
        if (!file) 
        {
            printf("Error: Cannot open users.txt. Exiting...\n");
            return 0;
        }
    
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);
    
        // Scan through file for matching credentials
        while (fscanf(file, "%s %s %s %s", u.userID, u.username, u.password, u.role) == 4) 
        {
            if (strcmp(username, u.username) == 0 && strcmp(password, u.password) == 0) 
            {
                strcpy(currentUserID, u.userID);
                strcpy(currentRole, u.role);
                fclose(file);
                return 1;
            }
        }
    
        fclose(file);
        printf("Invalid username or password.\n");
        return 0;
    }
    
    // User Management (add new user to users.txt)
    void addUser() 
    {
        User u;
        printf("Role (admin/staff): ");
        scanf("%s", u.role);
    
        int maxID = 0;
        char prefix = (strcmp(u.role, "admin") == 0) ? 'A' : 'S'; //will based on the role and create an ID. 
       
        // Find the highest user ID to generate next one   
        FILE *file = fopen("users.txt", "r");
        if (file) 
        {
            User temp;
            while (fscanf(file, "%s %s %s %s", temp.userID, temp.username, temp.password, temp.role) == 4) 
            {
                if (temp.userID[0] == prefix) 
                {
                    int idNum = atoi(temp.userID + 1);
                    if (idNum > maxID) maxID = idNum;
                }
            }
            fclose(file);
        }
        sprintf(u.userID, "%c%d", prefix, maxID + 1); //create a new ID
    
        printf("Username: ");
        scanf("%s", u.username);
        printf("Password: ");
        scanf("%s", u.password);
    
        file = fopen("users.txt", "a");
        if (!file) 
        {
            printf("Error writing to users.txt\n");
            return;
        }
    
        // Append new user to file
        fprintf(file, "%s %s %s %s\n", u.userID, u.username, u.password, u.role);
        fclose(file);
        printf("User added successfully with ID: %s\n", u.userID);
    }
    
    //Update user information
    void updateUser() 
    {
        char id[30];
        int found = 0;
        User u;
    
        printf("Enter User ID to update: ");
        scanf("%s", id);
    
        FILE *file = fopen("users.txt", "r");
        if (!file) 
        {
            printf("Error: Cannot open users.txt\n");
            return;
        }
        FILE *temp = fopen("temp.txt", "w");
    
        while (fscanf(file, "%s %s %s %s", u.userID, u.username, u.password, u.role) == 4) 
        {
            if (strcmp(u.userID, id) == 0) 
            {
                found = 1;
                printf("New Username: ");
                scanf("%s", u.username);
                printf("New Password: ");
                scanf("%s", u.password);
                printf("New Role: ");
                scanf("%s", u.role);
            }
            fprintf(temp, "%s %s %s %s\n", u.userID, u.username, u.password, u.role);
        }
    
        fclose(file);
        fclose(temp);
        remove("users.txt");
        rename("temp.txt", "users.txt");
        printf(found ? "User updated.\n" : "User not found.\n");
    }
    
    //Delete user from the users.txt
    void deleteUser() 
    {
        char id[30];
        int found = 0;
        User u;
    
        printf("Enter User ID to delete: ");
        scanf("%s", id);
    
        FILE *file = fopen("users.txt", "r");
        if (!file) 
        {
            printf("Error: Cannot open users.txt\n");
            return;
        }
        FILE *temp = fopen("temp.txt", "w");
    
        while (fscanf(file, "%s %s %s %s", u.userID, u.username, u.password, u.role) == 4) 
        {
            if (strcmp(u.userID, id) != 0) 
            {
                fprintf(temp, "%s %s %s %s\n", u.userID, u.username, u.password, u.role);
            } else 
            {
                found = 1;
            }
        }
    
        fclose(file);
        fclose(temp);
        remove("users.txt");
        rename("temp.txt", "users.txt");
        printf(found ? "User deleted.\n" : "User not found.\n");
    }
    
    //View all user details. Only admin can view it.
    void viewUsers() 
    {
        FILE *file = fopen("users.txt", "r");
        if (!file) 
        {
            printf("No users found.\n");
            return;
        }
    
        User u;
        printf("\n==================User Lists==================\n");
        printf("%-10s %-20s %-10s\n", "UserID", "Username", "Role");
        printf("----------------------------------------------\n");
    
        while (fscanf(file, "%s %s %s %s", u.userID, u.username, u.password, u.role) == 4) 
        {
            printf("%-10s %-20s %-10s\n", u.userID, u.username, u.role);
        }
    
        fclose(file);
    }
    
    // Transaction Management
    //Add transaction into the transactions.txt
    void addTransaction() 
    {
        Transaction t;
        Product p;
        char productName[50];
        int productFound = 0;
    
        //Scan transactions.txt to find the latest transaction ID
        FILE *scan = fopen("transactions.txt", "r");
        Transaction temp;
        int maxID = 1000;  // Default start
    
        if (scan) 
        { // Read each transaction and extract the highest ID number
            while (fscanf(scan, "%s %s %s %d %f %f %s %s",
                          temp.transactionID, temp.userID, temp.item,
                          &temp.quantity, &temp.price, &temp.total,
                          temp.status, temp.date) == 8) 
            {
                int idNum = atoi(temp.transactionID); //convert string to int
                if (idNum > maxID) maxID = idNum; //track the highest ID
            }
            fclose(scan);
        }
    
        //Generate the new transactionID
        transactionCounter = maxID;
        sprintf(t.transactionID, "%d", ++transactionCounter);
        strcpy(t.userID, currentUserID);
    
        //Ask for product name
        printf("Enter Product Name: "); 
        scanf("%s", productName);
    
        // Search for product details
        FILE *pf = fopen("products.txt", "r");
        if (!pf) 
        {
            printf("Error: Unable to open products.txt\n");
            return;
        }
    
        while (fscanf(pf, "%s %s %s %s %f %d",
                      p.productID, p.productname, p.supplierID, p.categoryID,
                      &p.price, &p.quantity) == 6) 
        {
            if (strcasecmp(p.productname, productName) == 0) 
            {
                productFound = 1;
                strcpy(t.item, p.productname); //copy product name to transaction
                t.price = p.price;
                break;
            }
        }
        fclose(pf);
    
        if (!productFound) 
        {
            printf("Error: Product not found.\n");
            return;
        }
    
        //Get remaining transaction details
        printf("Quantity: "); 
        scanf("%d", &t.quantity);
        printf("Status (Pending/Complete): "); 
        scanf("%s", t.status);
        printf("Date (YYYY-MM-DD): "); 
        scanf("%s", t.date);
    
        t.total = t.quantity * t.price;
    
        // Append to transactions.txt
        FILE *tf = fopen("transactions.txt", "a");
        if (!tf) 
        {
            printf("Error: Unable to open transactions.txt\n");
            return;
        }
    
        fprintf(tf, "%s %s %s %d %.2f %.2f %s %s\n",
                t.transactionID, t.userID, t.item,
                t.quantity, t.price, t.total, t.status, t.date);
    
        fclose(tf);
    
        printf("Transaction added successfully with ID: %s\n", t.transactionID);
    }
    
    //Delete transaction from the transactions.txt
    void deleteTransaction() 
    {
        char id[30];
        int found = 0;
        Transaction t;
    
        printf("Enter Transaction ID to delete: ");
        scanf("%s", id);
    
        FILE *file = fopen("transactions.txt", "r");
        if (!file) 
        {
            printf("Error: Cannot open transactions.txt\n");
            return;
        }
        FILE *temp = fopen("temp.txt", "w");
    
        while (fscanf(file, "%s %s %s %d %f %f %s %s", t.transactionID, t.userID, t.item, &t.quantity, &t.price, &t.total, t.status, t.date) == 8) 
        {
             if (strcmp(t.transactionID, id) != 0) 
             {
                fprintf(temp, "%s %s %s %d %.2f %.2f %s %s\n", 
                        t.transactionID, t.userID, t.item, 
                        t.quantity, t.price, t.total, 
                        t.status, t.date);
            } 
            else 
            {
                found = 1;
            }
        }
    
        fclose(file);
        fclose(temp);
        remove("transactions.txt");
        rename("temp.txt", "transactions.txt");
        printf(found ? "Transaction deleted.\n" : "Transaction not found.\n");
    }
    
    //Update the user transaction status
    void updateTransactionStatus() 
    {
        Transaction transactions[MAX_TRANSACTIONS];
        int count = 0;
        int found = 0;
        char id[30];
    
        printf("Enter Transaction ID to update status: ");
        scanf("%s", id);
    
        FILE *file = fopen("transactions.txt", "r");
        if (!file) 
        {
            printf("Cannot open transactions.txt\n");
            return;
        }
    
        // Load all transactions into memory
        while (fscanf(file, "%s %s %s %d %f %f %s %s", 
                      transactions[count].transactionID, transactions[count].userID, 
                      transactions[count].item, &transactions[count].quantity, 
                      &transactions[count].price, &transactions[count].total, 
                      transactions[count].status, transactions[count].date) == 8) 
                      {
                        count++;
                      }
        fclose(file);
    
        // Search and update the transaction
        for (int i = 0; i < count; i++) 
        {
            if (strcmp(transactions[i].transactionID, id) == 0) 
            {
                found = 1;
                printf("Current Status: %s\n", transactions[i].status);
                printf("Enter New Status: ");
                scanf("%s", transactions[i].status);
                break;
            }
        }
    
        if (!found) 
        {
            printf("Transaction not found.\n");
            return;
        }
    
        // Write all transactions back to file
        file = fopen("transactions.txt", "w");
        if (!file) 
        {
            printf("Cannot open transactions.txt for writing.\n");
            return;
        }
    
        for (int i = 0; i < count; i++) 
        {
            fprintf(file, "%s %s %s %d %.2f %.2f %s %s\n", 
                    transactions[i].transactionID, transactions[i].userID, 
                    transactions[i].item, transactions[i].quantity, 
                    transactions[i].price, transactions[i].total, 
                    transactions[i].status, transactions[i].date);
        }
    
        fclose(file);
        printf("Transaction status updated successfully.\n");
    }
    
    
    // === Helper Functions ===
    
    // Return 1 if status is Pending (case-insensitive), else 0
    int isPending(const char *status) 
    {
        return strcasecmp(status, "Pending") == 0;
    }
    
    // Swap two transactions
    void swap(Transaction *a, Transaction *b) 
    {
        Transaction temp = *a;
        *a = *b;
        *b = temp;
    }
    
    // View transaction history and sorted by status then the date
    void viewTransactionHistory() 
    {
        Transaction transactions[MAX_TRANSACTIONS];
        int count = 0;
    
        FILE *file = fopen("transactions.txt", "r");
        if (!file) 
        {
            printf("Error: Cannot open transactions.txt\n");
            return;
        }
    
        // Load transactions from file (no filtering by userID or role)
        while (fscanf(file, "%s %s %s %d %f %f %s %s",
                      transactions[count].transactionID,
                      transactions[count].userID,
                      transactions[count].item,
                      &transactions[count].quantity,
                      &transactions[count].price,
                      &transactions[count].total,
                      transactions[count].status,
                      transactions[count].date) == 8) 
                      {
                        count++;
                      }
        fclose(file);
    
        // Sort: Pending first, then by date (ascending)
        for (int i = 0; i < count - 1; i++) 
        {
            for (int j = 0; j < count - i - 1; j++) 
            {
                int p1 = isPending(transactions[j].status);
                int p2 = isPending(transactions[j + 1].status);
    
                if ((p2 > p1) || (p1 == p2 && strcmp(transactions[j].date, transactions[j + 1].date) > 0)) 
                {
                    swap(&transactions[j], &transactions[j + 1]);
                }
            }
        }
    
        printf("\n=============================Transaction History=============================\n");
        printf("ID\tUserID\tItem\tQty\tPrice\tTotal\tStatus\t\tDate\n");
        printf("-----------------------------------------------------------------------------\n");
        for (int i = 0; i < count; i++) 
        {
            printf("%s\t%s\t%s\t%d\t%.2f\t%.2f\t%-10s\t%s\n",
                   transactions[i].transactionID,
                   transactions[i].userID,
                   transactions[i].item,
                   transactions[i].quantity,
                   transactions[i].price,
                   transactions[i].total,
                   transactions[i].status,
                   transactions[i].date);
        }
    }
    
    // Admin Menu
    void adminMenu() 
    {
        int choice;
        do 
        {
            printf("\n--- Admin Menu ---\n");
            printf("1. Add User\n2. Update User\n3. Delete User\n4. View Users\n0. Logout\n");
            printf("Choice: ");
            scanf("%d", &choice);
    
            switch (choice) 
            {
                case 1: addUser(); break;
                case 2: updateUser(); break;
                case 3: deleteUser(); break;
                case 4: viewUsers(); break;
                case 0: printf("Logging out...\n"); break;
                default: printf("Invalid choice.\n");
            }
        } while (choice != 0);
    }
    
    //Staff Menu
    void staffMenu()
    {
        int choice;
        do 
        {
            printf("\n--- Staff Menu ---\n");
            printf("1. Add Transaction\n2. Delete Transaction\n3. Update Transaction Status\n4. View My Transactions\n0. Logout\n");
            printf("Choice: ");
            scanf("%d", &choice);
    
            switch (choice) 
            {
                case 1: addTransaction(); break;
                case 2: deleteTransaction(); break;
                case 3: updateTransactionStatus(); break;
                case 4: viewTransactionHistory(); break;
                case 0: printf("Logging out...\n"); break;
                default: printf("Invalid choice.\n");
            }
        } while (choice != 0);
    }

    int userTransactionmain() {
        printf("=== Login your account. Thank you. ===\n");
        if (!login()) 
        {
            printf("Login failed.\n");
            return 1;
        }
        
        if (strcmp(currentRole, "admin") == 0)
            adminMenu();
        else
            staffMenu();
        
        return 0;
    }
    
    void role4_UserTransaction() {
        userTransactionmain();
    }
    
    



// === INVENTORY FUNCTION DEFINITIONS ===

// Load inventory items from file into memory
void loadInventory() {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        printf("inventory.txt not found. A new one will be created.\n");
        return;
    }

    itemCount = 0;
    // Read until end of file
    while (fscanf(file, "%d %d %d",
                  &inventory[itemCount].product_id,
                  &inventory[itemCount].quantity,
                  &inventory[itemCount].threshold) == 3) {
        itemCount++;
    }

    fclose(file);
}

// Save current memory inventory to file
void saveInventory() {
    FILE *file = fopen(FILENAME, "w");
    if (!file) {
        printf("Error saving inventory!\n");
        return;
    }

    for (int i = 0; i < itemCount; i++) {
        fprintf(file, "%d %d %d\n",
                inventory[i].product_id,
                inventory[i].quantity,
                inventory[i].threshold);
    }

    fclose(file);
}

// Add new stock item
void addStockItem() {
    if (itemCount >= MAX_ITEMS) {
        printf("Inventory full.\n");
        return;
    }

    StockItem item;
    printf("Enter product ID: ");
    scanf("%d", &item.product_id);

    // Check for duplicate
    if (findItemById(item.product_id) != -1) {
        printf("Product ID already exists.\n");
        return;
    }

    printf("Enter quantity: ");
    scanf("%d", &item.quantity);
    printf("Enter low stock threshold: ");
    scanf("%d", &item.threshold);

    inventory[itemCount++] = item;
    saveInventory();
    printf("Item added successfully.\n");
}

// Modify quantity of existing item
void updateStockLevel() {
    int id, change;
    printf("Enter product ID to update: ");
    scanf("%d", &id);
    int index = findItemById(id);
    if (index == -1) {
        printf("Item not found.\n");
        return;
    }

    printf("Enter quantity change (e.g. +10 or -5): ");
    scanf("%d", &change);
    inventory[index].quantity += change;

    if (inventory[index].quantity < 0)
        inventory[index].quantity = 0; // Prevent negative stock

    saveInventory();
    printf("Stock updated.\n");
}

// Delete item from inventory
void removeStockItem() {
    int id;
    printf("Enter product ID to remove: ");
    scanf("%d", &id);
    int index = findItemById(id);
    if (index == -1) {
        printf("Item not found.\n");
        return;
    }

    // Shift all elements left
    for (int i = index; i < itemCount - 1; i++) {
        inventory[i] = inventory[i + 1];
    }
    itemCount--;

    saveInventory();
    printf("Item removed.\n");
}

// Show all items
void viewInventory() {
    printf("\nProductID\tQty\tThreshold\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d\t\t%d\t%d\n",
               inventory[i].product_id,
               inventory[i].quantity,
               inventory[i].threshold);
    }
}

// Display only low stock items
void checkLowStock() {
    printf("\n--- Low Stock Alerts ---\n");
    int found = 0;

    for (int i = 0; i < itemCount; i++) {
        if (inventory[i].quantity <= inventory[i].threshold) {
            printf("LOW: Product %d (Qty: %d)\n",
                   inventory[i].product_id,
                   inventory[i].quantity);
            found = 1;
        }
    }

    if (!found) {
        printf("All stock levels are sufficient.\n");
    }
}

// Show total count of items and total quantity
void generateReport() {
    int totalQty = 0;
    printf("\n--- Inventory Report ---\n");
    for (int i = 0; i < itemCount; i++) {
        totalQty += inventory[i].quantity;
    }
    printf("Total stock records: %d\n", itemCount);
    printf("Total quantity in stock: %d\n", totalQty);
}

// Search for item by product ID
int findItemById(int id) {
    for (int i = 0; i < itemCount; i++) {
        if (inventory[i].product_id == id)
            return i;
    }
    return -1;// Not found
}