#include "config.h"

// Định nghĩa mật khẩu mặc định để mở tủ thuốc
const char PASSWORD[] = "1234";

// Định nghĩa danh sách các thẻ RFID hợp lệ được phép mở cửa
// Mỗi thẻ có UID gồm 4 byte (có thể thay đổi các giá trị này để khớp với thẻ thực tế)
const uint8_t VALID_UIDS[][4] = {
    {0x82, 0xEF, 0xC8, 0x05}, // Thẻ trắng của bạn
    {0xD1, 0x1D, 0x49, 0x01}  // Thẻ xanh của bạn
};

// Tính toán số lượng thẻ RFID hợp lệ dựa trên kích thước mảng
const uint8_t VALID_UID_COUNT = sizeof(VALID_UIDS) / sizeof(VALID_UIDS[0]);
