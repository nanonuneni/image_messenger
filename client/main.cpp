#include <sockpp/tcp_connector.h>
#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>
#include <vector>
#include <cstdint>

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#endif
int main() {
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
    sockpp::tcp_connector conn;

    std::cout << "==============================\n";
    std::cout << "Enter server IP: ";
    std::string server_ip;
    std::getline(std::cin, server_ip);
    std::cout << "==============================\n";
    if (server_ip.empty()) {
        std::cerr << "IP not entered\n";
        return 1;
    }
    if (!conn.connect(sockpp::inet_address(server_ip, 12345))) {
        std::cerr << "Error connection to " << server_ip << "\n";
        return 1;
    }
    std::cout << "\nConnect to server\n";
    std::cout << "\n==============================\n";
    std::cout << "Path to image: ";
    std::string filepath;
    std::getline(std::cin, filepath);
    std::cout << "==============================\n";
    if (filepath.empty()) {
       std::cerr << "Empty path\n";
       return 1;
    }

    std::cout << "\n==============================\n";
    std::filesystem::path path(filepath);
    std::string filename = path.filename().string();
    std::cout << "Filename: " << filename << "\n";
    uint32_t name_length = static_cast<uint32_t>(filename.length());
    conn.write_n(&name_length, sizeof(name_length));
    conn.write_n(filename.c_str(), filename.length());
    
    std::ifstream image(path, std::ios::binary);
    if (!image.is_open()) {
        std::cerr << "Error open " << filepath << " \n";
        return 1;
    }
    image.seekg(0, std::ios::end);
    auto size = image.tellg();
    image.seekg(0, std::ios::beg);
    std::cout << "Size: " << size << " bytes\n";
    std::cout << "==============================\n";
    std::vector<char> buffer(size);
    image.read(buffer.data(), size);
    std::cout << "Download in memory: " << buffer.size() << " bytes\n";
    uint32_t file_size = static_cast<uint32_t>(buffer.size());
    conn.write_n(&file_size, sizeof(file_size));
    conn.write_n(buffer.data(), buffer.size());
    std::cout << "==============================\n";
    std::cout << "File sent \n";
    std::cout << "==============================\n";
    
    return 0;
}