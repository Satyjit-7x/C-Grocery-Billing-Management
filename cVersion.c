#include <stdio.h>
#include <stdlib.h> 
#include <termios.h> 
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

int flag[10] = {0};
bool basket_available[10] = {true, true, true, true, true, true, true, true, true, true};
const char *correctpassword = "user@123";

typedef struct {
    char name[100];
    int price;
    float quantity;
} Groccery;

typedef struct {
    char name[100];
    char address[100];
    char mobile_no[20];
} Customer_details;

typedef struct {
    Groccery *item;
    int size;
    // Function pointers
    void (*delete_record)(int id);
    void (*update_record)(int id);
    void (*print)(int id);
    void (*deallocate)(int id);
} Groccery_list;



int MAX_ROWS = 6;
int MAX_COLS = 8;



typedef struct {
    int pr[6][8];
    void (*change_price)(void); // Function pointer
} price;

void change_price(price *p);


// Function prototypes
// int purchase_table();
// int fruits();
// int vegetables();
// int dairy();
// int daal();
// int daily_things();
// int daily_soap_items();



// void change_price(price *p) {
//     int i = purchase_table();
//     system("clear");
//     int j;
//     switch (i) {
//         case 1:
//             j = fruits();
//             break;
//         case 2:
//             j = vegetables();
//             break;
//         case 3:
//             j = dairy();
//             break;
//         case 4:
//             j = daal();
//             break;
//         case 5:
//             j = daily_things();
//             break;
//         case 6:
//             j = daily_soap_items();
//             break;
//     }
//     printf("Enter new price for your product: ");
//     int rs;
//     scanf("%d", &rs);
//     p->pr[i - 1][j - 1] = rs; // Updated to use the pointer to price
//     if (p->pr[i - 1][j - 1] == rs) { // Updated to use the pointer to price
//         printf("Price successfully updated\n");
//     }
// }


// Function to initialize price
void price_init(price *price) {
    int initial_prices[6][8] = {
        {40, 50, 80, 30, 45, 40},
        {40, 50, 80, 30, 45, 40},
        {65, 50, 80, 90, 30, 120},
        {135, 120, 130, 90, 100, 120, 80, 120},
        {40, 120, 150, 50, 120, 70, 80},
        {40, 20, 120, 200, 0, 0}
    };

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            price->pr[i][j] = initial_prices[i][j];
        }
    }
}

// Function to get price
int get_price(price *price, int i, int j) {
    return price->pr[i][j];
}


// Function prototypes
//void Customer_details_init(Customer_details *customer);
void Customer_details_display(Customer_details customer);
void Groccery_init(Groccery *groccery, const char *name, int price, float quantity);
void Groccery_list_init(Groccery_list *list);
void Groccery_list_add_item(Groccery_list *list, const char *name, int price, float quantity, int id);
void Groccery_list_update_record(Groccery_list *list, int id);
void Groccery_list_delete_record(Groccery_list *list, int id);
void Groccery_list_print(Groccery_list *list, int id);
void Groccery_list_deallocate(Groccery_list *list, int id);


void Customer_details_init(Customer_details *customer, const char *name_, const char *address_, const char *mobile) {
    strcpy(customer->name, name_);
    strcpy(customer->address, address_);
    strcpy(customer->mobile_no, mobile);
}


void Customer_details_display(Customer_details customer) {
    printf("________________________________________________________\n");
    printf("Name       : %s\n", customer.name);
    printf("Address    : %s\n", customer.address);
    printf("Mobile No. : %s\n", customer.mobile_no);
    printf("________________________________________________________\n");
}

void Groccery_init(Groccery *groccery, const char *name_, int price_, float quantity_) {
    strcpy(groccery->name, name_);
    groccery->price = price_;
    groccery->quantity = quantity_;
}

void Groccery_list_init(Groccery_list *list) {
    list->size = 10;
    list->item = (Groccery *)malloc(list->size * sizeof(Groccery));
}

void Groccery_list_add_item(Groccery_list *list, const char *name_, int price_, float quantity_, int id) {
    if (flag[id] < list->size) {
        if (strcmp(name_, "") != 0) {
            Groccery_init(&(list->item[flag[id]]), name_, price_, quantity_);
            flag[id]++;
        }
    } else {
        printf("Maximum number of items reached.\n");
    }
}

void Groccery_list_update_record(Groccery_list *list, int id) {
    while (1) {
        int found = 0;
        char item_name[100];
        float quantity;
        printf("Enter item name you want to update: \n");
        scanf("%s", item_name);
        for (int i = 0; i < flag[id]; i++) {
            if (strcmp(list->item[i].name, item_name) == 0) {
                printf("Enter new quantity of your product: \n");
                scanf("%f", &quantity);
                list->item[i].quantity = quantity;
                found = 1;
            }
        }
        if (found == 0) {
            printf("Please enter a valid name.\n");
        } else {
            printf("Item quantity successfully updated.\n");
        }
        int mayank;
        printf("Enter 1 if you want to update more items: \n");
        scanf("%d", &mayank);
        if (mayank != 1) {
            break;
        }
    }
}

void Groccery_list_delete_record(Groccery_list *list, int id) {
    while (1) {
        int found = 0;
        char item_name[100];
        printf("Enter the item name you want to delete: \n");
        scanf("%s", item_name);
        for (int i = 0; i < flag[id]; i++) {
            if (strcmp(list->item[i].name, item_name) == 0) {
                for (int j = i; j < flag[id]; j++) {
                    list->item[j] = list->item[j + 1];
                }
                found = 1;
                flag[id]--;
                break;
            }
        }
        if (found) {
            printf("Item successfully deleted.\n");
        } else {
            printf("Item not found.\n");
        }
        int dhruv;
        printf("Enter 1 if you want to delete more items: \n");
        scanf("%d", &dhruv);
        if (dhruv != 1) {
            break;
        }
    }
}

void Groccery_list_print(Groccery_list *list, int id) {
    float total = 0;
    bool anyItems = false;
    printf("%-20s%-20s%-20s%-20s\n", "Item", "Price", "Quantity", "Total");
    for (int i = 0; i < flag[id]; i++) {
        if (strcmp(list->item[i].name, "") != 0) {
            float itemTotal = list->item[i].price * list->item[i].quantity;
            total += itemTotal;
            printf("%-20s%-20d%-20.2f%-20.2f\n", list->item[i].name, list->item[i].price, list->item[i].quantity, itemTotal);
            anyItems = true;
        }
    }
    printf("____________________________________________________________________________________________________\n");
    if (!anyItems) {
        printf("No items purchased yet.\n");
    } else {
        printf("Total: %.2f\n", total);
    }
}

void Groccery_list_deallocate(Groccery_list *list, int id) {
    for (int i = 0; i < flag[id]; i++) {
        strcpy(list->item[i].name, "");
        list->item[i].price = 0;
        list->item[i].quantity = 0;
    }
}


int purchase_table() {
    printf("select number of the thing which you want to modify\n");
    printf("(1)  fruits\n");
    printf("(2)  vegetables\n");
    printf("(3)  dairy_items\n");
    printf("(4)  daal_items\n");
    printf("(5)  daily_useful_items\n");
    printf("(6)  handwash\n");
    int temp;
    printf("enter any product number you want to modify\n");
    scanf("%d", &temp);
    return temp;
}

int fruits() {
    printf("(1)  apple\n");
    printf("(2)  banana\n");
    printf("(3)  orange\n");
    printf("(4)  chikoo\n");
    printf("(5)  watermelon\n");
    printf("(6)  grapes\n");
    int temp;
    printf("select number you want to modify\n");
    scanf("%d", &temp);
    return temp;
}

// Similarly implement functions for other categories...

#define MAX_CUSTOMERS 10

// Function prototypes
void display_purchase(Groccery_list *p, Customer_details *customers, price p1);
void display_purchase_table(Groccery_list *p, int id, price p1);
void display_fruits(Groccery_list *p, int id, price p1);
void display_vegetables(Groccery_list *p, int id, price p1);
void display_dairy_items(Groccery_list *p, int id, price p1);
void display_daal_items(Groccery_list *p, int id, price p1);
void display_household_items(Groccery_list *p, int id, price p1);
void display_soaps(Groccery_list *p, int id, price p1);
void display_daily_items(Groccery_list *p, int id, price p1);
int allocate_customer_basket();
char* get_password();

int main() {
    Groccery_list p[10];
    Customer_details customers[MAX_CUSTOMERS];
    bool password = false;
    char* entered_password;
    printf("HELLO SIR!!!\n");
    printf("WELCOME TO GROCERY STORE!!!\n");
    printf("HOW CAN I HELP YOU SIR?\n");
    price p1;
    while (true) {
        printf("(1)  purchase\n");
        printf("(2)  change_price\n");
        printf("(3)  Exit\n");
        printf("Select the operation number you want to do\n");
        int tmp;
        scanf("%d", &tmp);
        system("clear");
        if (tmp == 3) {
            break;
        }
        switch (tmp) {
            case 1:
                display_purchase(p, customers, p1);
                break;
            case 2:
                while (!password) {
                    entered_password = get_password();

                    if (strcmp(entered_password, correctpassword) == 0) {
                        change_price(&p1);
                        password = true;
                        printf("Price changed successfully!\n");
                    } else {
                        printf("Enter correct password: ");
                    }
                }
                password = false;
                break;
            default:
                printf("Please enter a valid number\n");
        }
    }
    return 0;
}

// Function implementations
char* get_password() {
    printf("Enter password: ");
    static char password[50];
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    char ch;
    int i = 0;
    while (true) {
        ch = getchar();
        if (ch == '\n' || ch == EOF) {
            password[i] = '\0';
            break;
        }
        printf("*");
        password[i++] = ch;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    printf("\n");
    return password;
}

//here the whole code after the main function of cpp language 

// Assuming definitions for Groccery_list and Customer_details

void display_purchase(Groccery_list *p, Customer_details *customers, price q) {
    while (1) {
        printf("(1) Continue\n");
        printf("(2) Back\n");
        int k;
        printf("Enter choice: ");
        scanf("%d", &k);
        if (k == 2) {
            return;
        } else {
            printf("Please enter 0 if you are a new customer, or if you are an existing customer, enter 1:\n");
        
            int customer;
            scanf("%d", &customer);
            system("clear"); // Not standard C, should be implemented separately
            
            int basket_id;
            char name[100], address[100], mobile_no[20];
            if (customer == 0) {
                printf("Please enter your name: ");
                getchar(); // Clearing input buffer
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0; // Remove trailing newline
                printf("Please enter your address: ");
                fgets(address, sizeof(address), stdin);
                address[strcspn(address, "\n")] = 0; // Remove trailing newline
                printf("Please enter your mobile number: ");
                fgets(mobile_no, sizeof(mobile_no), stdin);
                mobile_no[strcspn(mobile_no, "\n")] = 0; // Remove trailing newline
                basket_id = allocate_customer_basket(); // Assuming this function exists
                printf("Your basket number is: %d\n", basket_id);
                 basket_id = allocate_customer_basket();  // Assuming Customer_details can be initialized like this
            } else if (customer == 1) {
                printf("Enter your basket number: ");
                scanf("%d", &basket_id);
                if (basket_available[basket_id] == true) {
                    printf("Enter valid id because it's not in our records\n");
                    continue;
                }
                system("clear"); // Not standard C, should be implemented separately
            } else {
                printf("Invalid choice. Please enter either 0 or 1.\n");
                continue; 
            }

            printf("PLEASE ENTER YOUR CHOICE FROM THE BELOW TABLE:\n");
            printf("___________________________________________\n");
            printf("(1) Purchase\n");
            printf("(2) Delete record\n");
            printf("(3) Update record\n");
            printf("(4) Bill\n");
            printf("(5) Exit from customer\n");
            printf("(6) Back\n");
            printf("___________________________________________\n");
            printf("Enter your choice number from the above table: ");
            int choice;
            scanf("%d", &choice);
            system("clear"); // Not standard C, should be implemented separately
            if (choice == 6) {
                break;
            }
            switch (choice) {
                case 1:
                  purchase_table();
                    break;
               case 2:
               p[basket_id].delete_record(basket_id);
                     break;
case 3:
    p[basket_id].update_record(basket_id);
    break;
case 4:
    printf("TOTAL BILL:\n");
  //  customers[basket_id].display();
    p[basket_id].print(basket_id);
    printf("\n");
    break;
case 5:
    printf("THANKS FOR VISITING SIR! HAVE A NICE DAY!!!\n");
    p[basket_id].deallocate(basket_id);
    basket_available[basket_id] = true; 
    break;

                default:
                    printf("PLEASE ENTER A VALID NUMBER SIR.\n");
            }
        }
    }
}

int allocate_customer_basket() {
    int id;
    while (1) {
        printf("Please select your basket from the below table:\n");
        for (int i = 0; i < 10; i++) {
            if (basket_available[i]) {
                printf("%d ", i);
            }
        }
        printf("\n");
        scanf("%d", &id);
        if (id >= 0 && id < 10 && basket_available[id]) {
            basket_available[id] = 0;
            return id;
        } else {
            printf("Enter a valid and available basket number from the table.\n");
        }
    }
}

void display_purchase_table(Groccery_list* shopping_list, int id, price p) {
    while (1) {
        printf("Please select the number of the item you want:\n");
        printf("___________________________________________\n");
        printf("(1) FRUITS\n");
        printf("___________________________________________\n");
        printf("(2) VEGETABLES\n");
        printf("___________________________________________\n");
        printf("(3) DAIRY\n");
        printf("___________________________________________\n");
        printf("(4) DAAL\n");
        printf("___________________________________________\n");
        printf("(5) HOUSEHOLDS\n");
        printf("___________________________________________\n");
        printf("(6) BACK\n");
        printf("___________________________________________\n");
        printf("\n\n");
        printf("Please enter your requirement number:\n");
        int choice;
        scanf("%d", &choice);
        system("clear");
        if (choice == 6) {
            return;
        }
        switch(choice) {
            case 1:
                display_fruits(shopping_list, id, p);
                break;
            case 2:
                display_vegetables(shopping_list, id, p);
                break;
            case 3:
                display_dairy_items(shopping_list, id, p);
                break;
            case 4:
                display_daal_items(shopping_list, id, p);
                break;
            case 5:
                display_household_items(shopping_list, id, p);
                break;
            default:
                printf("PLEASE ENTER A VALID NUMBER SIR:\n");
                break;
        }
    }
}

void display_fruits(Groccery_list* shopping_list, int id, price p) {
    while (1) {
        printf("Which fruit do you want, sir?\n");
        printf("___________________________________________\n");
        printf("number   name        price (per kg)\n");
        printf("___________________________________________\n");
        printf("(1)     apple       %.2d\n", get_price(&p, 0, 0));
        printf("(2)     banana      %.2d\n", get_price(&p, 0, 1));
        printf("(3)     orange      %.2d\n", get_price(&p, 0, 2));
        printf("(4)     chikoo      %.2d\n", get_price(&p, 0, 3));
        printf("(5)     watermelon  %.2d\n", get_price(&p, 0, 4));
        printf("(6)     grapes      %.2d\n", get_price(&p, 0, 5));
        printf("(7)     Back\n");
        printf("Please enter your requirement number:\n");
        
        int select;
        float quantity;
        scanf("%d", &select);
        if (select == 7) {
            system("clear");
            return;
        }
        printf("How many kgs do you want, sir?\n");
        scanf("%f", &quantity);
        switch (select) {
          case 1:
                Groccery_list_add_item(shopping_list, "apple", get_price(&p, 0, 0), quantity, id);
                break;
            case 2:
                Groccery_list_add_item(shopping_list, "banana", get_price(&p, 0, 1), quantity, id);
                break;
            case 3:
                Groccery_list_add_item(shopping_list, "orange", get_price(&p, 0, 2), quantity, id);
                break;
            case 4:
                Groccery_list_add_item(shopping_list, "chikoo", get_price(&p, 0, 3), quantity, id);
                break;
            case 5:
                Groccery_list_add_item(shopping_list, "watermelon", get_price(&p, 0, 4), quantity, id);
                break;
            case 6:
                Groccery_list_add_item(shopping_list, "grapes", get_price(&p, 0, 5), quantity, id);
                break;
            default:
                printf("Invalid option selected.\n");
                break;
        }
        system("clear");
    }
}
void display_vegetables(Groccery_list* shopping_list, int id, price p) {
    while (1) {
        printf("Which vegetable do you want, sir?\n");
        printf("___________________________________________\n");
        printf("number   name         price (per kg)\n");
        printf("___________________________________________\n");
        printf("(1)     potato       %.2d\n", get_price(&p, 1, 0));
        printf("(2)     ladyfinger   %.2d\n", get_price(&p, 1, 1));
        printf("(3)     tomato       %.2d\n", get_price(&p, 1, 2));
        printf("(4)     carrot       %.2d\n", get_price(&p, 1, 3));
        printf("(5)     cabbage      %.2d\n", get_price(&p, 1, 4));
        printf("(6)     onion        %.2d\n", get_price(&p, 1, 5));
        printf("(7)     Back\n");
        printf("Please enter your requirement number:\n");
        
        int select;
        float quantity;
        scanf("%d", &select);
        if (select == 7) {
            system("clear");
            return;
        }
        printf("How many kgs do you want, sir?\n");
        scanf("%f", &quantity);
        switch (select) {
          case 1:
                Groccery_list_add_item(shopping_list, "potato", get_price(&p, 1, 0), quantity, id);
                break;
            case 2:
                Groccery_list_add_item(shopping_list, "ladyfinger", get_price(&p, 1, 1), quantity, id);
                break;
            case 3:
                Groccery_list_add_item(shopping_list, "tomato", get_price(&p, 1, 2), quantity, id);
                break;
            case 4:
                Groccery_list_add_item(shopping_list, "carrot", get_price(&p, 1, 3), quantity, id);
                break;
            case 5:
                Groccery_list_add_item(shopping_list, "cabbage", get_price(&p, 1, 4), quantity, id);
                break;
            case 6:
                Groccery_list_add_item(shopping_list, "onion", get_price(&p, 1, 5), quantity, id);
                break;
            default:
                printf("Invalid option selected.\n");
                break;
        }
        system("clear");
    }
}

void display_dairy_items(Groccery_list* shopping_list, int id, price p) {
    while (1) {
        printf("Which item do you want, sir?\n");
        printf("___________________________________________\n");
        printf("number   name         price (per packet)\n");
        printf("___________________________________________\n");
        printf("(1)      milk         %.2d\n", get_price(&p, 2, 0));
        printf("(2)      cheese       %.2d\n", get_price(&p, 2, 1));
        printf("(3)      butter       %.2d\n", get_price(&p, 2, 2));
        printf("(4)      buttermilk   %.2d\n",get_price(&p, 2, 3));
        printf("(5)      ice-cream    %.2d\n", get_price(&p, 2, 4));
        printf("(6)      yogurt       %.2d\n", get_price(&p, 2, 5));
        printf("(7)      Back\n");
        printf("Please enter your requirement number:\n");
        
        int select;
        int quantity;
        scanf("%d", &select);
        if (select == 7) {
            system("clear");
            return;
        }
        printf("How many packets do you want, sir?\n");
        scanf("%d", &quantity);
        switch (select) {
             case 1:
                Groccery_list_add_item(shopping_list, "milk", get_price(&p, 2, 0), quantity, id);
                break;
            case 2:
                Groccery_list_add_item(shopping_list, "cheese", get_price(&p, 2, 1), quantity, id);
                break;
            case 3:
                Groccery_list_add_item(shopping_list, "butter", get_price(&p, 2, 2), quantity, id);
                break;
            case 4:
                Groccery_list_add_item(shopping_list, "buttermilk", get_price(&p, 2, 3), quantity, id);
                break;
            case 5:
                Groccery_list_add_item(shopping_list, "ice-cream", get_price(&p, 2, 4), quantity, id);
                break;
            case 6:
                Groccery_list_add_item(shopping_list, "yogurt", get_price(&p, 2, 5), quantity, id);
                break;
                printf("Invalid option selected.\n");
                break;
        }
        system("clear");
    }
}

void display_daal_items(Groccery_list* shopping_list, int id, price p) {
    while (1) {
        printf("Which item do you want, sir?\n");
        printf("___________________________________________\n");
        printf("number   name         price (per packet)\n");
        printf("___________________________________________\n");
        printf("(1)     urad-daal      %.2d\n", get_price(&p, 3, 0));
        printf("(2)     chana-daal     %.2d\n", get_price(&p, 3, 1));
        printf("(3)     moong-daal     %.2d\n", get_price(&p, 3, 2));
        printf("(4)     masoor-daal    %.2d\n", get_price(&p, 3, 3));
        printf("(5)     tuvar-daal     %.2d\n", get_price(&p, 3, 4));
        printf("(6)     Rise           %.2d\n", get_price(&p, 3, 5));
        printf("(7)     kala-chana     %.2d\n", get_price(&p, 3, 6));
        printf("(8)     kabuli-chana   %.2d\n", get_price(&p, 3, 7));
        printf("(9)     Back\n");
        printf("Please enter your requirement number:\n");
        
        int select;
        float quantity;
        scanf("%d", &select);
        if (select == 9) {
            system("clear");
            return;
        }
        printf("How many kgs do you want, sir?\n");
        scanf("%f", &quantity);
        switch (select) {
            case 1:
                Groccery_list_add_item(shopping_list, "urad-daal", get_price(&p, 3, 0), quantity, id);
                break;
            case 2:
                Groccery_list_add_item(shopping_list, "chana-daal", get_price(&p, 3, 1), quantity, id);
                break;
            case 3:
                Groccery_list_add_item(shopping_list, "moong-daal", get_price(&p, 3, 2), quantity, id);
                break;
            case 4:
                Groccery_list_add_item(shopping_list, "masoor-daal", get_price(&p, 3, 3), quantity, id);
                break;
            case 5:
                Groccery_list_add_item(shopping_list, "tuvar-daal", get_price(&p, 3, 4), quantity, id);
                break;
            case 6:
                Groccery_list_add_item(shopping_list, "Rise", get_price(&p, 3, 5), quantity, id);
                break;
            case 7:
                Groccery_list_add_item(shopping_list, "kala-chana", get_price(&p, 3, 6), quantity, id);
                break;
            case 8:
                Groccery_list_add_item(shopping_list, "kabuli-chana", get_price(&p, 3, 7), quantity, id);
                break;
            default:
                printf("Invalid option selected.\n");
                break;
        }
        system("clear");
    }
}
void display_household_items(Groccery_list* shopping_list, int id, price p) {
    while (1) {
        printf("Which item do you want, sir?\n");
        printf("___________________________________________\n");
        printf("number   name\n");
        printf("___________________________________________\n");
        printf("(1)     daily_items\n");
        printf("(2)     soaps\n");
        printf("(3)     Back\n");
        printf("___________________________________________\n");
        printf("Please enter your requirement number:\n");
        
        int select;
        scanf("%d", &select);
        system("clear");
        if (select == 3) {
            system("clear");
            return;
        }
        switch (select) {
            case 1:
                display_daily_items(shopping_list, id, p);
                break;
            case 2:
                display_soaps(shopping_list, id, p);
                break;
            default:
                printf("Please enter a valid number.\n");
        }
        system("clear");
    }
}

void display_daily_items(Groccery_list* shopping_list, int id, price p) {
    while (1) {
        printf("Which item do you want, sir?\n");
        printf("___________________________________________\n");
        printf("number   name        price (per packet)\n");
        printf("___________________________________________\n");
        printf("(1)     broom        %.2d\n", get_price(&p, 4, 0));
        printf("(2)     dustbin      %.2d\n", get_price(&p, 4, 1));
        printf("(3)     bucket       %.2d\n", get_price(&p, 4, 2));
        printf("(4)     mug          %.2d\n", get_price(&p, 4, 3));
        printf("(5)     tubelight    %.2d\n", get_price(&p, 4, 4));
        printf("(6)     bulb         %.2d\n", get_price(&p, 4, 5));
        printf("(7)     mop          %.2d\n", get_price(&p, 4, 6));
        printf("(8)     Back\n");
        printf("___________________________________________\n");
        printf("Enter your choice from the above table:\n");
        
        int select;
        scanf("%d", &select);
        system("clear");
        if (select == 8) {
            system("clear");
            return;
        }
        int quantity;
        printf("How many items do you want?\n");
        scanf("%d", &quantity);
        
        switch (select) {
         case 1:
    Groccery_list_add_item(shopping_list, "broom", get_price(&p, 4, 0), quantity, id);
    break;
case 2:
    Groccery_list_add_item(shopping_list, "dustbin", get_price(&p, 4, 1), quantity, id);
    break;
case 3:
    Groccery_list_add_item(shopping_list, "bucket", get_price(&p, 4, 2), quantity, id);
    break;
case 4:
    Groccery_list_add_item(shopping_list, "mug", get_price(&p, 4, 3), quantity, id);
    break;
case 5:
    Groccery_list_add_item(shopping_list, "tubelight", get_price(&p, 4, 4), quantity, id);
    break;
case 6:
    Groccery_list_add_item(shopping_list, "bulb", get_price(&p, 4, 5), quantity, id);
    break;
case 7:
    Groccery_list_add_item(shopping_list, "mop", get_price(&p, 4, 6), quantity, id);
    break;

            default:
                printf("Please enter a valid number.\n");
                break;
        }
        system("clear");
    }
}

void display_soaps(Groccery_list* shopping_list, int id, price p) {
    while (1) {
        printf("___________________________________________\n");
        printf("number   name         price (per piece)\n");
        printf("___________________________________________\n");
        printf("(1)     bathing soaps      %.2d\n", get_price(&p, 5, 0));
        printf("(2)     washing soaps      %.2d\n", get_price(&p, 5, 1));
        printf("(3)     detergent          %.2d\n", get_price(&p, 5, 2));
        printf("(4)     handwash           %.2d\n", get_price(&p, 5, 3));
        printf("(5)     Back\n");
        printf("___________________________________________\n");

        printf("Enter your choice from the above table:\n");
        int choice;
        int quantity;
        scanf("%d", &choice);
        if (choice == 5) {
            system("clear");
            return;
        }
        printf("Enter how many soaps you want?\n");
        scanf("%d", &quantity);
        switch (choice) {
           case 1:
    Groccery_list_add_item(shopping_list, "bathingsoap", get_price(&p, 5, 0), quantity, id);
    break;
case 2:
    Groccery_list_add_item(shopping_list, "washingsoap", get_price(&p, 5, 1), quantity, id);
    break;
case 3:
    Groccery_list_add_item(shopping_list, "detergent", get_price(&p, 5, 2), quantity, id);
    break;
case 4:
    Groccery_list_add_item(shopping_list, "handwash", get_price(&p, 5, 3), quantity, id);
    break;

            default:
                printf("Please enter a valid option.\n");
                break;
        }
        system("clear");
    }
}
