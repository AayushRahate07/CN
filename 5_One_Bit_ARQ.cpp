
#include <iostream>
using namespace std;

int main() {
    int frames, failFrame, seq = 0;

    cout << "--- STOP AND WAIT ARQ ---\n";

    cout << "Enter number of frames: ";
    cin >> frames;

    cout << "Enter frame number to fail (0 for none): ";
    cin >> failFrame;

    for (int i = 1; i <= frames; i++) {
        cout << "\n\nSender: Sending Frame " << i
             << " (Seq " << seq << ")";

        if (i == failFrame) {
            cout << "\nReceiver: Frame lost!";
            cout << "\nSender: Timeout!";
            cout << "\nSender: Retransmitting Frame " << i;
        }

        cout << "\nReceiver: Frame " << i << " received";
        cout << "\nReceiver: ACK " << seq << " sent";
        cout << "\nSender: ACK " << seq << " received";

        seq = 1 - seq;
    }

    cout << "\n\nAll frames transmitted successfully!\n";

    return 0;
}
