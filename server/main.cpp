#include <sockpp/tcp_acceptor.h>
#include <iostream>
#include <fstream>
#include <cstdint>
#include <string>

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#endif

int main() {
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
    sockpp::tcp_acceptor acc(12345);
    if (!acc) {
       std::cerr << "Server creating error: " << acc.last_error_str() << "\n";
       return 1;
    }

    std::cout << "==============================\n";
    std::cout << "Server online\n";
    std::cout << "==============================\n";

    while (true) {
        std::cout << "\nWaiting for connection...\n";
        sockpp::tcp_socket sock = acc.accept();
        if (!sock) {
            std::cerr << "Connection error: " << acc.last_error_str() << "\n";
            continue;
        }
        std::cout << "\n==============================\n";
        std::cout << "Client online\n";
        std::cout << "==============================\n";

        uint32_t name_length = 0;
        ssize_t n1 = sock.read(&name_length, sizeof(name_length));
        if (n1 != sizeof(name_length)) {
            std::cerr << "Reading size of filename error\n";
            continue;
        }
        std::string filename(name_length, '\0');
        ssize_t n_name = sock.read(&filename[0], name_length);
        if (n_name != static_cast<ssize_t>(name_length)) {
            std::cerr << "Reading filename error\n";
            continue;
        }
        std::cout << "\n==============================\n";
        std::cout << "Filename: " << filename << "\n";
        uint32_t file_size = 0;
        ssize_t n2 = sock.read(&file_size, sizeof(file_size));
        if (n2 != sizeof(file_size)) {
            std::cerr << "Reading size of file error\n";
            continue;
        }
        std::cout << "Size: " << file_size << " bytes\n";
        std::cout << "==============================\n";
        std::cout << "Progress:\n";

        std::string save_path = "./" + filename;
        std::ofstream output(save_path, std::ios::binary);
        if (!output.is_open()) {
            std::cerr << "Creating file error\n";
            continue;
        }
        char buf[4096];
        uint32_t received = 0;
        while (received < file_size) {
            size_t remaining = file_size - received;
            size_t to_read = (sizeof(buf) < remaining) ? sizeof(buf) : remaining;
            ssize_t n = sock.read(buf, to_read);
            if (n <= 0) {
               std::cerr << "Lost connection\n";
               break;
           }
           output.write(buf, n);
           received += static_cast<uint32_t>(n);
           std::cout << received << " from " << file_size << " bytes\n";
        }
        output.close();
        std::cout << "==============================\n";
        std::cout << "File saved: " << filename << "\n";
        std::cout << "==============================\n";

        std::cout << "\n==============================\n";
        std::cout << "Menu\n";
        std::cout << "==============================\n";
        std::cout << "1. Wait for another client\n";
        std::cout << "0. Server off\n";
        std::cout << "==============================\n";
        std::cout << "Your choice: ";
        std::string choice;
        std::getline(std::cin, choice);
        std::cout << "==============================\n";
        if (choice == "0") {
            std::cout << "\n==============================\n";
            std::cout << "Server offline\n";
            std::cout << "==============================\n";
            break;
        }
    }
    return 0;
}