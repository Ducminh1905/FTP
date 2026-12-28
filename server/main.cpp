// ===== file: server/main.cpp =====
#include "FileServer.hpp"
#include <string>

using namespace std;

// Entry point của server: đọc cấu hình tối thiểu, khởi tạo FileServer và bắt đầu vòng lặp phục vụ.
int main(int argc, char *argv[]) {
    string root_dir = "./data";
    int port = 5051;
    if (argc > 1) port = stoi(argv[1]);

    FileServer server(root_dir, port);
    server.run();
    return 0;
}
