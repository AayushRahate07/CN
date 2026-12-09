
#include <iostream>
#include <string>
using namespace std;

string divideCRC(string data, string divisor) {
    string temp = data;

    for (int i = 0; i <= (int)temp.size() - (int)divisor.size(); i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < divisor.size(); j++)
                temp[i + j] ^= (divisor[j] - '0');
        }
    }

    return temp.substr(temp.size() - divisor.size() + 1);
}

int main() {
    string data, divisor;

    cout << "Enter data bits: ";
    cin >> data;

    cout << "Enter generator: ";
    cin >> divisor;

    string appended = data + string(divisor.size() - 1, '0');
    string remainder = divideCRC(appended, divisor);

    string codeword = data + remainder;

    cout << "\nCRC Remainder : " << remainder;
    cout << "\nTransmitted   : " << codeword;

    // Simulate transmission error
    codeword[0] = (codeword[0] == '0') ? '1' : '0';

    cout << "\nReceived      : " << codeword;

    string check = divideCRC(codeword, divisor);

    cout << "\nSyndrome      : " << check;

    if (check.find('1') != string::npos)
        cout << "\nError detected!";
    else
        cout << "\nNo error detected!";

    cout << endl;
    return 0;
}
