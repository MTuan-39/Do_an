# BÁO CÁO PHẦN MỀM ĐIỀU KHIỂN ĐỘNG CƠ DC SERVO

## 1. Mục tiêu firmware
Firmware được thiết kế nhằm mục đích điều khiển vị trí và vận tốc của động cơ DC Servo có gắn Encoder thông qua vi điều khiển STM32F103C8T6. Hệ thống đảm bảo các yêu cầu kỹ thuật sau:
* Đọc tín hiệu phản hồi từ Encoder (kênh A và B) bằng bộ ngoại vi Timer ở chế độ Encoder Mode để xác định chính xác góc quay và hướng của động cơ.
* Thực hiện thuật toán điều khiển PID (Proportional - Integral - Derivative) trong ngắt định thời (Timer Interrupt) để tính toán tín hiệu điều khiển PWM xuất ra Driver.
* Giám sát hệ thống, nhận lệnh điều khiển và hiển thị các thông số thời gian thực phục vụ quá trình vận hành và kiểm tra sản phẩm thực tế.

---

## 2. Kiến trúc tổng thể
Mã nguồn dự án được tổ chức theo cấu trúc chuẩn của hệ sinh thái STM32CubeIDE, tách biệt rõ ràng giữa tầng cấu trúc phần cứng (HAL), các file xử lý ngắt hệ thống và thư viện thuật toán do người dùng phát triển:

```text
Core
 ├── Inc
 │    ├── main.h
 │    ├── pid.h
 │    ├── stm32f1xx_hal_conf.h
 │    └── stm32f1xx_it.h
 ├── Src
 │    ├── main.c
 │    ├── pid.c
 │    ├── stm32f1xx_hal_msp.c
 │    ├── stm32f1xx_it.c
 │    ├── syscalls.c
 │    ├── sysmem.c
 │    └── system_stm32f1xx.c
 └── Startup
      └── startup_stm32f103c8tx.s
