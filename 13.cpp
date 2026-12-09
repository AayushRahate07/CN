#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

struct Packet
{
    int seq, size;
    char data[1024];
};

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int role, type;
    cout << "1.Server 2.Client: ";
    cin >> role;
    cout << "1.Script 2.Text 3.Audio 4.Video: ";
    cin >> type;

    string files[] = {"script.py", "text.txt", "audio.mp3", "video.mp4"};
    string fname = files[type - 1];

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);

    if (role == 1)
    {
        addr.sin_addr.s_addr = INADDR_ANY;
        bind(s, (sockaddr *)&addr, sizeof(addr));

        ofstream out("received_" + fname, ios::binary);
        sockaddr_in cli{};
        int len = sizeof(cli), exp = 0;
        Packet p;

        while (true)
        {
            if (recvfrom(s, (char *)&p, sizeof(p), 0, (sockaddr *)&cli, &len) <= 0)
                continue;
            if (p.seq == exp)
            {
                if (p.size > 0)
                    out.write(p.data, p.size);
                exp++;
            }
            sendto(s, (char *)&p.seq, sizeof(int), 0, (sockaddr *)&cli, len);
            if (p.size == 0 && p.seq == exp - 1)
                break;
        }
        cout << "Saved: received_" << fname << endl;
    }
    else
    {
        string ip;
        cout << "Server IP: ";
        cin >> ip;
        addr.sin_addr.s_addr = inet_addr(ip.c_str());

        ifstream in(fname, ios::binary);
        if (!in)
        {
            cout << "File not found!\n";
            return 1;
        }

        DWORD to = 1000;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char *)&to, sizeof(to));

        Packet p{};
        int seq = 0, ack;
        bool done = false;
        while (!done)
        {
            in.read(p.data, sizeof(p.data));
            p.seq = seq++;
            p.size = in.gcount();
            if (p.size == 0)
                done = true;

            int tries = 0;
            bool received = false;

            while (tries < 10)
            {
                sendto(s, (char *)&p, sizeof(p), 0,
                       (sockaddr *)&addr, sizeof(addr));

                if (recvfrom(s, (char *)&ack, sizeof(ack), 0,
                             NULL, NULL) == sizeof(ack) &&
                    ack == p.seq)
                {
                    received = true;
                    break;
                }

                tries++;
            }

            if (!received)
            {
                cout << "Failed!\n";
                return 1;
            }
        }
        cout << "Sent: " << fname << endl;
    }

    closesocket(s);
    WSACleanup();
}