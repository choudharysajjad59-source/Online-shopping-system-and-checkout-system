#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ====================================================
//  DEMONSTRATION OF: 1D ARRAYS
//  Product names and prices stored in arrays
// ====================================================
string productNames[8] = {"T-Shirt", "Jeans", "Shoes", "Watch",
                          "Handbag", "Headphones", "Mobile Cover", "Perfume"};
double productPrices[8] = {1200, 3500, 5000, 2500, 4200, 3000, 700, 2800};

// Cart arrays to store user selections
int cartItems[50];
int cartQty[50];
int totalCartItems = 0;

// Global user data
string userName;
string userEmail;
string userCity;
int customerType;  // 1 = New Customer, 2 = Returning Customer
int paymentMethod; // 1 = Cash on Delivery, 2 = Debit/Credit Card

// ====================================================
//  DEMONSTRATION OF: FUNCTIONS (declarations)
// ====================================================
void   registerUser();
void   displayProducts();
void   addToCart();
double calculateProductTotal();
double calculateGST(double productTotal);
double calculateDeliveryCharges();
double calculateCustomerDiscount(double productTotal);
double calculateOrderValueDiscount(double productTotal);
double calculatePaymentCharges(double amount);
void   displayCheckoutBill();
void   displayUserDetails();

// ====================================================
//  FUNCTION 1: Register User
// ====================================================
void registerUser() {
    cout << endl << "========== USER REGISTRATION ==========" << endl;
    cout << "Enter User Name   : ";
    cin.ignore();
    getline(cin, userName);

    cout << "Enter Email       : ";
    getline(cin, userEmail);

    cout << "Enter City        : ";
    getline(cin, userCity);

    cout << "Customer Type" << endl;
    cout << "  1 - New Customer" << endl;
    cout << "  2 - Returning Customer" << endl;
    cout << "Enter choice      : ";
    cin >> customerType;

    // DEMONSTRATION OF: LOOP (input validation)
    while (customerType < 1 || customerType > 2) {
        cout << "Invalid. Enter 1 or 2 : ";
        cin >> customerType;
    }

    cout << endl << "Registration Done! Welcome, " << userName << "." << endl;
    cout << "========================================" << endl;
}

// ====================================================
//  FUNCTION 2: Display Products
// ====================================================
void displayProducts() {
    cout << endl << "============ PRODUCT LIST ============" << endl;
    cout << left << setw(5)  << "No."
         << setw(18) << "Product"
         << "Price" << endl;
    cout << "-------------------------------------" << endl;

    // DEMONSTRATION OF: LOOP + 1D ARRAY
    for (int i = 0; i < 8; i++) {
        cout << left << setw(5)  << i + 1
             << setw(18) << productNames[i]
             << "Rs. " << productPrices[i] << endl;
    }
    cout << "=====================================" << endl;
}

// ====================================================
//  FUNCTION 3: Add Products to Cart
// ====================================================
void addToCart() {
    int productNo, qty;
    char more;

    cout << endl << "--- Add to Cart ---" << endl;

    // DEMONSTRATION OF: LOOP (do-while to keep adding items)
    do {
        displayProducts();
        cout << "Enter Product Number (1-8) : ";
        cin >> productNo;

        // DEMONSTRATION OF: CONDITION (validate product number)
        while (productNo < 1 || productNo > 8) {
            cout << "Invalid. Enter 1 to 8     : ";
            cin >> productNo;
        }

        cout << "Enter Quantity            : ";
        cin >> qty;

        // DEMONSTRATION OF: CONDITION (validate quantity)
        while (qty < 1) {
            cout << "Quantity must be >= 1     : ";
            cin >> qty;
        }

        // DEMONSTRATION OF: 1D ARRAY (store in cart arrays)
        cartItems[totalCartItems] = productNo - 1;
        cartQty[totalCartItems]   = qty;
        totalCartItems++;

        cout << qty << "x " << productNames[productNo - 1] << " added to cart!" << endl;
        cout << "Add more items? (y/n)     : ";
        cin >> more;

    } while (more == 'y' || more == 'Y');

    cout << "Cart updated successfully!" << endl;
}

// ====================================================
//  FUNCTION 4: Calculate Product Total
// ====================================================
double calculateProductTotal() {
    double total = 0.0;

    // DEMONSTRATION OF: LOOP + 1D ARRAY
    for (int i = 0; i < totalCartItems; i++) {
        total += productPrices[cartItems[i]] * cartQty[i];
    }
    return total;
}

// ====================================================
//  FUNCTION 5: Calculate GST (17%)
// ====================================================
double calculateGST(double productTotal) {
    return productTotal * 0.17;
}

// ====================================================
//  FUNCTION 6: Calculate Delivery Charges
// ====================================================
double calculateDeliveryCharges() {
    // DEMONSTRATION OF: CONDITION (city-based delivery charges)
    if (userCity == "Lahore"    || userCity == "lahore"    ||
        userCity == "Karachi"   || userCity == "karachi"   ||
        userCity == "Islamabad" || userCity == "islamabad") {
        return 250.0;
    } else {
        return 500.0;
    }
}

// ====================================================
//  FUNCTION 7: Calculate Customer Discount
// ====================================================
double calculateCustomerDiscount(double productTotal) {
    // DEMONSTRATION OF: CONDITION (new vs returning customer)
    if (customerType == 1) {
        return productTotal * 0.05;  // New customer = 5%
    } else {
        return productTotal * 0.10;  // Returning customer = 10%
    }
}

// ====================================================
//  FUNCTION 8: Calculate Order Value Discount
// ====================================================
double calculateOrderValueDiscount(double productTotal) {
    // DEMONSTRATION OF: CONDITIONS (slab-based discount)
    if (productTotal >= 5000 && productTotal <= 10000) {
        return productTotal * 0.05;  // 5% discount
    } else if (productTotal > 10000) {
        return productTotal * 0.12;  // 12% discount
    } else {
        return 0.0;                  // No discount below Rs. 5000
    }
}

// ====================================================
//  FUNCTION 9: Calculate Payment Charges
// ====================================================
double calculatePaymentCharges(double amount) {
    // DEMONSTRATION OF: CONDITION (card payment adds 2.5% fee)
    if (paymentMethod == 2) {
        return amount * 0.025;
    } else {
        return 0.0;
    }
}

// ====================================================
//  FUNCTION 10: Display Checkout Bill
// ====================================================
void displayCheckoutBill() {
    // DEMONSTRATION OF: CONDITION (check if cart is empty)
    if (totalCartItems == 0) {
        cout << endl << "Cart is empty. Please add products first." << endl;
        return;
    }

    // Ask payment method
    cout << endl << "Select Payment Method" << endl;
    cout << "  1 - Cash on Delivery" << endl;
    cout << "  2 - Debit/Credit Card" << endl;
    cout << "Enter choice : ";
    cin >> paymentMethod;

    // DEMONSTRATION OF: LOOP (input validation)
    while (paymentMethod < 1 || paymentMethod > 2) {
        cout << "Invalid. Enter 1 or 2 : ";
        cin >> paymentMethod;
    }

    double productTotal    = calculateProductTotal();
    double gst             = calculateGST(productTotal);
    double delivery        = calculateDeliveryCharges();
    double custDiscount    = calculateCustomerDiscount(productTotal);
    double orderDiscount   = calculateOrderValueDiscount(productTotal);
    double subtotal        = productTotal + gst + delivery - custDiscount - orderDiscount;
    double paymentCharges  = calculatePaymentCharges(subtotal);
    double finalAmount     = subtotal + paymentCharges;

    cout << fixed << setprecision(2);
    cout << endl << "========== ONLINE SHOPPING BILL ==========" << endl;
    cout << "User Name       : " << userName << endl;
    cout << "Email           : " << userEmail << endl;
    cout << "City            : " << userCity << endl;
    cout << "Customer Type   : " << (customerType == 1 ? "New Customer" : "Returning Customer") << endl;
    cout << "Payment Method  : " << (paymentMethod == 1 ? "Cash on Delivery" : "Debit/Credit Card") << endl;
    cout << "------------------------------------------" << endl;

    // DEMONSTRATION OF: LOOP + 1D ARRAY (print cart items)
    cout << "Cart Items:" << endl;
    for (int i = 0; i < totalCartItems; i++) {
        cout << "  " << cartQty[i] << "x "
             << productNames[cartItems[i]]
             << " = Rs. " << productPrices[cartItems[i]] * cartQty[i] << endl;
    }

    cout << "------------------------------------------" << endl;
    cout << "Product Total    : Rs. " << productTotal   << endl;
    cout << "GST (17%)        : Rs. " << gst            << endl;
    cout << "Delivery Charges : Rs. " << delivery       << endl;
    cout << "Customer Discount: Rs. " << custDiscount   << endl;
    cout << "Order Discount   : Rs. " << orderDiscount  << endl;
    cout << "Payment Charges  : Rs. " << paymentCharges << endl;
    cout << "------------------------------------------" << endl;
    cout << "Final Payable    : Rs. " << finalAmount    << endl;
    cout << endl << "Thank You for Shopping :)" << endl;
    cout << "==========================================" << endl;
}

// ====================================================
//  FUNCTION 11: Display User Details
// ====================================================
void displayUserDetails() {
    cout << endl << "======= USER DETAILS =======" << endl;
    cout << "Name          : " << userName     << endl;
    cout << "Email         : " << userEmail    << endl;
    cout << "City          : " << userCity     << endl;
    cout << "Customer Type : " << (customerType == 1 ? "New Customer" : "Returning Customer") << endl;
    cout << "============================" << endl;
}

// ====================================================
//  MAIN
// ====================================================
int main() {
    cout << "==========================================" << endl;
    cout << "   Online Shopping Order & Checkout System" << endl;
    cout << "==========================================" << endl;

    registerUser();

    int choice;

    // DEMONSTRATION OF: LOOP (do-while keeps menu running until Exit)
    do {
        cout << endl << "============ MAIN MENU ============" << endl;
        cout << "  1 - View Products"           << endl;
        cout << "  2 - Add Product to Cart"     << endl;
        cout << "  3 - Calculate Checkout Bill" << endl;
        cout << "  4 - View User Details"       << endl;
        cout << "  5 - Exit"                    << endl;
        cout << "===================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        // DEMONSTRATION OF: CONDITIONS (switch for menu)
        switch (choice) {
            case 1:
                displayProducts();
                break;
            case 2:
                addToCart();
                break;
            case 3:
                displayCheckoutBill();
                break;
            case 4:
                displayUserDetails();
                break;
            case 5:
                cout << endl << "Thank you for using our platform. Goodbye!" << endl;
                break;
            default:
                cout << endl << "Invalid choice. Please enter 1 to 5." << endl;
        }

    } while (choice != 5);

    return 0;
}
