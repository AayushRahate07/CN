
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, w, lostFrame;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> w;

    cout << "Enter frame to lose (0 for none): ";
    cin >> lostFrame;

    vector<bool> ack(n + 1, false);
    vector<bool> received(n + 1, false);

    int base = 1;
    int nextFrame = 1;
    int receiverBase = 1;
    bool lossOccurred = false;

    while (base <= n) {

        // Send frames within the current sliding window
        while (nextFrame <= n && nextFrame < base + w) {
            int frame = nextFrame++;

            cout << "Sending frame " << frame << endl;

            // Simulate one lost frame
            if (frame == lostFrame && !lossOccurred) {
                cout << "Frame " << frame << " lost!\n";
                lossOccurred = true;
                continue;
            }

            // Receiver gets and buffers the frame
            received[frame] = true;

            cout << "Receiver received frame " << frame << endl;
            cout << "ACK " << frame << " sent\n";

            if (frame > receiverBase)
                cout << "Frame " << frame << " buffered\n";

            // Deliver in-order frames
            while (receiverBase <= n && received[receiverBase]) {
                cout << "Delivering frame "
                     << receiverBase << endl;
                receiverBase++;
            }

            // Sender receives individual ACK
            ack[frame] = true;
            cout << "ACK " << frame << " received\n";

            // Slide sender window immediately
            while (base <= n && ack[base])
                base++;
        }

        // Timeout: retransmit only the unACKed frame
        if (base <= n && !ack[base]) {
            cout << "\nTimeout for frame " << base << endl;
            cout << "Retransmitting frame " << base << endl;

            received[base] = true;

            cout << "Receiver received frame " << base << endl;
            cout << "ACK " << base << " sent\n";

            ack[base] = true;
            cout << "ACK " << base << " received\n";

            // Deliver buffered frames now in order
            while (receiverBase <= n && received[receiverBase]) {
                cout << "Delivering frame "
                     << receiverBase << endl;
                receiverBase++;
            }

            // Slide over all consecutively ACKed frames
            while (base <= n && ack[base])
                base++;
        }
    }

    cout << "\nAll frames transmitted successfully.\n";

    return 0;
}
