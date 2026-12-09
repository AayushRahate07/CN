#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    char ch;
    int h[12] = {0}; // 1-indexed for positions 1 to 11

    srand(time(0));

    cout << "Enter an ASCII character: ";
    cin >> ch;

    int ascii = (int)ch;
    cout << "ASCII Value  : " << ascii << endl;

    // Extract 7 bits of ASCII (MSB to LSB) into data positions
    int dataPos[7] = {3, 5, 6, 7, 9, 10, 11};
    cout << "7-Bit Binary : ";
    for (int i = 0; i < 7; i++) {
        h[dataPos[i]] = (ascii >> (6 - i)) & 1;
        cout << h[dataPos[i]];
    }
    cout << endl;

    // Calculate Even Parity bits
    h[1] = h[3] ^ h[5] ^ h[7] ^ h[9] ^ h[11];
    h[2] = h[3] ^ h[6] ^ h[7] ^ h[10] ^ h[11];
    h[4] = h[5] ^ h[6] ^ h[7];
    h[8] = h[9] ^ h[10] ^ h[11];

    cout << "Encoded (11b): ";
    for (int i = 1; i <= 11; i++)
        cout << h[i];
    cout << endl;

    // Simulate single-bit error (position 1 to 11)
    int errorPos = rand() % 11 + 1;
    h[errorPos] ^= 1;

    cout << "Received(11b): ";
    for (int i = 1; i <= 11; i++)
        cout << h[i];
    cout << endl;

    // Calculate Syndrome bits
    int s1 = h[1] ^ h[3] ^ h[5] ^ h[7] ^ h[9] ^ h[11];
    int s2 = h[2] ^ h[3] ^ h[6] ^ h[7] ^ h[10] ^ h[11];
    int s4 = h[4] ^ h[5] ^ h[6] ^ h[7];
    int s8 = h[8] ^ h[9] ^ h[10] ^ h[11];

    int syndrome = s1 + (2 * s2) + (4 * s4) + (8 * s8);

    cout << "Syndrome     : " << s8 << s4 << s2 << s1 << " (Pos: " << syndrome << ")" << endl;

    if (syndrome != 0) {
        h[syndrome] ^= 1; // Flip the corrupted bit
    }

    cout << "Corrected    : ";
    for (int i = 1; i <= 11; i++)
        cout << h[i];
    cout << endl;

    // Reconstruct ASCII character
    int recoveredAscii = 0;
    for (int i = 0; i < 7; i++) {
        recoveredAscii = (recoveredAscii << 1) | h[dataPos[i]];
    }
    cout << "Recovered    : " << (char)recoveredAscii << endl;

    return 0;
}