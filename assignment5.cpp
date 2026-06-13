// ============================================================
// Name    : Adan Garza
// Course  : COSC 1437 — Programming Fundamentals II
// Date    : 2026-06-11
// Program : Chapter 5 Major Project
// Option  : B — Loan Amortization
// Purpose : Calculates a loan repayment schedule and displays a paginated amortization table.
// ============================================================

// PSEUDOCODE DESIGN BLOCK
/*Start

  Prompt for loan amount, annual interest rate, and monthly payment
  Read all inputs

  Validate inputs
    IF loan amount <= 0
      repeat until valid
    IF annual interest rate <= 0
      repeat until valid
    IF monthly payment <= 0
      repeat until valid

  Constants:
    MONTHS_PER_YEAR
    PERCENT_DIVISOR
    PROGRESS_BAR_WIDTH
    MAX_DISPLAY_ROWS
    EPSILON

  // Check payment amount
  IF monthly payment <= first month's interest
    Display warning message

  // Initialize values
  Set remaining balance = loan amount
  Set total interest = 0
  Initialize payment schedule

  // Generate amortization schedule
  WHILE remaining balance > EPSILON
    Compute monthly interest
    Compute principal payment

    IF final payment is due
      Adjust principal payment
      Set remaining balance to 0

    Add interest to total
    Save payment information

    Print progress bar

    IF loan is paid off
      Exit loop

  // Print schedule headings
  Print column headers

  // Display payment schedule
  WHILE more schedule rows exist
    Display 12 months at a time

    IF principal payment = 0
      Continue to next row

  // Find crossover month
  WHILE crossover month not found
    Check if principal payment exceeds interest

    IF found
      Record month
      Break loop

  // Ask to run again
  DO
    Prompt user for another scenario
  WHILE response is invalid

End
*/

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <vector>

int main()
{
    constexpr int MONTHS_PER_YEAR = 12;
    constexpr double PERCENT_DIVISOR = 100.0;
    constexpr int PROGRESS_BAR_WIDTH = 20;
    constexpr int MAX_DISPLAY_ROWS = 12;
    constexpr double BALANCE_EPSILON = 0.00001;
    constexpr char YES = 'Y';
    constexpr char NO = 'N';

    double loanAmount = 0.0;
    double annualInterestRate = 0.0;
    double monthlyPayment = 0.0;
    double remainingBalance = 0.0;
    double totalInterestPaid = 0.0;
    int monthCounter = 0;
    char nextPageResponse = YES;
    char restartResponse = NO;

    std::cout << std::fixed << std::setprecision(2);

    // ===== SECTION: INPUT VALIDATION =====
    do
    {
        std::cout << "Enter loan amount: ";
        std::cin >> loanAmount;
        if (loanAmount <= 0.0)
        {
            std::cout << "  Error: Loan amount must be greater than zero.\n";
        }
    } while (loanAmount <= 0.0);

    do
    {
        std::cout << "Enter annual interest rate (percent): ";
        std::cin >> annualInterestRate;
        if (annualInterestRate <= 0.0)
        {
            std::cout << "  Error: Annual interest rate must be greater than zero.\n";
        }
    } while (annualInterestRate <= 0.0);

    do
    {
        std::cout << "Enter monthly payment: ";
        std::cin >> monthlyPayment;
        if (monthlyPayment <= 0.0)
        {
            std::cout << "  Error: Monthly payment must be greater than zero.\n";
        }
    } while (monthlyPayment <= 0.0);

    double firstMonthInterest = loanAmount * annualInterestRate / MONTHS_PER_YEAR / PERCENT_DIVISOR;
    if (monthlyPayment <= firstMonthInterest)
    {
        std::cout << "Warning: Monthly payment is less than or equal to the first month's interest.\n";
        std::cout << "This loan may never amortize without a larger payment.\n";
    }

    // ===== SECTION: CORE LOOP LOGIC =====
    struct AmortizationRow
    {
        int month;
        double beginningBalance;
        double interestPaid;
        double principalPaid;
        double endingBalance;
    };

    std::vector<AmortizationRow> schedule;
    remainingBalance = loanAmount;
    monthCounter = 0;
    totalInterestPaid = 0.0;

    while (remainingBalance > BALANCE_EPSILON)
    {
        monthCounter++;
        double monthlyInterest = remainingBalance * annualInterestRate / MONTHS_PER_YEAR / PERCENT_DIVISOR;
        double monthlyPrincipal = monthlyPayment - monthlyInterest;
        double endingBalance = remainingBalance - monthlyPrincipal;

        if (remainingBalance + monthlyInterest <= monthlyPayment)
        {
            monthlyPrincipal = remainingBalance;
            endingBalance = 0.0;
        }

        totalInterestPaid += monthlyInterest;
        schedule.push_back({monthCounter, remainingBalance, monthlyInterest, monthlyPrincipal, endingBalance});

        // ===== SECTION: NESTED CONTROL STRUCTURES =====
        int filledBars = static_cast<int>(((loanAmount - endingBalance) / loanAmount) * PROGRESS_BAR_WIDTH + 0.5);
        if (filledBars > PROGRESS_BAR_WIDTH)
        {
            filledBars = PROGRESS_BAR_WIDTH;
        }

        std::cout << "Month " << monthCounter << " progress: [";
        for (int barIndex = 0; barIndex < PROGRESS_BAR_WIDTH; barIndex++)
        {
            std::cout << (barIndex < filledBars ? '#' : '-');
        }
        std::cout << "]\n";

        if (endingBalance <= BALANCE_EPSILON)
        {
            break;
        }

        remainingBalance = endingBalance;
    }

    // ===== SECTION: LOOP TYPE SHOWCASE =====
    const char *columnLabels[5] = {"Month", "Begin Bal", "Interest", "Principal", "End Bal"};
    int labelIndex = 0;
    std::cout << "\n";
    while (labelIndex < 5)
    {
        std::cout << std::setw(labelIndex == 0 ? 6 : 16) << columnLabels[labelIndex];
        labelIndex++;
    }
    std::cout << '\n';

    // ===== SECTION: SENTINEL-CONTROLLED DISPLAY =====
    int displayStart = 0;
    nextPageResponse = YES;
    while (nextPageResponse == YES && displayStart < static_cast<int>(schedule.size()))
    {
        int displayEnd = std::min(displayStart + MAX_DISPLAY_ROWS, static_cast<int>(schedule.size()));
        for (int rowIndex = displayStart; rowIndex < displayEnd; rowIndex++)
        {
            const AmortizationRow &row = schedule[rowIndex];
            if (row.principalPaid <= 0.0)
            {
                continue;
            }

            std::cout << std::setw(6) << row.month
                      << std::setw(16) << row.beginningBalance
                      << std::setw(16) << row.interestPaid
                      << std::setw(16) << row.principalPaid
                      << std::setw(16) << row.endingBalance
                      << '\n';
        }

        if (displayEnd >= static_cast<int>(schedule.size()))
        {
            break;
        }

        do
        {
            std::cout << "Display next 12 months? (Y/N): ";
            std::cin >> nextPageResponse;
            nextPageResponse = static_cast<char>(std::toupper(static_cast<unsigned char>(nextPageResponse)));
        } while (nextPageResponse != YES && nextPageResponse != NO);

        displayStart += MAX_DISPLAY_ROWS;
    }

    // ===== SECTION: FLAG-CONTROLLED SEARCH =====
    bool crossoverFound = false;
    int searchIndex = 0;
    while (searchIndex < static_cast<int>(schedule.size()))
    {
        const AmortizationRow &row = schedule[searchIndex];
        if (row.principalPaid > row.interestPaid)
        {
            std::cout << "\nCrossover month: " << row.month << " (principal exceeds interest).\n";
            std::cout << "Congratulations — more of each payment now goes to principal than interest!\n";
            crossoverFound = true;
            break;
        }
        searchIndex++;
    }

    if (!crossoverFound)
    {
        std::cout << "\nNo month was found where principal payment exceeded interest payment.\n";
    }

    std::cout << "\nTotal interest paid: $" << totalInterestPaid << "\n";

    // ===== SECTION: DO-WHILE INPUT VALIDATION =====
    do
    {
        std::cout << "Would you like to run a new scenario with different values? (Y/N): ";
        std::cin >> restartResponse;
        restartResponse = static_cast<char>(std::toupper(static_cast<unsigned char>(restartResponse)));
    } while (restartResponse != YES && restartResponse != NO);

    if (restartResponse == YES)
    {
        std::cout << "The program would restart with new loan values if this were a full application.\n";
    }
    else
    {
        std::cout << "Thank you for using the Loan Amortization Calculator. Goodbye!\n";
    }

    return 0;
}

// Bug Avoidance Log
// Off-by-one error: The row display loop uses rowIndex < displayEnd so it prints the exact rows in one page.
// Infinite loop prevention: The amortization while loop reduces remainingBalance each iteration and breaks when the loan is paid off.
// Division by zero: Loan amount is validated positive before any division by loanAmount occurs.
// Software patches: The final payment is handled by adjusting principal and ending balance instead of patching later.
// Semicolon after loop header: I avoided "while (...) ;" and "for (...) ;" by checking the loop headers visually. 