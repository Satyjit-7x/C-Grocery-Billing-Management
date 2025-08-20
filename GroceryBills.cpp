#include <iostream>
#include <iomanip> // for setw
#include <cstring>
#include <cstdlib>
#include <conio.h>
#include <windows.h>

using namespace std;

// Global variables
int flag[10] = {0};
bool basket_available[10] = {true, true, true, true, true, true, true, true, true, true};


class Customer_details {
    string name;
    string address;
    string mobile_no;
    
public:
    Customer_details() {}

    Customer_details(string name_, string address_, string mobile) {
        name = name_;
        address = address_;
        mobile_no = mobile;
    }

    void display() {
        cout << "________________________________________________________" << endl;
        cout << "Name       : " << name << endl;
        cout << "Address    : " << address << endl;
        cout << "Mobile No. : " << mobile_no << endl;
        cout << "________________________________________________________" << endl;
    }
};

// Class definitions
class Groccery {
public:
    string name;
    int price;
    double quantity;

    Groccery() {}

    Groccery(string name_, int price_, double quantity_) {
        name = name_;
        price = price_;
        quantity = quantity_;
    }
    void modify_data(double quantity_){
        quantity=quantity_;
    }

    string get_name() {
        return name;
    }

    int get_price() {
        return price;
    }

    double get_quantity() {
        return quantity;
    }
};

class Groccery_list {
    Groccery* item;
    int size;

public:
    Groccery_list() {
        size = 10; // Allocate memory for up to 10 items
        item = new Groccery[size];
    }

    void add_item(const string& name_, int price_, double quantity_, int id) {
        if (flag[id] < size) {
            if (!name_.empty()) { 
                Groccery new_item(name_, price_, quantity_);
                item[flag[id]] = new_item;
                flag[id]++;
            }
        } else {
            cout << "Maximum number of items reached." << endl;
        }
    }
    void update_record(int id){
        while(1){
        int found=0;
        string item_name;
        double quantity;
        cout<<"enter item name you want to update"<<endl;
        cin>>item_name;
        for(int i=0;i<flag[id];i++){
            if(item[i].get_name()==item_name){
                cout<<"enter new quantity of your product"<<endl;
                cin>>quantity;
                item[i].modify_data(quantity);
                found=1;
            }
          
        }
        if(found==0){
            cout<<"please enter valid name"<<endl;
        }
        else{
            cout<<"item quantity succefully updated"<<endl;
        }
        int mayank;
        cout<<"enter 1 if you want to update more items or enter 0 :- "<<endl;
        cin>>mayank;
        if(mayank!=1){
            break;
        }
        }
    }

    void delete_record(int id) {
        while(1){
        int found = 0;
        string item_name;
        cout << "Enter the item name you want to delete " << endl;
        cin >> item_name;
        for (int i = 0; i < flag[id]; i++) {
            if (item[i].get_name() == item_name) {
                for (int j = i; j < flag[id]; j++) {
                    item[j] = item[j + 1];
                }
                found = 1;
                flag[id]--;
                break;
            }
        }
        if (found) {
            cout << "Item successfully deleted." << endl;
        } else {
            cout << "Item not found." << endl;
        }
        int dhruv;
        cout<<"enter 1 if you want to delete more items or enter 0: "<<endl;
        cin>>dhruv;
        if(dhruv!=1){
            break;
        }
        }
    }

    void print(int id) {
        float total = 0.0;
        bool anyItems = false;
        cout << setw(20) << "Item" << setw(20) << "Price" << setw(20) << "Quantity" << setw(20) << "Total" << endl;
        for (int i = 0; i < flag[id]; i++) {
            if (!item[i].get_name().empty()) {
                float itemTotal = item[i].get_price() * item[i].get_quantity();
                total += itemTotal;
                cout << setw(20) << item[i].get_name() << setw(20) << item[i].get_price() << setw(20) << item[i].get_quantity() << setw(20)<<fixed<<setprecision(2) << itemTotal << endl;
                anyItems = true;
            }
        }
        cout << "____________________________________________________________________________________________________" << endl;
        if (!anyItems) {
            cout << "No items purchased yet." << endl;
        } else {
            cout << "Total: " <<fixed<<setprecision(2)<<total << endl;
        }
    }

    void deallocate(int id) {
        for (int i = 0; i < flag[id]; i++) {
            item[i] = Groccery();
        } 
    }
};

class price{
  int pr[7][8]={{40,50,80,30,45,40},{40,50,80,30,45,40},{65,50,80,90,30,120},{135,120,130,90,100,120,80,120},{40,120,150,50,120,70,80},{40,20,120,200},{20,30,25,45,80,100}};
  public:
  price(){
     
  }
  int get_price(int i,int j){
      return pr[i][j];
  }
  void change_price(price p);
    
};

void purchase_table(price);
void fruits(price);
void vegetables(price);
void dairy(price);
void daal(price);
void daily_things(price);
void daily_soap_items(price);
void beverages(price);

void price::change_price(price p){
    string password="user1";
     cout << "Enter password to change prices: ";

    string epassword;
    char ch;
    cout << "\n\tENTER PASSWORD    :- ";
            while ((ch = _getch()) != '\r' && epassword.length() < 50)
            {
                if (ch == '\b' && !epassword.empty())
                {
                    cout << "\b \b";
                    epassword.pop_back();
                }
                else
                {
                    cout << "*";
                    epassword.push_back(ch);
                }
            }
    // Check if password is correct
    if (epassword != password) {
        cout << "\nIncorrect password. Try again.\n";
        return;
    }
    system("cls");
      int i;
      purchase_table(p);
      cout<<"select your requirements from the above table"<<endl;
      cin>>i;
      system("cls");
      int j;
      
      switch(i){
          case 1:
          cout<<"_____________________________________________________"<<endl;
          cout<<"         FRUITS"<<endl;
          cout<<"_____________________________________________________"<<endl;
          fruits(p);
          cout<<"enter your choice number from above table"<<endl;
          cin>>j;
          break;
          case 2:
          cout<<"_____________________________________________________"<<endl;
          cout<<"         VEGETABLES"<<endl;
          cout<<"_____________________________________________________"<<endl;
          vegetables(p);
          cout<<"enter your choice number from above table"<<endl;
          cin>>j;
          break;
          case 3:
          cout<<"_____________________________________________________"<<endl;
          cout<<"         DAIRY ITEMS"<<endl;
          cout<<"_____________________________________________________"<<endl;
          dairy(p);
          cout<<"enter your choice number from above table"<<endl;
          cin>>j;
          break;
          case 4:
          cout<<"_____________________________________________________"<<endl;
          cout<<"         DAALS"<<endl;
          cout<<"_____________________________________________________"<<endl;
          daal(p);
          cout<<"enter your choice number from above table"<<endl;
          cin>>j;
          break;
          case 5:
          cout<<"_____________________________________________________"<<endl;
          cout<<"         DAILY ITEMS"<<endl;
          cout<<"_____________________________________________________"<<endl;
          daily_things(p);
          cout<<"enter your choice number from above table"<<endl;
          cin>>j;
          break;
          case 6:
          cout<<"_____________________________________________________"<<endl;
          cout<<"         SOAPS"<<endl;
          cout<<"_____________________________________________________"<<endl;
          daily_soap_items(p);
          cout<<"enter your choice number from above table"<<endl;
          cin>>j;
          break;
          case 7:
          cout<<"_____________________________________________________"<<endl;
          cout<<"         BEVERAGES"<<endl;
          cout<<"_____________________________________________________"<<endl;
          beverages(p);
          cout<<"enter your choice number"<<endl;
          break;
      }

      cout<<"enter new price which you want for keep of your product"<<endl;
      int rs;
      cin>>rs;
      pr[i-1][j-1]=rs;
      if(pr[i-1][j-1]==rs){
          cout<<"price successfully updated"<<endl;
      }
  
}
void purchase_table(price p){
    cout<<"select number of the thing which you want to modify"<<endl;
    cout<<"______________________________________________________________"<<endl;
    cout<<"    Main Menu"<<endl;
    cout<<"______________________________________________________________"<<endl<<endl;
    cout<<"(1)  Fruits"<<endl;
    cout<<"(2)  Vegetables"<<endl;
    cout<<"(3)  Dairy_items"<<endl;
    cout<<"(4)  Daal_items"<<endl;
    cout<<"(5)  Daily_useful_items"<<endl;
    cout<<"(6)  Handwash"<<endl;
    cout<<"(7)  Beverages"<<endl;
}
void fruits(price p){
    cout<<"\n";
    cout<<"(1)      Apple           "<<p.get_price(0,0)<<endl;
    cout<<"(2)      Banana          "<<p.get_price(0,1)<<endl;
    cout<<"(3)      Orange          "<<p.get_price(0,2)<<endl;
    cout<<"(4)      Chikoo          "<<p.get_price(0,3)<<endl;
    cout<<"(5)     Watermelon       "<<p.get_price(0,4)<<endl;
    cout<<"(6)      Grapes          "<<p.get_price(0,5)<<endl;
    
}
void vegetables(price p){
    cout<<"\n";
    cout<<"(1)      Potato         "<<p.get_price(1,0)<<endl;
    cout<<"(2)    Ladyfinger       "<<p.get_price(1,1)<<endl;
    cout<<"(3)      Tomato         "<<p.get_price(1,2)<<endl;
    cout<<"(4)     Carrot          "<<p.get_price(1,3)<<endl;
    cout<<"(5)     Cabbage         "<<p.get_price(1,4)<<endl;
    cout<<"(6)      Onion          "<<p.get_price(1,5)<<endl;
    
}
void dairy(price p){
    cout<<"\n";
    cout<<"(1)      Milk          "<<p.get_price(2,0)<<endl;
    cout<<"(2)     Cheese         "<<p.get_price(2,1)<<endl;
    cout<<"(3)     Butter         "<<p.get_price(2,2)<<endl;
    cout<<"(4)    Buttermilk      "<<p.get_price(2,3)<<endl;
    cout<<"(5)    Ice-cream       "<<p.get_price(2,4)<<endl;
    cout<<"(6)     Yogurt         "<<p.get_price(2,5)<<endl;
    
}
void daal(price p){
    cout<<"\n";
    cout<<"(1)     Urad-daal      "<<p.get_price(3,0)<<endl;
    cout<<"(2)     Chana-daal     "<<p.get_price(3,1)<<endl;
    cout<<"(3)     Moong-daal     "<<p.get_price(3,2)<<endl;
    cout<<"(4)     Masoor-daal    "<<p.get_price(3,3)<<endl;
    cout<<"(5)     Tuvar-daal     "<<p.get_price(3,4)<<endl;
    cout<<"(6)       Rice         "<<p.get_price(3,5)<<endl;
    cout<<"(7)     Kala-chana     "<<p.get_price(3,6)<<endl;
    cout<<"(8)     Kabuli-chana   "<<p.get_price(3,7)<<endl;
    
}
void daily_things(price p){
    cout<<"\n";
    cout<<"(1)      Broom         "<<p.get_price(4,0)<<endl;
    cout<<"(2)     Dustbin        "<<p.get_price(4,1)<<endl;
    cout<<"(3)      Bucket        "<<p.get_price(4,2)<<endl;
    cout<<"(4)       Mug          "<<p.get_price(4,3)<<endl;
    cout<<"(5)    Tube-light      "<<p.get_price(4,4)<<endl;
    cout<<"(6)       Bulb         "<<p.get_price(4,5)<<endl;
    cout<<"(7)       Mop          "<<p.get_price(4,6)<<endl;
    
}
void daily_soap_items(price p){
    cout<<"\n";
    cout<<"(1)    Bathing soaps  "<<p.get_price(5,0)<<endl;
    cout<<"(2)    Washing soaps  "<<p.get_price(5,1)<<endl;
    cout<<"(3)     Detergent     "<<p.get_price(5,2)<<endl;
    cout<<"(4)     Handwash      "<<p.get_price(5,3)<<endl;
    
}
void beverages(price p){
    cout<<"\n";
    cout<<"(1)     Water         "<<p.get_price(6,0)<<endl;
    cout<<"(2)    Coca cola      "<<p.get_price(6,1)<<endl;
    cout<<"(3)     Sprite        "<<p.get_price(6,2)<<endl;
    cout<<"(4)    Thumbs-up      "<<p.get_price(6,3)<<endl;
    cout<<"(5)     Wine          "<<p.get_price(6,4)<<endl;
    cout<<"(6)     Beer          "<<p.get_price(6,5)<<endl;
}
// Function prototypes
void display_purchase(Groccery_list*,Customer_details*,price);
void display_purchase_table(Groccery_list&, int , price);
void display_fruits(Groccery_list&, int,price);
void display_vegetables(Groccery_list&, int,price);
void display_dairy_items(Groccery_list&, int,price);
void display_daal_items(Groccery_list&, int,price);
void display_soaps(Groccery_list&, int ,price);
void display_daily_items(Groccery_list&, int ,price);
void display_beverages(Groccery_list&, int, price);
int allocate_customer_basket();


// Main function
int main() {
    Groccery_list p[10];
    Customer_details customers[10];
     string input_password;
    cout << "HELLO SIR!!!" << endl;
    cout << "WELCOME TO GROCERY STORE!!!" << endl;
    cout << "HOW CAN I HELP YOU SIR?" << endl;
    cout<<"please press enter to continue..."<<endl<<endl;
    getchar();
    system("cls");
    price p1;
    while(true){
        cout<<"(1)  purchase"<<endl;
        cout<<"(2)  change_price"<<endl;
        cout<<"(3)  Exit"<<endl;
        cout<<"select the operation number you want to do"<<endl;
        int tmp;
        char ch;
        cin>>tmp;
        system("cls");
        if(tmp==3){
            break;
        }
        switch(tmp){
            case 1:
            display_purchase(p,customers,p1);
            break;
            case 2:
            p1.change_price(p1);
            break;
            default:
            cout<<"please enter valid number"<<endl;
        }
        
    }
    return 0;
}
void display_purchase(Groccery_list *p,Customer_details *customers,price q){
    
    
    while (true) {
        cout<<"(1)  continue"<<endl;
        cout<<"(2)  Back"<<endl;
        int k;
        cout<<"enter choice:-"<<endl;
        cin>>k;
        if(k==2){
            return;
        }
        else{
        cout << "Please enter 0 if you are a new customer, or if you are an existing customer, enter 1:" << endl;
        
        int customer;
        cin >> customer;
        system("cls"); 
        
        int basket_id;
        string name,address,mobile_no;
        if (customer == 0) {
            cout << "Please enter your name: ";
            getline(cin >> ws,name);
            cout << "Please enter your address: ";
            getline(cin >> ws,address);
            cout << "Please enter your mobile number: ";
            getline(cin >> ws,mobile_no);
            basket_id = allocate_customer_basket();
            cout << "Your basket number is: " << basket_id << endl;
            customers[basket_id]=Customer_details(name,address,mobile_no);
        } else if (customer == 1) {
            cout << "Enter your basket number: ";
            cin >> basket_id;
            if(basket_available[basket_id]==true){
                cout<<"enter valid id because it not in our records"<<endl;
                continue;
            }
            system("cls"); 
        } else {
            cout << "Invalid choice. Please enter either 0 or 1." << endl;
            continue; 
        }

            cout << "PLEASE ENTER YOUR CHOICE FROM THE BELOW TABLE:" << endl;
            cout << "___________________________________________" << endl;
            cout << "(1) Purchase" << endl;
            cout << "(2) Delete record" << endl;
            cout << "(3) Update record"<<endl;
            cout << "(4) Bill" << endl;
            cout << "(5) Back" << endl;
            cout << "___________________________________________" << endl;
            cout << "Enter your choice number from the above table: ";
            int choice;
            cin >> choice;
            system("cls"); 
            if(choice==5){
                break;
            }
            switch (choice) {
                case 1:
                    display_purchase_table(p[basket_id], basket_id, q);
                    break;
                case 2:
                    p[basket_id].delete_record(basket_id);
                    break;
                case 3:
                    p[basket_id].update_record(basket_id);
                    break;
                case 4:
                    cout << "TOTAL BILL: " << endl;
                    customers[basket_id].display();
                    p[basket_id].print(basket_id);
                    cout << endl<<endl;
                    cout<<"\n\nEnter 0 if you want to pay bills and exit or press 1 if you want to continue your shoppings :- ";
                    int tmp;
                    cin>>tmp;
                    if(tmp==0){
                        system("cls");
                        cout << "THANKS FOR VISITING SIR! HAVE A NICE DAY!!!" << endl;
                        p[basket_id].deallocate(basket_id);
                        basket_available[basket_id] = true; 
                        
                    }
                    
                    break;
                default:
                    cout << "PLEASE ENTER A VALID NUMBER SIR." << endl;
            }
        }
        }
}
int allocate_customer_basket() {
    int id;
    while (true) {
        cout << "Please select your basket from the below table:" << endl;
        for (int i = 0; i < 10; i++) {
            if (basket_available[i]) {
                cout << i << " ";
            }
        }
        cout << endl;
        cin >> id;
        if (id >= 0 && id < 10 && basket_available[id]) {
            basket_available[id] = false;
            return id;
        } else {
            cout << "Enter a valid and available basket number from the table." << endl;
        }
    }
}


void display_purchase_table(Groccery_list& shopping_list,int id,price p) {
    while (1) {
     cout << "please select number of item what you want :- " << endl;
    cout << "___________________________________________" << endl;
    purchase_table(p);    
    cout<<"(8)    BACK"<<endl;
    cout<<"___________________________________________"<<endl;
   
     cout<<"\n\n";
     cout<<"please enter your REQUIREMENT number :- "<<endl;
     int prince;
     cin>>prince;
     system("cls");
     if(prince==8){
         return;
     }
     switch(prince){
         case 1:
               display_fruits(shopping_list,id,p);
                break;
        case 2:
               display_vegetables(shopping_list,id,p);
               break;
        case 3:
               display_dairy_items(shopping_list,id,p);
               break;
        case 4:
              display_daal_items(shopping_list,id,p);
              break;
        case 5:
              display_daily_items(shopping_list,id,p);
              break;
       case 6:
             display_soaps(shopping_list,id,p);
             break;
        case 7:
             display_beverages(shopping_list,id,p);
        case 8:
             return;
              
       default:
              cout<<"PLEASE ENTER VALID NUMBER SIR :- "<<endl;
              break;

  
        }
    }
}

void display_fruits(Groccery_list& shopping_list , int id,price p) {
    while (1) {
        cout << "which fruit do you want sir ?" << endl;
    cout<<"______________________________________________________________"<<endl;
    cout<<"         FRUITS"<<endl;
    cout<<"______________________________________________________________"<<endl;
  
    cout << "number     name       price(per kg.)" << endl;
    fruits(p);
    cout << "(7)       Back       " << endl;
    cout << "please enter your requirement number " << endl;
        
        int select;
        cin >> select;
        double quantity;
        if (select == 7) {
            system("cls");
            return;
        }
         cout << "How many kg's you want sir?" << endl;
                cin >> quantity;
        switch (select) {
            case 1:
                shopping_list.add_item("apple", p.get_price(0,0) , quantity,id);
                break;

            case 2:
                shopping_list.add_item("banana",p.get_price(0,1) , quantity,id);
                break;
            case 3:
                shopping_list.add_item("orange", p.get_price(0,2) , quantity,id);
                break;
            case 4:
                shopping_list.add_item("chikoo", p.get_price(0,3) , quantity,id);
                break;
            case 5:
                shopping_list.add_item("watermelon", p.get_price(0,4) , quantity,id);
                break;
            case 6:
                shopping_list.add_item("grapes", p.get_price(0,5) , quantity,id);
                break;

            case 7:
                // Exit the function
                return;

            default:
                cout << "Invalid option selected." << endl;
        }
        system("cls");
    }
}
void display_vegetables(Groccery_list& shopping_list,int id,price p){
    while (1) {
        cout << "which vegetable do you want sir ?" << endl;
    cout<<"______________________________________________________________"<<endl;
    cout<<"         VEGETABLES"<<endl;
    cout<<"______________________________________________________________"<<endl;
    cout << "number     name       price(per kg.)" << endl;
    cout << "___________________________________________" << endl;
    vegetables(p);
    cout << "(7)      Back       " << endl;
    cout << "please enter your requirement number " << endl;
    int select;
        cin >> select;
        double quantity;
        if (select == 7) {
            system("cls");
            return;
        }
        cout << "How many kg's you want sir?" << endl;
        cin >> quantity;
        switch (select) {
            case 1:
                shopping_list.add_item("potato", p.get_price(1,0) , quantity,id);
                break;

            case 2:
                shopping_list.add_item("ladyfinger",p.get_price(1,1) , quantity,id);
                break;
            case 3:
                shopping_list.add_item("tomato",p.get_price(1,2)  , quantity,id);
                break;
            case 4:
                shopping_list.add_item("carrot", p.get_price(1,3) , quantity,id);
                break;
            case 5:
                shopping_list.add_item("cabbage", p.get_price(1,4), quantity,id);
                break;
            case 6:
                shopping_list.add_item("onion", p.get_price(1,5) , quantity,id);
                break;

            case 7:
                // Exit the function
                return;
          default:
                cout << "Invalid option selected." << endl;
                break;
        }
        system("cls");
    }
}
void display_dairy_items(Groccery_list &shopping_list , int id,price p){
    while (1) {
        cout << "which item do you want sir ?" << endl;
    cout<<"______________________________________________________________"<<endl;
    cout<<"         Dairy Items"<<endl;
    cout<<"______________________________________________________________"<<endl;
    cout << "number     name       price(per packet.)" << endl;
    cout << "___________________________________________" << endl;
    dairy(p);
    cout << "(7)      Back       " << endl;
    cout << "please enter your requirement number " << endl;
    int select;
        cin >> select;
        int quantity;
        if (select == 7) {
            system("cls");
            return;
        }
         cout << "How many packet's you want sir?" << endl;
        cin >> quantity;
        switch (select) {
            case 1:
                shopping_list.add_item("milk", p.get_price(2,0) , quantity,id);
                break;

            case 2:
                shopping_list.add_item("cheese",p.get_price(2,1), quantity,id);
                break;
            case 3:
                shopping_list.add_item("butter",p.get_price(2,2) , quantity,id);
                break;
            case 4:
                shopping_list.add_item("buttermilk", p.get_price(2,3) , quantity,id);
                break;
            case 5:
                shopping_list.add_item("ice-cream", p.get_price(2,4), quantity,id);
                break;
            case 6:
                shopping_list.add_item("yogurt",p.get_price(2,5), quantity,id);
                break;
            case 7:
                // Exit the function
                return;
             default:
                cout << "Invalid option selected." << endl;
        }
        system("cls");
    }
            
}    
void display_daal_items(Groccery_list &shopping_list , int id,price p){
    while (1) {
        cout << "which item do you want sir ?" << endl;
    cout<<"______________________________________________________________"<<endl;
    cout<<"         DAALS"<<endl;
    cout<<"______________________________________________________________"<<endl;
    cout << "number     name       price(per packet.)" << endl;
    cout << "___________________________________________" << endl;
    daal(p);
    cout << "(9)      Back       " << endl;
    cout << "please enter your requirement number " << endl;
    int select;
        cin >> select;
        double quantity;
        if (select == 9) {
            system("cls");
            return;
        }
        cout << "How many kg's you want sir?" << endl;
        cin >> quantity;
        switch (select) {
            case 1:
                shopping_list.add_item("urad-daal",p.get_price(3,0) , quantity,id);
                break;

            case 2:
                shopping_list.add_item("chana-daal", p.get_price(3,1) , quantity,id);
                break;
            case 3:
                shopping_list.add_item("moong-daal",p.get_price(3,2) , quantity,id);
                break;
            case 4:
                shopping_list.add_item("masoor-daal", p.get_price(3,3) , quantity,id);
                break;
            case 5:
                shopping_list.add_item("tuvar-daal", p.get_price(3,4) , quantity,id);
                break;
            case 6:
                shopping_list.add_item("Rise",p.get_price(3,5) , quantity,id);
                break;
            case 7:
                shopping_list.add_item("kala-chana", p.get_price(3,6) , quantity,id);
                break;
            case 8:
                shopping_list.add_item("kabuli-chana",p.get_price(3,7), quantity,id);
                break;
            case 9:
                // Exit the function
                return;
             default:
                cout << "Invalid option selected." << endl;
        }
        system("cls");
        
    }
            
}
void display_daily_items(Groccery_list& shopping_list,int id,price p){
    while(1){
        cout << "which item do you want sir ?" << endl;
    cout<<"______________________________________________________________"<<endl;
    cout<<"         Daily Items"<<endl;
    cout<<"______________________________________________________________"<<endl;
    cout << "number     name       price(per packet.)" << endl;
    cout << "___________________________________________" << endl;
    daily_things(p);
    cout << "(8)       Back           "  << endl;
    cout << "___________________________________________" << endl;
    cout<<"enter your choice from above table"<<endl;
    int select;
    cin>>select;
    if(select==8){
        system("cls");
        return;
    }
    int quantity;
     cout<<"how many bottles do you want ?"<<endl;
     cin>>quantity;
    
    switch(select){
        case 1:
            shopping_list.add_item("broom",p.get_price(4,0),quantity,id);
            break;
        case 2:
            shopping_list.add_item("dustbin",p.get_price(4,1),quantity,id);
            break;
        case 3:
            shopping_list.add_item("bucket",p.get_price(4,2) ,quantity,id);
            break;
        case 4:
            shopping_list.add_item("mug",p.get_price(4,3) ,quantity,id);
            break;
        case 5:
            shopping_list.add_item("tubelight",p.get_price(4,4),quantity,id);
            break;
        case 6:
            shopping_list.add_item("bulb",p.get_price(4,5),quantity,id);
            break;
        case 7:
            shopping_list.add_item("bottle",p.get_price(4,6),quantity,id);
            break;
        default:
            cout<<"please enter valid number "<<endl;
        }
        system("cls");
    }
    
    
}
void display_soaps(Groccery_list &shopping_list , int id,price p){
    while(1){
    cout<<"______________________________________________________________"<<endl;
    cout<<"         Soaps"<<endl;
    cout<<"______________________________________________________________"<<endl;
    cout << "number     name       price(per piece)" << endl;
    cout << "___________________________________________" << endl;
    daily_soap_items(p);
     cout << "(5)      Back        " << endl;
    cout << "___________________________________________" << endl;
   
    cout<<"enter your choice from the above table "<<endl;
    int choice;
    int quantity;
    cin>>choice;
    if(choice==5){
        system("cls");
        return;
    }
    cout<<"enter how many soaps you want ?"<<endl;
        cin>>quantity;
    switch(choice){
        case 1:
        shopping_list.add_item("bathingsoap",p.get_price(5,0) ,quantity,id);
        break;
         case 2:
        shopping_list.add_item("washingsoap",p.get_price(5,1) ,quantity,id);
        break;
         case 3:
        shopping_list.add_item("detergent",p.get_price(5,2),quantity,id);
        break;
         case 4:
        shopping_list.add_item("handwash",p.get_price(5,3),quantity,id);
        break;
        default:
        cout<<"please enter valid option"<<endl;
        break;
    }
    system("cls");
    }
}
void display_beverages(Groccery_list& shopping_list,int id,price p){
    while (1) {
        cout << "which beverage do you want sir ?" << endl;
    cout<<"______________________________________________________________"<<endl;
    cout<<"         Beverages"<<endl;
    cout<<"______________________________________________________________"<<endl;
    cout << "number     name       price(per kg.)" << endl;
    cout << "___________________________________________" << endl;
    beverages(p);
    cout << "(7)      Back       " << endl;
    cout << "please enter your requirement number " << endl;
    int select;
        cin >> select;
        int quantity;
        if (select == 7) {
            system("cls");
            return;
        }
        cout << "How many bottles's you want sir?" << endl;
        cin >> quantity;
        switch (select) {
            case 1:
                shopping_list.add_item("water", p.get_price(6,0) , quantity,id);
                break;

            case 2:
                shopping_list.add_item("coca-cola",p.get_price(6,1) , quantity,id);
                break;
            case 3:
                shopping_list.add_item("sprite",p.get_price(6,2)  , quantity,id);
                break;
            case 4:
                shopping_list.add_item("thumbs-up", p.get_price(6,3) , quantity,id);
                break;
            case 5:
                shopping_list.add_item("wine", p.get_price(6,4), quantity,id);
                break;
            case 6:
                shopping_list.add_item("beer", p.get_price(6,5) , quantity,id);
                break;

            case 7:
                // Exit the function
                return;
          default:
                cout << "Invalid option selected." << endl;
                break;
        }
        system("cls");
    }
}