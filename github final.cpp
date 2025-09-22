#include <iostream>
#include <string>
using namespace std;

// =============== 1. Base Class (for income) ===============
class Income {
public:
    float amt_inc;
    void get_amt_inc() {
        cout << "\nEnter total income received: ";
        cin >> amt_inc;
    }
};

// =============== 2. Expense Class with Constructor =========
class Expense {
private:
    string category;
    double amount;

public:
    // Default constructor
    Expense() {
        category = "Misc";
        amount = 0;
    }

    // Parameterized constructor
    Expense(string cat, double amt) {
        category = cat;
        amount = amt;
    }

    // Friend function (3. Friend function)
    friend void showExpense(const Expense& e);

    double getAmount() const { return amount; }
    string getCategory() const { return category; }
};

// Friend function definition
void showExpense(const Expense& e) {
    cout << "Expense Category: " << e.category << ", Amount: Rs " << e.amount << endl;
}

// =============== 4. Derived Class with Multilevel Inheritance ============
class DetailedExpense : public Expense, public Income {
public:
    string date;
    DetailedExpense(string cat, double amt, string dt) : Expense(cat, amt) {
        date = dt;
    }
    void display() {
        showExpense(*this);
        cout << "Date: " << date << endl;
    }
};

// =============== 5. Static Function for Currency Conversion ==============
class Converter {
public:
    static float convert(int ch, float exp) {
        switch (ch) {
            case 1: return exp * 87.56; // USD
            case 2: return exp * 102.45; // Euro
            default: 
                cout << "Invalid choice! Returning same value.\n";
                return exp;
        }
    }
};

// =============== 6. Function Overloading ===================
class Storage {
public:
    double amounts[10];
    string categories[10];
    int count = 0;

    void add(double amt) { amounts[count++] = amt; }
    void add(string cat) { categories[count++] = cat; }
};

// =============== 7. Unary Operator Overloading =============
class Budget {
private:
    double totalBudget;

public:
    Budget(double amount = 0) { totalBudget = amount; }

    void operator++() { totalBudget += 1000; } // increase
    void operator--() { totalBudget = (totalBudget >= 500) ? totalBudget - 500 : 0; } // decrease

    void showBudget() { cout << "Current Budget: Rs " << totalBudget << endl; }
    void setBudget(double amt) { totalBudget = amt; }
    
    void increase(double amt) {
        totalBudget += amt;
    }

    void decrease(double amt) {
        totalBudget -= amt;
        if (totalBudget < 0) totalBudget = 0;
    }
};

// =============== 8. Binary Operator Overloading ============
class CompareExpense {
public:
    int e1, e2, num;

    CompareExpense operator+(CompareExpense& obj) {
        CompareExpense temp;
        temp.num = e1 + obj.e2;
        return temp;
    }
    CompareExpense operator-(CompareExpense& obj) {
        CompareExpense temp;
        temp.num = (e1 >= obj.e2) ? e1 - obj.e2 : obj.e2 - e1;
        return temp;
    }
    CompareExpense operator*(CompareExpense& obj) {
        CompareExpense temp;
        temp.num = e1 * obj.e2;
        return temp;
    }
    CompareExpense operator/(CompareExpense& obj) {
        CompareExpense temp;
        if (obj.e2 == 0) {
            cout << "Error: Division by zero!\n";
            temp.num = 0;
        } else {
            temp.num = (e1 >= obj.e2) ? e1 / obj.e2 : obj.e2 / e1;
        }
        return temp;
    }
};

// =============== 9 & 10. Multiple & Multilevel Inheritance ============
class Difference : public Income, public Expense {
public:
    float amt_spent;
    void get_amt_spent() {
        cout << "Enter amount spent: ";
        cin >> amt_spent;
    }
    float calculate() {
        return amt_inc - amt_spent;
    }
};

// ====================== MAIN PROGRAM =======================
int main() {
    int choice;
    bool running = true;

    while (running) {
        cout << "\n=========== EXPENSE MANAGEMENT SYSTEM ===========\n";
        cout << "1. Show Total Income vs Expense (Multiple Inheritance)\n";
        cout << "2. Add & Show Detailed Expense (Constructor + Friend)\n";
        cout << "3. Currency Conversion (Static Function)\n";
        cout << "4. Store Data (Function Overloading)\n";
        cout << "5. Manage Budget (Unary Operator Overloading)\n";
        cout << "6. Compare Expenses (Binary Operator Overloading)\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                Difference obj;
                obj.get_amt_inc();
                obj.get_amt_spent();
                float result = obj.calculate();
                if (result < 0) {
                    cout << "\nBudget Deficit! Shortfall = Rs " << -result << endl;
                } else if (result > 0) {
                    cout << "\nBudget Surplus! Savings = Rs " << result << endl;
                } else {
                    cout << "\nBudget Balanced! No surplus or shortfall.\n";
                }
                break;
            }

            case 2: {
			    string cat, date;
			    double amt;
			
			    cout << "Enter category: ";
			    cin >> cat;
			    cout << "Enter amount: ";
			    cin >> amt;
			    cout << "Enter date (dd-mm-yyyy): ";
			    cin >> date;
			
			    DetailedExpense d(cat, amt, date);
			    d.display();
			    break;
			}

            case 3: {
                int ch;
                float amt;
                cout << "Currency Conversion\n1. USD\n2. Euro\nChoose option: ";
                cin >> ch;
                cout << "Enter expense: ";
                cin >> amt;
                float result = Converter::convert(ch, amt);
                cout << "Converted Value in Rs: " << result << endl;
                break;
            }

            case 4: {
                Storage s;
                int n;
                cout << "Enter number of amounts to store: ";
                cin >> n;
                for (int i = 0; i < n; i++) {
                    double amt;
                    cout << "Enter amount: ";
                    cin >> amt;
                    s.add(amt);
                }
                cout << "Amounts stored successfully.\n";
                break;
            }

            case 5: {
    double init;
    cout << "Enter initial budget: ";
    cin >> init;

    Budget b(init);
    int opt;
    double amt;

    cout << "\n--- Budget Menu ---\n";
    cout << "1. Increase Budget\n";
    cout << "2. Decrease Budget\n";
    cout << "3. Show Budget\n";
    cout << "Enter your choice: ";
    cin >> opt;

    switch(opt) {
        case 1:
            cout << "Enter amount to increase: ";
            cin >> amt;
            b.increase(amt);
            cout << "Budget increased.\n";
            b.showBudget();
            break;

        case 2:
            cout << "Enter amount to decrease: ";
            cin >> amt;
            b.decrease(amt);
            cout << "Budget decreased.\n";
            b.showBudget();
            break;

        case 3:
            b.showBudget();
            break;

        default:
            cout << "Invalid option!\n";
    }
    break;
}


            case 6: {
                CompareExpense c1, result;
                cout << "Enter expense 1: ";
                cin >> c1.e1;
                cout << "Enter expense 2: ";
                cin >> c1.e2;

                int op;
                cout << "1.Addition\n2.Subtraction\n3.Multiplication\n4.Division\nChoose: ";
                cin >> op;
                switch (op) {
                    case 1: result = c1 + c1; break;
                    case 2: result = c1 - c1; break;
                    case 3: result = c1 * c1; break;
                    case 4: result = c1 / c1; break;
                    default: cout << "Invalid\n"; continue;
                }
                cout << "Result: " << result.num << endl;
                break;
            }

            case 7:
                cout << "Exiting... Thank you!\n";
                running = false;
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}

