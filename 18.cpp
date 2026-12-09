#include <iostream>
#include <string>
#include <winsock2.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

SOCKET clients[10];
int cnt = 0;

DWORD WINAPI handleClient(LPVOID p) {
    SOCKET c = (SOCKET)(uintptr_t)p;
    char buf[1024];
    int n;
    while ((n = recv(c, buf, sizeof(buf), 0)) > 0) {
        for (int i = 0; i < cnt; i++)
            if (clients[i] != c) send(clients[i], buf, n, 0);
    }
    closesocket(c);
    return 0;
}

DWORD WINAPI recvMsg(LPVOID p) {
    SOCKET s = (SOCKET)(uintptr_t)p;
    char buf[1024];
    int n;
    while ((n = recv(s, buf, sizeof(buf), 0)) > 0)
        cout << "\n" << string(buf, n) << "\n> ";
    return 0;
}

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int role;
    cout << "1.Server 2.Client: "; cin >> role;

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);

    if (role == 1) {
        addr.sin_addr.s_addr = INADDR_ANY;
        bind(s, (sockaddr*)&addr, sizeof(addr));
        listen(s, 5);
        cout << "Server ready...\n";

        while (true) {
            SOCKET c = accept(s, NULL, NULL);
            if (cnt >= 10) { closesocket(c); continue; }
            clients[cnt++] = c;
            CreateThread(NULL, 0, handleClient, (LPVOID)(uintptr_t)c, 0, NULL);
        }
    } else {
        string ip, name, msg;
        cout << "Server IP: "; cin >> ip;
        cout << "Name: "; cin >> name;
        addr.sin_addr.s_addr = inet_addr(ip.c_str());

        if (connect(s, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
            cout << "Connection failed!\n";
            return 1;
        }

        CreateThread(NULL, 0, recvMsg, (LPVOID)(uintptr_t)s, 0, NULL);

        cin.ignore();
        cout << "> ";
        while (getline(cin, msg) && msg != "/exit") {
            msg = name + ": " + msg;
            send(s, msg.c_str(), msg.size(), 0);
            cout << "> ";
        }
        shutdown(s, SD_SEND);
    }

    closesocket(s);
    WSACleanup();
}