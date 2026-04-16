#include <iostream>
#include <string>
using namespace std;
#include <cmath>
#include <climits> //inclusing this headerfile to store huge numbers 

void fine(int day) {
    int dayOne = 10;
    if (day <= 0) {
        cout << "Invalid day provided" << endl;
        return;
    }

    //making use of strings to display the fine amount if days are bigger than 5, because unsigned long long int can only handle values up to 10^19
    if (day > 5) {
        int days = day - 1;
        string daysStr = to_string(days);
        string amount = "10^(2^" + daysStr + ")";
        cout << "The fine would be " << amount << " on day " << day << endl;
        return;
    }

    //handling days less than 5
    unsigned long long int exp = pow(2, day-1);
    unsigned long long int amount = pow(10, exp);
    unsigned long long int amountFinal = static_cast<unsigned long long int>(amount);
    cout << "The fine would be " << amountFinal << " on day " << day << endl;

}

void days(unsigned long long int amount) {
    if (amount <= 0) {
        cout << "Invalid amount provided" << endl;
        return;
    }
    int days = ceil(log2(log10(amount))) + 1;
    cout << "It would take about " << days << " days for the fine to reach " << amount << endl;

}

int main()
{
    int day;
    cout << "Enter the day N: ";
    cin >> day;
    fine(day);

    int amount;
    cout << "Enter amount D: ";
    cin >> amount;
    days(amount);
}

