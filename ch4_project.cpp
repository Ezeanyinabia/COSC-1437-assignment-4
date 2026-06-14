// =====================================================================
// Name : Ezeanyinabia Arodiwe
// Course : COSC 1437 - Programming Fundamentals II
// Date : June 14, 2026
// Program : Chapter 4 Major Project
// Option : A - Hotel Billing
// Purpose : Computes group-booking room discounts, nights discounts, and outputs a clean receipt.
// =====================================================================

// ===== SECTION 1: PSEUDOCODE DESIGN BLOCK =====
/*
    START
        DISPLAY prompt for nightly rate, room count, night count, and sales tax rate
        READ nightlyRate, roomCount, nightCount, salesTaxRate
        
        ASSERT roomCount > 0 and nightCount > 0 to validate legal bounds
        
        IF roomCount >= 30 THEN
            SET roomDiscountRate = 0.30
            SET tierInteger = 3
        ELSE IF roomCount >= 20 THEN
            SET roomDiscountRate = 0.20
            SET tierInteger = 2
        ELSE IF roomCount >= 10 THEN
            SET roomDiscountRate = 0.10
            SET tierInteger = 1
        ELSE
            SET roomDiscountRate = 0.0
            SET tierInteger = 0
        ENDIF
        
        CALCULATE basePricePerRoom = nightlyRate * (1.0 - roomDiscountRate)
        
        IF nightCount >= 3 AND roomCount > 0 THEN
            CALCULATE basePricePerRoom = basePricePerRoom * (1.0 - 0.05)
        ENDIF
        
        SWITCH on tierInteger
            CASE 3: PRINT Diamond Group Tier Label
            CASE 2: PRINT Gold Group Tier Label
            CASE 1: PRINT Silver Group Tier Label
            CASE 0: PRINT Standard Booking Tier Label
            DEFAULT: PRINT Error Message
        ENDSWITCH
        
        COMPUTE subtotal = basePricePerRoom * roomCount * nightCount
        COMPUTE taxAmount = subtotal * (salesTaxRate / 100.0)
        COMPUTE totalBill = subtotal + taxAmount
        
        PRINT formatted receipt with aligned values using setw() and setprecision(2)
    END
*/

#include <iostream>
#include <iomanip>
#include <cassert>
#include <cmath> // Required for abs() in floating-point guard

using namespace std;

int main() {
    // -----------------------------------------------------------------
    // NAMED CONSTANTS
    // -----------------------------------------------------------------
    const int MIN_ROOMS_TIER1 = 10;
    const int MIN_ROOMS_TIER2 = 20;
    const int MIN_ROOMS_TIER3 = 30;

    const double DISCOUNT_TIER1 = 0.10; // 10% discount
    const double DISCOUNT_TIER2 = 0.20; // 20% discount
    const double DISCOUNT_TIER3 = 0.30; // 30% discount

    const int MIN_NIGHTS_LOYALTY = 3;
    const double LOYALTY_DISCOUNT = 0.05; // 5% additional discount

    // Variable Declarations
    double nightlyRate = 0.0;
    int roomCount = 0;
    int nightCount = 0;
    double salesTaxRate = 0.0;

    // ===== SECTION 2: INPUT & VALIDATION =====
    cout << "Enter the standard nightly rate per room ($): ";
    cin >> nightlyRate;
    cout << "Enter the number of rooms booked: ";
    cin >> roomCount;
    cout << "Enter the number of nights stayed: ";
    cin >> nightCount;
    cout << "Enter the sales tax rate (%%): ";
    cin >> salesTaxRate;
    cout << "\n";

    // Enforce invariants using assert()
    // Invariant 1: roomCount must be greater than 0. If it fires, program halts 
    // to prevent executing mathematical logic on invalid or nonexistent orders.
    assert(roomCount > 0); 

    // Invariant 2: nightCount must be greater than 0. If it fires, program halts
    // to prevent processing an empty reservation timeline or generating zero-dollar totals.
    assert(nightCount > 0);


    // ===== SECTION 3: OPERATOR PRECEDENCE REFERENCE =====
    /*
        Precedence Table Reference:
        1 (highest) : ! (Logical NOT) Right-to-left
        2 : *, /, % (Multiplicative) Left-to-right
        3 : +, - (Additive) Left-to-right
        4 : <, <=, >, >= (Relational) Left-to-right
        5 : ==, != (Equality) Left-to-right
        6 : && (Logical AND) Left-to-right
        7 (lowest) : || (Logical OR) Left-to-right

        Step-by-Step Evaluation of expression: !(rooms > 0) || (rate >= 50.0 && rooms != nights)
        Sample Values Chosen: rooms = 15, rate = 65.0, nights = 4

        Step 1 (Relational ops inside parens evaluated left-to-right):
               (rooms > 0) -> (15 > 0) -> true
               (rate >= 50.0) -> (65.0 >= 50.0) -> true
               (rooms != nights) -> (15 != 4) -> true
               Expression becomes: !(true) || (true && true)

        Step 2 (Logical NOT '!' is highest precedence remaining):
               !(true) -> false
               Expression becomes: false || (true && true)

        Step 3 (Logical AND '&&' has higher precedence than logical OR '||'):
               (true && true) -> true
               Expression becomes: false || true

        Step 4 (Logical OR '||' evaluated last):
               false || true -> true

        Final Result: true
    */


    // ===== SECTION 4: CORE LOGIC =====
    double roomDiscountRate = 0.0;
    int tierInteger = 0;

    // Check primary room tiers using relational operators (>=)
    if (roomCount >= MIN_ROOMS_TIER3) { 
        roomDiscountRate = DISCOUNT_TIER3;
        tierInteger = 3;
    } else if (roomCount >= MIN_ROOMS_TIER2) { 
        roomDiscountRate = DISCOUNT_TIER2;
        tierInteger = 2;
    } else if (roomCount >= MIN_ROOMS_TIER1) { 
        roomDiscountRate = DISCOUNT_TIER1;
        tierInteger = 1;
    } else { 
        roomDiscountRate = 0.0;
        tierInteger = 0;
    }

    // Calculate base discounted room rate
    double basePricePerRoom = nightlyRate * (1.0 - roomDiscountRate);

    // Compound Boolean Condition mapping to Section 6 showcase requirements
    // This evaluates if the duration qualifies for an extra 5% off the already discounted rate
    if (nightCount >= MIN_NIGHTS_LOYALTY && roomCount > 0) { 
        basePricePerRoom = basePricePerRoom * (1.0 - LOYALTY_DISCOUNT);
    }


    // ===== SECTION 5: SWITCH STATEMENT =====
    switch (tierInteger) {
        case 3:
            cout << "======================================\n";
            cout << "Tier Category: Diamond Group\n";
            cout << "Explanation : Customer qualified for 30% off by booking 30+ rooms.\n";
            break;
        case 2:
            cout << "======================================\n";
            cout << "Tier Category: Gold Group\n";
            cout << "Explanation : Customer qualified for 20% off by booking 20-29 rooms.\n";
            break;
        case 1:
            cout << "======================================\n";
            cout << "Tier Category: Silver Group\n";
            cout << "Explanation : Customer qualified for 10% off by booking 10-19 rooms.\n";
            break;
        case 0:
            cout << "======================================\n";
            cout << "Tier Category: Standard Booking\n";
            cout << "Explanation : Customer did not reach the 10-room minimum for a group discount.\n";
            break;
        default:
            cout << "======================================\n";
            cout << "Error: An invalid status tier was detected.\n";
            break;
    }


    // ===== SECTION 7: FLOATING-POINT BUG GUARD =====
    // Check if the input tax rate is close to zero using an absolute epsilon value instead of direct equality (==)
    double epsilon = 0.00001;
    if (abs(salesTaxRate - 0.0) < epsilon) {
        cout << "Notice : Tax-exempt account status identified.\n";
    }

    /* // Floating-Point Equality Warning
      Why == is unreliable: Floating-point variables represent values in binary fractions, meaning 
      numbers like 0.1 or 0.2 cannot be stored perfectly. This creates small rounding errors.
      Technique used: Epsilon tolerance comparison via abs().
      Specific value chosen: 0.00001. This value easily covers minor binary precision drops without 
      accidentally catching valid, fractional tax percentages.
    */


    // Financial Billing Computations
    double subtotal = basePricePerRoom * roomCount * nightCount;
    double taxAmount = subtotal * (salesTaxRate / 100.0);
    double totalBill = subtotal + taxAmount;


    // ===== SECTION 8: FORMATTED OUTPUT / RECEIPT =====
    cout << "--------------------------------------\n";
    cout << " BILLING RECEIPT \n";
    cout << "--------------------------------------\n";
    cout << fixed << setprecision(2);
    
    cout << left << setw(25) << "Original Nightly Rate:" << right << "$" << setw(11) << nightlyRate << "\n";
    cout << left << setw(25) << "Group Discount applied:" << right << setw(11) << (roomDiscountRate * 100.0) << "%\n";
    
    // Explicitly showcasing remaining required logical/relational operations in an output message check
    if (nightCount < MIN_NIGHTS_LOYALTY || roomCount <= 0) { // Showcases < and <= relational operators
        cout << left << setw(25) << "Loyalty Stay Discount:" << right << setw(12) << "None\n";
    } else {
        cout << left << setw(25) << "Loyalty Stay Discount:" << right << setw(12) << "5% Added\n";
    }

    cout << left << setw(25) << "Rooms Reserved:" << right << setw(12) << roomCount << "\n";
    cout << left << setw(25) << "Nights Booked:" << right << setw(12) << nightCount << "\n";
    cout << left << setw(25) << "Subtotal Amount:" << right << "$" << setw(11) << subtotal << "\n";
    cout << left << setw(25) << "Sales Tax Amount:" << right << "$" << setw(11) << taxAmount << "\n";
    cout << "--------------------------------------\n";
    cout << left << setw(25) << "TOTAL AMOUNT DUE:" << right << "$" << setw(11) << totalBill << "\n";
    cout << "======================================\n";

    return 0;
}

// ===== SECTION 9: KNOWN BUG RISKS =====
/*
    // Known Bug Risks Summary:
    1. Dangling Else: If an inner 'if' block doesn't explicitly resolve its context, trailing 'else' statements 
       can link up to the wrong parent conditions. Prevented by strictly using explicit curly braces '{}' 
       for every conditional branch layer.
    2. Missing Break in Switch: Omitting a 'break' statement inside a switch structure causes execution to waterfall 
       into subsequent cases, overriding data parameters incorrectly. Prevented by ending every separate case with 'break;'.
    3. Floating-Point Equality Instability: Attempting to check if a double value is perfectly equal to another 
       value using '==' fails because of rounding discrepancies in machine memory. Prevented by validating differences 
       against an absolute epsilon threshold limit.
*/
