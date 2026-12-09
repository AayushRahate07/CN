
#include <iostream>
using namespace std;

int main() {
    int n, windowSize, lostFrame;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> windowSize;

    cout << "Enter frame to lose (0 for none): ";
    cin >> lostFrame;

    int base = 1;
    int nextFrame = 1;
    bool lossOccurred = false;

    while (base <= n) {

        // Send frames within the current window
        while (nextFrame < base + windowSize && nextFrame <= n) {
            cout << "Sending frame " << nextFrame << endl;
            nextFrame++;
        }

        // Simulate loss of the selected frame
        if (!lossOccurred &&
            lostFrame >= base && lostFrame < nextFrame) {

            lossOccurred = true;

            cout << "\nFrame " << lostFrame << " lost!\n";

            // ACK frames received before the lost frame
            while (base < lostFrame) {
                cout << "ACK received for frame " << base << endl;
                base++;

                // Slide window and send newly available frame
                while (nextFrame < base + windowSize && nextFrame <= n) {
                    cout << "Sending frame " << nextFrame << endl;
                    nextFrame++;
                }
            }

            cout << "\nTimeout!\n";
            cout << "Go-Back-N retransmission:\n";

            int lastOutstanding = nextFrame - 1;

            // Retransmit all unacknowledged frames
            for (int i = base; i <= lastOutstanding; i++) {
                cout << "Retransmitting frame " << i << endl;
            }

            // ACK retransmitted frames and slide window
            for (int i = base; i <= lastOutstanding; i++) {
                cout << "ACK received for frame " << i << endl;
                base++;

                while (nextFrame < base + windowSize && nextFrame <= n) {
                    cout << "\nSending frame " << nextFrame << endl;
                    nextFrame++;
                }
            }

            continue;
        }

        // Normal cumulative ACK
        cout << "ACK received for frame " << base << endl;
        base++;
    }

    cout << "\nAll frames transmitted successfully.\n";

    return 0;
}
