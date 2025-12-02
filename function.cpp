#include <iostream>
#include <iomanip>
using namespace std;

// FUNCTION PROTOTYPES 
double getPrice(int roomType);
double applyPromo(double subtotal, char promoCode);
double calculateDiscount(double subtotal, int nights);
void computeAmounts(double price, int nights, double& subtotal, double& discount, double& afterDiscount, char promoCode);
void displaySummary(double price, int nights, double subtotal, double discount, double finalTotal);
void displayMessage(double grandTotal);

// MAIN PROGRAM 
int main() {
    char continueBooking = 'Y';
    double grandTotal = 0;

    while (continueBooking == 'Y' || continueBooking == 'y') {
        cout << "=======================================" << endl;
        cout << "    FTMK GRAND HOTEL BOOKING SYSTEM" << endl;
        cout << "=======================================" << endl;

        cout << "1. Standard Room - RM150 per night" << endl;
        cout << "2. Deluxe Room - RM200 per night" << endl;
        cout << "3. Suite Room - RM300 per night" << endl;
        cout << "---------------------------------------" << endl;

        int roomType, numNights;
        char promoCode;

        cout << "Enter room type (1-3): ";
        cin >> roomType;
        cout << "Enter number of nights: ";
        cin >> numNights;

        double price = getPrice(roomType);
        if (price == -1) {
            cout << "Invalid room type selected.\n";
            return 1;
        }

        if (roomType == 1) cout << "You have selected Standard Room.\n";
        else if (roomType == 2) cout << "You have selected Deluxe Room.\n";
        else cout << "You have selected Suite Room.\n";

        cout << "Do you have a promo code? (Y/N): ";
        cin >> promoCode;

        double subtotal, discount, afterDiscount;
        computeAmounts(price, numNights, subtotal, discount, afterDiscount, promoCode);

        grandTotal += afterDiscount;

        displaySummary(price, numNights, subtotal, discount, afterDiscount);

        cout << "Do you want to add room? (Y/N): ";
        cin >> continueBooking;
    }

    // Final Message
    cout << "================== FINAL SUMMARY ==================" << endl;
    cout << "Grand Total: RM" << fixed << setprecision(2) << grandTotal << endl;
    cout << "-----------------------------------------------------" << endl;
    displayMessage(grandTotal);

    return 0;
}


//  FUNCTION DEFINITIONS 

// a. getPrice
double getPrice(int roomType) {
    if (roomType == 1) return 150.0;
    else if (roomType == 2) return 200.0;
    else if (roomType == 3) return 300.0;
    else return -1;
}

// d. applyPromo
double applyPromo(double subtotal, char promoCode) {
    if (promoCode == 'Y' || promoCode == 'y')
        return 0.10 * subtotal;
    return 0;
}

// b. calculateDiscount 
double calculateDiscount(double subtotal, int nights) {
    if (nights >= 3 && nights <= 5) return 0.05 * subtotal;
    else if (nights > 5) return 0.10 * subtotal;
    else return 0;
}

// c. computeAmounts
void computeAmounts(double price, int nights, double& subtotal, double& discount, double& afterDiscount, char promoCode) {
    subtotal = price * nights;

    double promoDiscount = applyPromo(subtotal, promoCode);
    double longStayDiscount = calculateDiscount(subtotal, nights);

    discount = promoDiscount + longStayDiscount;
    afterDiscount = subtotal - discount;

    if (promoDiscount > 0)
        cout << "Promo code applied. You received a 10% discount of RM" << fixed << setprecision(2) << promoDiscount << endl;

    if (longStayDiscount > 0) {
        cout << "Long stay discount received: RM" << fixed << setprecision(2) << longStayDiscount << endl;
    }
}

// f. displaySummary
void displaySummary(double price, int nights, double subtotal, double discount, double finalTotal) {
    cout << "------------------ BOOKING SUMMARY ------------------\n";
    cout << "Price per night: RM" << fixed << setprecision(2) << price << endl;
    cout << "Nights Stayed: " << nights << endl;
    cout << "Subtotal: RM" << fixed << setprecision(2) << subtotal << endl;
    cout << "Total Discount: RM" << fixed << setprecision(2) << discount << endl;
    cout << "Final Total: RM" << fixed << setprecision(2) << finalTotal << endl;
    cout << "-----------------------------------------------------\n";
}

// e. displayMessage
void displayMessage(double grandTotal) {
    if (grandTotal > 1200)
        cout << "VIP CUSTOMER: You are eligible for free airport transfer\n";
    else if (grandTotal < 300)
        cout << "VIP CUSTOMER: Enjoy your vacation.\n";
    else
        cout << "VIP CUSTOMER: Thank you for booking with FTMK Grand Hotel.\n";
}