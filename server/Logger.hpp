// ===== file: server/Logger.hpp =====
#pragma once
#include <fstream>
#include <mutex>
#include <string>
#include <chrono>
#include <iomanip>

using namespace std;

// Logger tập trung ghi audit hoạt động của client; mutex bảo vệ khi nhiều session ghi đồng thời.
class Logger {
public:
    explicit Logger(const string &filename);
    void log(const string &user, const string &msg);

private:
    ofstream out_;
    mutex mtx_;
};
