#

#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int role, mode;
    cout << "1.Server  2.Client: ";
    cin >> role;
    cout << "1.Hello   2.File: ";
    cin >> mode;

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);

    if (role == 1)
    {
        addr.sin_addr.s_addr = INADDR_ANY;
        bind(s, (sockaddr *)&addr, sizeof(addr));
        listen(s, 1);

        SOCKET c = accept(s, NULL, NULL);
        char buf[1024] = {};

        if (mode == 1)
        {
            recv(c, buf, sizeof(buf), 0);
            cout << "Client: " << buf << endl;
            send(c, "Hello from server!", 18, 0);
        }
        else
        {
            ofstream out("test.txt", ios::binary);
            int n;
            while ((n = recv(c, buf, sizeof(buf), 0)) > 0)
                out.write(buf, n);
            cout << "File received!\n";
        }
        closesocket(c);
    }
    else
    {
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        connect(s, (sockaddr *)&addr, sizeof(addr));
        char buf[1024] = {};

        if (mode == 1)
        {
            send(s, "Hello from client!", 18, 0);
            recv(s, buf, sizeof(buf), 0);
            cout << "Server: " << buf << endl;
        }
        else
        {
            ifstream in("test.txt", ios::binary);
            if (!in)
            {
                cout << "test.txt not found!\n";
                closesocket(s);
                WSACleanup();
                return 1;
            }
            while (in.read(buf, sizeof(buf)) || in.gcount() > 0)
                send(s, buf, in.gcount(), 0);
            shutdown(s, SD_SEND);
            cout << "File sent!\n";
        }
    }

    closesocket(s);
    WSACleanup();
    return 0;
}