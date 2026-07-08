#include "pid.h"

void PID_Init(PID_Controller *pid, float kp, float ki, float kd, float ts, float out_min, float out_max) {
    // Gán các tham số hệ số và chu kỳ
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;
    pid->Ts = ts;

    // Gán giới hạn bão hòa đầu ra
    pid->OutMin = out_min;
    pid->OutMax = out_max;

    // Reset toàn bộ các biến trạng thái về 0
    PID_Reset(pid);
}

float PID_Compute(PID_Controller *pid, float setpoint, float feedback) {
    // 1. Tính toán sai số hiện tại e(k)
    pid->Error = setpoint - feedback;

    // 2. Tính toán thành phần tích phân: ∫e(t)dt ≈ Σ (e(k) * Ts)
    pid->Integral += pid->Error * pid->Ts;

    // 3. Tính toán thành phần vi phân: de(t)/dt ≈ (e(k) - e(k-1)) / Ts
    if (pid->Ts > 0.0f) {
        pid->Derivative = (pid->Error - pid->PreError) / pid->Ts;
    } else {
        pid->Derivative = 0.0f;
    }

    // 4. Tổng hợp phương trình PID đầy đủ: u(k) = Kp*e(k) + Ki*∫e(t)dt + Kd*(de(t)/dt)
    pid->Output = (pid->Kp * pid->Error) + (pid->Ki * pid->Integral) + (pid->Kd * pid->Derivative);

    // 5. Thuật toán chống bão hòa tích phân (Anti-windup) kết hợp giới hạn Saturation đầu ra
    if (pid->Output > pid->OutMax) {
        // Nếu đầu ra vượt ngưỡng max, ghim đầu ra ở mức max
        pid->Output = pid->OutMax;
        // Khấu trừ/Chống tích lũy thêm tích phân để tránh hiện tượng vọt lố kéo dài
        pid->Integral -= pid->Error * pid->Ts;
    }
    else if (pid->Output < pid->OutMin) {
        // Nếu đầu ra thấp hơn ngưỡng min, ghim đầu ra ở mức min
        pid->Output = pid->OutMin;
        // Khấu trừ/Chống tích lũy thêm tích phân
        pid->Integral -= pid->Error * pid->Ts;
    }

    // 6. Lưu lại sai số hiện tại làm sai số chu kỳ trước cho lần tính toán sau: e(k-1) = e(k)
    pid->PreError = pid->Error;

    // Trả về tín hiệu điều khiển cuối cùng
    return pid->Output;
}

void PID_Reset(PID_Controller *pid) {
    pid->Error = 0.0f;
    pid->PreError = 0.0f;
    pid->Integral = 0.0f;
    pid->Derivative = 0.0f;
    pid->Output = 0.0f;
}
