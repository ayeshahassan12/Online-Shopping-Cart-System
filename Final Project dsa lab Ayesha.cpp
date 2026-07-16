#include <iostream>
#include <string>       // string data type use karne k liye
using namespace std;    
 
// STRUCT 1: Product
// Yeh ek "Node" hai jo Linked List mein use hoga
struct Product {
    string name;        
    float price;         
    int quantity;      
    Product* next;        // pointer jo agle product ka address store karega (Linked List k liye)
};
 
// STRUCT 2: Order
// Yeh Queue mein use hoga (orders FIFO order mein process hongy)
struct Order {
    int itemCount;          // is order mein kitnay items thay
    float totalAmount;      
    Order* next;             // agle order ka pointer (Queue Linked List se bana rahy hain)
};
// CLASS: ShoppingCart
// Saara system isi class k andar handle hoga
class ShoppingCart {
private:
    Product* head;          // Linked List ka starting point (head pointer)
    int cartCount;            // cart mein kitnay products hain unka counter
 
    // ---------- QUEUE for Orders ----------
    Order* front;        // Queue ka front pointer (sab se pehlay wala order)
    Order* rear;          // Queue ka rear pointer (sab se akhri wala order)
 
    // ---------- ARRAY for Sorting ----------
    // Sorting k waqt hum linked list ko temporarily array mein copy karengy
    Product tempArray[50];   // sorting k liye temporary array
    int arraySize;             // is array mein kitnay elements hain
 
public:
 
    // ---------- Constructor ----------
    // Jab bhi ShoppingCart ka object banega yeh function automatically chalega
    ShoppingCart() {
        head = NULL;          // shuru mein linked list khali hai isliye head NULL hai
        cartCount = 0;          // shuru mein 0 products hain
        front = NULL;              // shuru mein queue khali hai
        rear = NULL;                 // shuru mein queue khali hai
        arraySize = 0;                 // shuru mein array khali hai
    }
 
    // FUNCTION 1: Add Product to Cart (Linked List Insertion)
    void addProduct(string pname, float pprice, int pqty) {
        // ek naya product (node) banaya ja raha hai heap memory mein
        Product* newProduct = new Product();
        newProduct->name = pname;          // naye product ka naam set kiya
        newProduct->price = pprice;          // naye product ka price set kiya
        newProduct->quantity = pqty;           // naye product ki quantity set ki
        newProduct->next = NULL;                 // abhi yeh akhri product hai isliye next NULL hai
 
        // agar cart pehlay se khali hai (head NULL hai)
        if (head == NULL) {
            head = newProduct;       // toh yehi naya product head bun jayega
        }
        else {
            // agar cart mein pehlay se products hain toh akhir tak jana hoga
            Product* temp = head;          // temp pointer ko head se start kiya
            while (temp->next != NULL) {     // jab tak akhri node nahi milti
                temp = temp->next;             // agla node pe move ho rahy hain
            }
            temp->next = newProduct;            // akhri node k next mein naya product joar diya
        }
        cartCount++;        // total product count ko 1 se barhaya
        cout << "Product Added Successfully: " << pname << endl;   // confirmation message
    }
 
    // FUNCTION 2: Remove Product (Linked List Deletion)
    void removeProduct(string pname) {
        Product* temp = head;          // current node track karne k liye
        Product* prev = NULL;            // pichli node track karne k liye (delete karne k liye zaruri)
 
        // jab tak end nahi aata aur naam match nahi hota dhondtay rahingy
        while (temp != NULL && temp->name != pname) {
            prev = temp;          // prev ko current pe move kiya
            temp = temp->next;      // temp ko agli node pe move kiya
        }
 
        // agar product mila hi nahi (temp NULL ho gaya)
        if (temp == NULL) {
            cout << "Product not found in cart!" << endl;    // error message
            return;        // function se bahar nikal jao
        }
 
        // agar product head pe hi mil gaya (sab se pehlay wala)
        if (prev == NULL) {
            head = temp->next;     // head ko agli node pe shift kar diya
        }
        else {
            prev->next = temp->next;   // prev ko temp k next se connect kar diya (temp ko bypass kiya)
        }
 
        // ---------- Product Delete Ho Raha Hai ----------
        cout << "Product Removed: " << pname << endl;   // confirmation
 
        delete temp;       // temp node ki memory free kar di (memory leak avoid karne k liye)
        cartCount--;          // total count 1 se kam kar diya
    }
 
    // FUNCTION 3: View Cart (Linked List Traversal)
      void viewCart() {
        // agar cart khali hai
        if (head == NULL) {
            cout << "Your cart is empty!" << endl;    // message dikhaya
            return;        // function se bahar
        }
 
        cout << "\n========== YOUR CART ==========" << endl;   
        Product* temp = head;        // traversal k liye temp ko head se start kiya
        int i = 1;                       // serial number k liye counter
 
        // jab tak list khatam nahi hoti
        while (temp != NULL) {
            // har product ki detail print kar rahy hain
            cout << i << ". " << temp->name << " - Rs." << temp->price
                 << " x " << temp->quantity << " = Rs." << (temp->price * temp->quantity) << endl;
            temp = temp->next;      // agli node pe move
            i++;                       // counter barhaya
        }
        cout << "================================\n" << endl;  
    }
 
    // FUNCTION 4: Calculate Total Bill (Linked List Traversal)
       float calculateTotal() {
        float total = 0;            // total ko 0 se initialize kiya
        Product* temp = head;          // traversal k liye head se start
 
        // jab tak list khatam nahi hoti har product ka price add karingy
        while (temp != NULL) {
            total = total + (temp->price * temp->quantity);   // price * quantity add kiya total mein
            temp = temp->next;      // agli node pe move
        }
 
        return total;       // final total return kar diya
    }
    
    // FUNCTION 5: Place Order (Queue Enqueue)
    void placeOrder() {
        // agar cart hi khali hai toh order place nahi ho sakta
        if (head == NULL) {
            cout << "Cart is empty! Add products first." << endl;
            return;
        }
 
        float total = calculateTotal();    // pehlay total bill calculate kiya
 
        // naya order node bana rahy hain
        Order* newOrder = new Order();
        newOrder->itemCount = cartCount;        // kitnay items thay woh number seedha store kar diya
        newOrder->totalAmount = total;          // total amount set kiya
        newOrder->next = NULL;                     // yeh akhri order hai abhi k liye
 
        // ---------- QUEUE ENQUEUE (order ko queue k end mein add karna) ----------
        if (front == NULL) {
            // agar queue khali hai toh front aur rear dono yehi order bun jayengy
            front = newOrder;
            rear = newOrder;
        }
        else {
            // agar queue mein pehlay se orders hain toh end mein add karo
            rear->next = newOrder;     // purany rear k next mein naya order joara
            rear = newOrder;             // rear ko update kar k naya order bana diya
        }
 
        cout << "\nOrder Placed Successfully!" << endl;     // confirmation
        cout << "Total Amount: Rs." << total << endl;            // total dikhaya
 
        // cart ko khali kar rahy hain kyunke order place ho chuka hai
        head = NULL;       // linked list ko reset kar diya
        cartCount = 0;        // counter reset kiya
    }
 
    // ========================================================
    // FUNCTION 6: Process Next Order (Queue Dequeue)
    // ========================================================
    void processNextOrder() {
        // agar koi order hi nahi hai queue mein
        if (front == NULL) {
            cout << "No pending orders!" << endl;
            return;
        }
 
        // ---------- QUEUE DEQUEUE (front wala order nikalna - FIFO) ----------
        Order* temp = front;          // front wala order temp mein le liya
        cout << "\nProcessing Order: " << temp->itemCount << " items" << endl;    // detail dikhai
        cout << "Amount: Rs." << temp->totalAmount << endl;                  // amount dikhaya
 
        front = front->next;      // front ko agle order pe shift kar diya
 
        // agar front NULL ho gaya matlab queue ab khali hai
        if (front == NULL) {
            rear = NULL;       // toh rear ko bhi NULL kar do
        }
 
        delete temp;       // processed order ki memory free kar di
        cout << "Order Processed Successfully!\n" << endl;   // confirmation
    }
    
    // FUNCTION 7: Copy Linked List into Array (Sorting k liye zaruri)
    void copyToArray() {
        arraySize = 0;             // array size reset kiya
        Product* temp = head;          // traversal k liye head se start
 
        // linked list k har element ko array mein copy kar rahy hain
        while (temp != NULL) {
            tempArray[arraySize] = *temp;    // current product ko array mein copy kiya
            arraySize++;                          // array size barhaya
            temp = temp->next;                       // agli node pe move
        }
    }
    // FUNCTION 8: Bubble Sort (Price k hisab se sorting)
    void bubbleSort() {
        copyToArray();      // pehlay linked list ko array mein convert kiya
 
        // outer loop pure array ko baar baar scan karta hai
        for (int i = 0; i < arraySize - 1; i++) {
            // inner loop adjacent elements compare karta hai
            for (int j = 0; j < arraySize - i - 1; j++) {
                // agar pehla element dusray se bara hai toh swap karo (ascending order)
                if (tempArray[j].price > tempArray[j + 1].price) {
                    Product temp = tempArray[j];           // temp variable mein swap k liye store kiya
                    tempArray[j] = tempArray[j + 1];          // j wali jagah pe j+1 wala daal diya
                    tempArray[j + 1] = temp;                     // j+1 wali jagah pe purana j wala daal diya
                }
            }
        }
 
        cout << "\n--- Sorted by Bubble Sort (Price Low to High) ---" << endl;   // heading
        // sorted array ko print kar rahy hain
        for (int i = 0; i < arraySize; i++) {
            cout << (i + 1) << ". " << tempArray[i].name << " - Rs." << tempArray[i].price << endl;
        }
    }
    // FUNCTION 9: Quick Sort (Price k hisab se sorting - fast method)
    // Partition function quick sort ka helper hai
    int partition(int low, int high) {
        float pivot = tempArray[high].price;    // akhri element ko pivot bana liya
        int i = low - 1;                              // smaller element ka index track karne k liye
 
        // low se high-1 tak loop chalaya
        for (int j = low; j < high; j++) {
            // agar current element pivot se chota hai
            if (tempArray[j].price < pivot) {
                i++;        // i ko barhaya
                // swap kiya tempArray[i] aur tempArray[j]
                Product temp = tempArray[i];
                tempArray[i] = tempArray[j];
                tempArray[j] = temp;
            }
        }
        // pivot ko sahi jagah pe rakhny k liye swap kiya
        Product temp = tempArray[i + 1];
        tempArray[i + 1] = tempArray[high];
        tempArray[high] = temp;
 
        return (i + 1);     // pivot ki final position return ki
    }
 
    // Quick sort recursive function hai (khud ko bar bar call karta hai)
    void quickSortHelper(int low, int high) {
        // agar low high se chota hai tabhi sort karna hai
        if (low < high) {
            int pi = partition(low, high);    // partition index nikala
 
            quickSortHelper(low, pi - 1);       // left half ko sort kiya (recursive call)
            quickSortHelper(pi + 1, high);        // right half ko sort kiya (recursive call)
        }
    }
 
    // yeh main function hai jo user call karega
    void quickSort() {
        copyToArray();      // pehlay linked list ko array mein convert kiya
        quickSortHelper(0, arraySize - 1);    // helper function ko call kiya pure array k liye
 
        cout << "\n--- Sorted by Quick Sort (Price Low to High) ---" << endl;   // heading
        // sorted array print kiya
        for (int i = 0; i < arraySize; i++) {
            cout << (i + 1) << ". " << tempArray[i].name << " - Rs." << tempArray[i].price << endl;
        }
    }
    // FUNCTION 10: Compare Sorting Algorithms (Comparative Analysis)
    void compareSorting() {
        // agar cart khali hai toh compare karne k liye kuch nahi hai
        if (head == NULL) {
            cout << "Cart is empty! Add products to compare sorting." << endl;
            return;
        }
 
        cout << "\n========== SORTING COMPARISON ==========" << endl;   // heading
 
        bubbleSort();      // pehlay bubble sort dikhaya
        quickSort();          // phir quick sort dikhaya
 
        // dono ki complexity table print ki
        cout << "\n--- Time Complexity Table ---" << endl;
        cout << "Bubble Sort : Worst Case O(n^2)   | Best for SMALL data" << endl;
        cout << "Quick Sort  : Average Case O(n log n) | Best for LARGE data" << endl;
        cout << "==========================================\n" << endl;
    }
 
    // FUNCTION 11: Search Product (Linked List Linear Search)
    void searchProduct(string pname) {
        Product* temp = head;          // traversal k liye head se start
        bool found = false;               // flag jo batayega product mila ya nahi
 
        // jab tak list khatam nahi hoti dhondtay rahingy
        while (temp != NULL) {
            // agar naam match ho gaya
            if (temp->name == pname) {
                cout << "Product Found: " << temp->name << " - Rs." << temp->price
                     << " x " << temp->quantity << endl;    // detail print ki
                found = true;          // flag true kar diya
                break;                    // loop se bahar nikal gaye kyunke mil gaya
            }
            temp = temp->next;      // agli node pe move
        }
 
        // agar pure list mein nahi mila
        if (!found) {
            cout << "Product not found in cart!" << endl;
        }
    }
};
// MAIN FUNCTION - Yahan se program shuru hota hai
int main() {
    ShoppingCart cart;      // ShoppingCart class ka object bana diya
    int choice;              
    do {
        // ---------- MENU PRINT KARNA ----------
        cout << "\n========================================" << endl;
        cout << "     ONLINE SHOPPING CART SYSTEM" << endl;
        cout << "========================================" << endl;
        cout << "1. Add Product to Cart" << endl;
        cout << "2. Remove Product from Cart" << endl;
        cout << "3. View Cart" << endl;
        cout << "4. View Total Bill" << endl;
        cout << "5. Place Order" << endl;
        cout << "6. Process Next Order" << endl;
        cout << "7. Search Product" << endl;
        cout << "8. Sort Products by Price (Bubble Sort)" << endl;
        cout << "9. Sort Products by Price (Quick Sort)" << endl;
        cout << "10. Compare Sorting Algorithms" << endl;
        cout << "0. Exit" << endl;
        cout << "========================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;         // user se choice li
 
        // ---------- CHOICE K HISAB SE FUNCTION CALL KARNA ----------
        if (choice == 1) {
            string name;       // product ka naam store karne k liye variable
            float price;          // product ka price store karne k liye variable
            int qty;                 // product ki quantity store karne k liye variable
 
            cout << "Enter Product Name: ";
            cin.ignore();            
            getline(cin, name);    
            cout << "Enter Price: ";
            cin >> price;           
            cout << "Enter Quantity: ";
            cin >> qty;               
 
            cart.addProduct(name, price, qty);    // function call kiya product add karne k liye
        }
        else if (choice == 2) {
            string name;       // jis product ko remove karna hai uska naam
            cout << "Enter Product Name to Remove: ";
            cin.ignore();
            getline(cin, name);
            cart.removeProduct(name);     // function call kiya remove karne k liye
        }
        else if (choice == 3) {
            cart.viewCart();          // cart dikhany wala function call kiya
        }
        else if (choice == 4) {
            // total bill nikal k print kiya
            cout << "Total Bill: Rs." << cart.calculateTotal() << endl;
        }
        else if (choice == 5) {
            cart.placeOrder();          // order place karne wala function call kiya
        }
        else if (choice == 6) {
            cart.processNextOrder();     // queue se order process karne wala function
        }
        else if (choice == 7) {
            string name;       // jis product ko search karna hai uska naam
            cout << "Enter Product Name to Search: ";
            cin.ignore();
            getline(cin, name);
            cart.searchProduct(name);     // search function call kiya
        }
        else if (choice == 8) {
            cart.bubbleSort();      // bubble sort function call kiya
        }
        else if (choice == 9) {
            cart.quickSort();          // quick sort function call kiya
        }
        else if (choice == 10) {
            cart.compareSorting();      // dono sorting compare karne wala function
        }
        else if (choice != 0) {
            // agar invalid number dala
            cout << "Invalid Choice! Try Again." << endl;
        }
 
    } while (choice != 0);     // jab tak choice 0 nahi hoti loop chalta rahega
 
    cout << "\nThank you for using Online Shopping Cart System!" << endl;   // exit message
    return 0;        // program successfully end ho gaya
}

