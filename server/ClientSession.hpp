// ===== file: server/ClientSession.hpp =====
#pragma once
#include <cstdint> 
#include <string>
#include <vector>

using namespace std;

class FileServer;

// Đại diện cho một kết nối TCP; phân tích lệnh và chuyển lệnh tới filesystem/SQLite rồi trả response.
class ClientSession {
public:
    ClientSession(int sockfd, FileServer &server);
    ~ClientSession();
    // Đọc từng dòng lệnh từ socket cho tới khi client ngắt kết nối hoặc có lỗi.
    void run();

private:
    // Định tuyến command theo giao thức text và yêu cầu đăng nhập trước nghiệp vụ bảo vệ.
    bool handle_command(const string &line);
    // Xác thực tài khoản qua SQLite, đánh dấu online và nạp quota cho session.
    bool cmd_auth(const vector<string> &tokens);
    bool cmd_register(const vector<string> &tokens);
    // Nhận dữ liệu nhị phân theo chunk, ghi file tạm, cập nhật quota/DB rồi đổi tên hoàn tất.
    bool cmd_upload(const vector<string> &tokens);
    // Kiểm tra ACL trước khi đọc file và stream dữ liệu từ filesystem về TCP client.
    bool cmd_download(const vector<string> &tokens);
    // Đọc .txt; tùy yêu cầu có thể giữ edit lock và gửi kèm version hash.
    bool cmd_get_text(const vector<string> &tokens);
    // Ghi nội dung .txt sau khi kiểm tra quyền, lock chỉnh sửa và quota.
    bool cmd_put_text(const vector<string> &tokens);
    bool cmd_logout();
    bool cmd_stats();
    bool cmd_who();
    bool cmd_ping();

    bool cmd_list_db(const vector<string> &tokens);
    
    // File operations
    bool cmd_create_folder(const vector<string> &tokens);
    bool cmd_delete(const vector<string> &tokens);
    bool cmd_rename(const vector<string> &tokens);
    bool cmd_move(const vector<string> &tokens);
    bool cmd_copy(const vector<string> &tokens);
    bool cmd_restore(const vector<string> &tokens);
    bool cmd_list_deleted(const vector<string> &tokens);
    
    // Pause/Continue
    bool cmd_pause_upload(const vector<string> &tokens);
    bool cmd_continue_upload(const vector<string> &tokens);
    bool cmd_pause_download(const vector<string> &tokens);
    bool cmd_continue_download(const vector<string> &tokens);
    
    // Permissions
    // Cập nhật ACL view/download/edit cho file hoặc toàn bộ cây thư mục.
    bool cmd_set_permission(const vector<string> &tokens);
    bool cmd_check_permission(const vector<string> &tokens);
    bool cmd_list_acl(const vector<string> &tokens);

    // Unzip
    // Giải nén ZIP, kiểm tra quota và đồng bộ các entry mới vào SQLite.
    bool cmd_unzip(const vector<string> &tokens);

    uint64_t compute_disk_usage(const string &base_dir);
    bool ensure_authenticated();
    uint64_t file_size(const string &path);
    bool check_file_permission(const string &path,
                               bool need_view,
                               bool need_download,
                               bool need_edit,
                               int &owner_id_out,
                               string &owner_user_out,
                               int &file_id_out,
                               uint64_t &size_out,
                               bool &is_folder_out);

    int sockfd_;
    FileServer &server_;
    string username_;
    int user_id_ = 0;
    bool authenticated_ = false;
    bool counted_online_ = false;
};
