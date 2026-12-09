
#include <iostream>
#include <winsock2.h>
#include <cmath>
#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main()
{
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int role, mode, op;
    double a, b, result;
    string ip;

    cout << "1.Server 2.Client: ";
    cin >> role;
    cout << "1.Arithmetic 2.Trigonometry: ";
    cin >> mode;

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (role == 1)
    {
        bind(s, (sockaddr *)&addr, sizeof(addr));
        listen(s, 1);
        cout << "Server waiting...\n";

        SOCKET c = accept(s, NULL, NULL);

        recv(c, (char *)&op, sizeof(op), 0);
        recv(c, (char *)&a, sizeof(a), 0);

        if (mode == 1)
        {
            recv(c, (char *)&b, sizeof(b), 0);

            if (op == 1) result = a + b;
            if (op == 2) result = a - b;
            if (op == 3) result = a * b;
            if (op == 4) result = a / b;
        }
        else
        {
            a = a * 3.14159 / 180;

            if (op == 1) result = sin(a);
            if (op == 2) result = cos(a);
            if (op == 3) result = tan(a);
        }

        send(c, (char *)&result, sizeof(result), 0);
        cout << "Result: " << result << endl;
        closesocket(c);
    }
    else
    {
        cout << "Server IP: ";
        cin >> ip;

        addr.sin_addr.s_addr = inet_addr(ip.c_str());

        connect(s, (sockaddr *)&addr, sizeof(addr));

        cout << (mode == 1 ?
            "1.Add 2.Sub 3.Mul 4.Div: " :
            "1.Sin 2.Cos 3.Tan: ");
        cin >> op;

        cout << "Enter number: ";
        cin >> a;

        send(s, (char *)&op, sizeof(op), 0);
        send(s, (char *)&a, sizeof(a), 0);

        if (mode == 1)
        {
            cout << "Enter second number: ";
            cin >> b;
            send(s, (char *)&b, sizeof(b), 0);
        }

        recv(s, (char *)&result, sizeof(result), 0);
        cout << "Result: " << result << endl;
    }

    closesocket(s);
    WSACleanup();
}
