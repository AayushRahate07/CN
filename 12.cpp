
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(2, &w);

    int role;
    cout << "1. Server  2. Client: ";
    cin >> role;

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (role == 1)
    {
        bind(s, (sockaddr *)&addr, sizeof(addr));
        listen(s, 1);

        cout << "Waiting for client...\n";
        SOCKET c = accept(s, NULL, NULL);

        ofstream file("received.mp3", ios::binary);
        char buffer[1024];
        int n;

        while ((n = recv(c, buffer, sizeof(buffer), 0)) > 0)
            file.write(buffer, n);

        file.close();
        cout << "Audio file received!\n";
        closesocket(c);
    }
    else
    {
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        connect(s, (sockaddr *)&addr, sizeof(addr));

        ifstream file("audio.mp3", ios::binary);
        char buffer[1024];

        while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
            send(s, buffer, file.gcount(), 0);

        shutdown(s, SD_SEND);
        file.close();

        cout << "Audio file sent!\n";
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
