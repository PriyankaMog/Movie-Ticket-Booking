#include <winsock2.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <ctime>

#pragma comment(lib, "ws2_32.lib")

// Read HTML file
std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) return "<h1>404 - File Not Found</h1>";

    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

// Decode %20 to space
std::string decodeURL(std::string value) {
    size_t pos;
    while ((pos = value.find("%20")) != std::string::npos) {
        value.replace(pos, 3, " ");
    }
    return value;
}

// Extract query parameter safely
std::string getValue(const std::string& request, const std::string& key) {
    size_t start = request.find(key + "=");
    if (start == std::string::npos) return "N/A";

    start += key.length() + 1;
    size_t end = request.find("&", start);

    std::string value = request.substr(start, end - start);
    return decodeURL(value);
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 10);

    std::cout << "Server running at http://localhost:8080/home.html\n";

    while (true) {

        SOCKET client = accept(serverSocket, NULL, NULL);

        char buffer[4096] = {0};
        recv(client, buffer, sizeof(buffer), 0);

        std::string request(buffer);
        std::string content;

        // HOME
        if (request.find("GET /home.html") != std::string::npos ||
            request.find("GET / ") != std::string::npos) {

            content = readFile("home.html");
        }
        // BOOKING PAGE
        else if (request.find("GET /index.html") != std::string::npos) {

            content = readFile("index.html");
        }
        // CONFIRM + SAVE DATA
        else if (request.find("GET /confirm.html") != std::string::npos) {

            std::string customer = getValue(request, "customer");
            std::string movie = getValue(request, "movie");
            std::string ticketsStr = getValue(request, "tickets");
            std::string time = getValue(request, "time");

            int tickets = std::stoi(ticketsStr);

            // Movie price logic
            int price = 200;
            if (movie == "Chhaava") price = 250;
            else if (movie == "Thamma") price = 300;
            else if (movie == "Zootopia 2") price = 220;
            else if (movie == "Dude") price = 240;
            else if (movie == "Aaryan") price = 260;
            else if (movie == "Mahavatar Narsimha") price = 230;
            else if (movie == "Fighter") price = 280;
            else if (movie == "Leo") price = 270;
            else if (movie == "Captain Miller") price = 250;
            else if (movie == "Hanu-Man") price = 290;
            else if (movie == "Salaar") price = 300;
            else if (movie == "Manjummel Boys") price = 210;
            else if (movie == "Premalu") price = 220;
            else if (movie == "Dune Part Two") price = 350;
            else if (movie == "Deadpool & Wolverine") price = 400;
            else if (movie == "UI") price = 200;
            else if (movie == "Bagheera") price = 240;
            else if (movie == "Bheema") price = 260;

            int total = tickets * price;

            // Date & time
            std::time_t now = std::time(0);
            std::string date = std::ctime(&now);

            // Save to file
            std::ofstream file("booking.txt", std::ios::app);
            file << customer << " | " << movie << " | "
                 << tickets << " | Rs." << total << " | " << date;
            file.close();

            content = readFile("confirm.html");
        }
        // VIEW BOOKINGS
        else if (request.find("GET /bookings") != std::string::npos) {

            content = "<h1>All Bookings</h1><pre>";
            content += readFile("booking.txt");
            content += "</pre>";
        }
        else {
            content = "<h1>404 - Page Not Found</h1>";
        }

        std::string response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: " + std::to_string(content.length()) +
            "\r\n\r\n" + content;

        send(client, response.c_str(), response.length(), 0);
        closesocket(client);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}