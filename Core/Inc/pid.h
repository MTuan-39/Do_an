#ifndef PID_H
#define PID_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Cấu trúc dữ liệu bộ điều khiển PID (Sử dụng cho cả điều khiển Vị trí và Vận tốc)
 */
typedef struct {
    // Các hệ số cấu hình PID
    float Kp;               /**< Hệ số tỷ lệ (Proportional gain) */
    float Ki;               /**< Hệ số tích phân (Integral gain) */
    float Kd;               /**< Hệ số vi phân (Derivative gain) */
    float Ts;               /**< Chu kỳ lấy mẫu (Sampling time tính bằng giây) */

    // Giới hạn chống bão hòa (Anti-windup / Saturation)
    float OutMax;           /**< Giá trị giới hạn trên của đầu ra */
    float OutMin;           /**< Giá trị giới hạn dưới của đầu ra */

    // Các biến trạng thái trong quá trình tính toán
    float Error;            /**< Sai số hiện tại: e(k) = Setpoint - Feedback */
    float PreError;         /**< Sai số ở chu kỳ trước: e(k-1) */
    float Integral;         /**< Giá trị tích lũy thành phần tích phân (Sử dụng phương pháp hình chữ nhật) */
    float Derivative;       /**< Tỷ lệ thay đổi của sai số (Sử dụng phương pháp sai phân lùi) */
    float Output;           /**< Tín hiệu điều khiển đầu ra u(k) sau khi giới hạn */
} PID_Controller;

/**
 * @brief Khởi tạo các tham số ban đầu cho bộ điều khiển PID
 * @param pid Con trỏ quản lý cấu trúc PID
 * @param kp Hệ số tỷ lệ
 * @param ki Hệ số tích phân
 * @param kd Hệ số vi phân
 * @param ts Chu kỳ lấy mẫu (đơn vị: giây)
 * @param out_min Giới hạn dưới của tín hiệu đầu ra
 * @param out_max Giới hạn trên của tín hiệu đầu ra
 */
void PID_Init(PID_Controller *pid, float kp, float ki, float kd, float ts, float out_min, float out_max);

/**
 * @brief Hàm tính toán toán học của bộ điều khiển PID theo chu kỳ Ts
 * @param pid Con trỏ quản lý cấu trúc PID
 * @param setpoint Giá trị đặt mong muốn (Vận tốc hoặc Vị trí đặt)
 * @param feedback Giá trị phản hồi thực tế từ cảm biến (Encoder)
 * @return float Tín hiệu điều khiển đầu ra u(k) đã qua bộ giới hạn Saturation
 */
float PID_Compute(PID_Controller *pid, float setpoint, float feedback);

/**
 * @brief Hàm reset các biến trạng thái trung gian (Dùng khi cần dừng/khởi động lại hệ thống)
 * @param pid Con trỏ quản lý cấu trúc PID
 */
void PID_Reset(PID_Controller *pid);

#ifdef __cplusplus
}
#endif

#endif /* PID_H */
