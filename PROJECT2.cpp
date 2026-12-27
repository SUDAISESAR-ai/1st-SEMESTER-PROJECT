#include <iostream>
#include <string>
using namespace std;

const int N = 3;
const int maxM[N] = {50, 60, 90};

char menu(bool &A_done, bool &B_done, bool &C_done) {
    char choice;
    cout << endl;
    cout << "SCREEN TIME MENU:" << endl << endl;
    if (!A_done)
        cout << "PRESS: a / A : Enter minutes for all slots" << endl;
    if (!B_done)
        cout << "PRESS: b / B : Check limits & total" << endl;
    if (!C_done)
        cout << "PRESS: c / C : Clear day" << endl;
    cout << "PRESS: q / Q : Quit" << endl << endl;
    cout << "ENTER YOUR CHOICE: ";
    cin >> choice;

    return choice;
}

void slotName(string name[N]) {
    for (int i = 0; i < N; i++) {
        cout << "ENTER " << i + 1 << " slot name: ";
        getline(cin >> ws, name[i]);
    }
}

void add_M(bool &A_done, int usedM[N], string name[N]) {
    for (int i = 0; i < N; i++) {
        int slotTime;
        cout << "ENTER CONSUMED SCREEN TIME (mins) IN " << name[i] << ": ";
        cin >> slotTime;
        while (slotTime < 0) {
            cout << "Enter again: time can't be negative: ";
            cin >> slotTime;
        }
        usedM[i] += slotTime;
    }
    A_done = true;
}

void C_limit(int &total, int usedM[N], string name[N]) {
    total = 0;
    for (int i = 0; i < N; i++) {
        total += usedM[i];
        if (usedM[i] > maxM[i]) {
            cout << "LIMIT IN " << name[i] << " EXCEEDED BY: " << usedM[i] - maxM[i] << endl;
        } else if (usedM[i] == maxM[i]) {
            cout << "LIMIT REACHED! 0 (min) REMAINING IN " << name[i] << endl;
        } else {
            cout << maxM[i] - usedM[i] << " mins REMAINING IN " << name[i] << endl;
        }
    }
    cout << "TOTAL TIME CONSUMED ON PHONE = " << total << " mins" << endl;
}

void clear(int usedM[N], int &total) {
    for (int i = 0; i < N; i++) {
        usedM[i] = 0;
    }
    total = 0;
    cout << "ALL LIMITS HAVE BEEN RESET" << endl;
}

int main() {
    int total = 0;
    string name[N];
    int usedM[N] = {0, 0, 0};
    bool A_done = false, B_done = false, C_done = false;
    char choice;

    cout << "SCREEN TIME MANAGEMENT SYSTEM" << endl;
    cout << "1 DAY IS DIVIDED INTO 3 SLOTS" << endl;
    slotName(name);

    do {
        choice = menu(A_done, B_done, C_done);

        switch (choice) {
            case 'a':
            case 'A':
                add_M(A_done, usedM, name);
                break;

            case 'b':
            case 'B':
                C_limit(total, usedM, name);
                B_done = true;
                break;

            case 'c':
            case 'C':
                clear(usedM, total);
                C_done = true;
                break;

            default:
                if (choice != 'q' && choice != 'Q')
                    cout << "ENTER A VALID CHOICE. TRY AGAIN!" << endl;
                break;
        }
    } while (choice != 'q' && choice != 'Q');

    cout << "THANK YOU FOR USING SCREEN TIME MANAGEMENT SYSTEM" << endl;

    return 0;
}