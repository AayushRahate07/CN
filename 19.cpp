#include <iostream>
#include <string>
#include <winsock2.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

sockaddr_in clients[10];
int cnt = 0;
bool running = true;

bool same(sockaddr_in a, sockaddr_in b) {
    return a.sin_addr.s_addr == b.sin_addr.s_addr && a.sin_port == b.sin_port;
}

DWORD WINAPI serverThread(LPVOID p) {
    SOCKET s = (SOCKET)(uintptr_t)p;
    char buf[1024];
    sockaddr_in from;
    int len, n;

    while (running) {
        len = sizeof(from);
        n = recvfrom(s, buf, sizeof(buf), 0, (sockaddr*)&from, &len);
        if (n <= 0) continue;

        bool found = false;
        for (int i = 0; i < cnt; i++)
            if (same(clients[i], from)) found = true;
        if (!found && cnt < 10) clients[cnt++] = from;

        for (int i = 0; i < cnt; i++)
            if (!same(clients[i], from))
                sendto(s, buf, n, 0, (sockaddr*)&clients[i], sizeof(clients[i]));
    }
    return 0;
}

DWORD WINAPI clientRecv(LPVOID p) {
    SOCKET s = (SOCKET)(uintptr_t)p;
    char buf[1024];
    int n;
    while (running) {
        n = recvfrom(s, buf, sizeof(buf), 0, NULL, NULL);
        if (n > 0) cout << "\n" << string(buf, n) << "\n> ";
    }
    return 0;
}

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int role;
    cout << "1.Server 2.Client: "; cin >> role;

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);

    DWORD to = 500;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&to, sizeof(to));

    if (role == 1) {
        addr.sin_addr.s_addr = INADDR_ANY;
        bind(s, (sockaddr*)&addr, sizeof(addr));

        HANDLE h = CreateThread(NULL, 0, serverThread, (LPVOID)(uintptr_t)s, 0, NULL);
        cout << "Server ready. Press Enter to stop...\n";
        cin.ignore(); cin.get();

        running = false;
        closesocket(s);
        WaitForSingleObject(h, INFINITE);
    } else {
        string ip, name, msg;
        cout << "Server IP: "; cin >> ip;
        cout << "Name: "; cin >> name;
        addr.sin_addr.s_addr = inet_addr(ip.c_str());

        sockaddr_in local{};
        local.sin_family = AF_INET;
        local.sin_addr.s_addr = INADDR_ANY;
        bind(s, (sockaddr*)&local, sizeof(local));

        HANDLE h = CreateThread(NULL, 0, clientRecv, (LPVOID)(uintptr_t)s, 0, NULL);

        string join = name + " joined!";
        sendto(s, join.c_str(), join.size(), 0, (sockaddr*)&addr, sizeof(addr));

        cin.ignore();
        cout << "> ";
        while (getline(cin, msg) && msg != "/exit") {
            msg = name + ": " + msg;
            sendto(s, msg.c_str(), msg.size(), 0, (sockaddr*)&addr, sizeof(addr));
            cout << "> ";
        }

        running = false;
        closesocket(s);
        WaitForSingleObject(h, INFINITE);
    }

    WSACleanup();
}