#include <iostream>
#include <string>
using namespace std;

void unipolarNRZ(string bits) {
    cout << "Unipolar NRZ: ";
    for (char bit : bits) {
        if (bit == '1')
            cout << "+ ";
        else
            cout << "0 ";
    }
    cout << endl;
}

void polarNRZ_L(string bits) {
    cout << "Polar NRZ (NRZ-L): ";
    for (char bit : bits) {
        if (bit == '0')
            cout << "+ ";
        else
            cout << "- ";
    }
    cout << endl;
}

void nrzI(string bits) {
    int level = 1;
    cout << "NRZ-I: ";
    for (char bit : bits) {
        if (bit == '1')
            level = -level;

        if (level == 1)
            cout << "+ ";
        else
            cout << "- ";
    }
    cout << endl;
}

void bipolarAMI(string bits) {
    int last = -1;
    cout << "Bipolar AMI: ";
    for (char bit : bits) {
        if (bit == '0') {
            cout << "0 ";
        } else {
            last = -last;
            if (last == 1)
                cout << "+ ";
            else
                cout << "- ";
        }
    }
    cout << endl;
}

void manchester(string bits) {
    cout << "Manchester: ";
    for (char bit : bits) {
        if (bit == '0')
            cout << "-+ ";
        else
            cout << "+- ";
    }
    cout << endl;
}

void differentialManchester(string bits) {
    int level = 1;
    cout << "Differential Manchester: ";
    for (char bit : bits) {
        if (bit == '0')
            level = -level;

        if (level == 1)
            cout << "+";
        else
            cout << "-";

        level = -level;

        if (level == 1)
            cout << "+ ";
        else
            cout << "- ";
    }
    cout << endl;
}

int main() {
    string bits;
    cout << "Enter binary data: ";
    cin >> bits;

    for (char bit : bits) {
        if (bit != '0' && bit != '1') {
            cout << "Invalid binary input!" << endl;
            return 1;
        }
    }

    cout << endl;
    unipolarNRZ(bits);
    polarNRZ_L(bits);
    nrzI(bits);
    bipolarAMI(bits);
    manchester(bits);
    differentialManchester(bits);

    return 0;
}