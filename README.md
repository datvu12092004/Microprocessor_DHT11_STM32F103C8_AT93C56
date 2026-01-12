README - Ứng dụng STM32 đọc cảm biến DHT11, 
          lưu trữ EEPROM và hiển thị LCD
File README.txt này là hướng dẫn dùng fil .zip, cụ thể:

1. Thông tin đề tài
-------------------
Tên đề tài  : Ứng dụng STM32 đọc cảm biến DHT11, lưu trữ EEPROM và hiển thị LCD

2. Mô tả hệ thống
------------------
Hệ thống sử dụng vi điều khiển STM32F103C8T6 để:
- Đọc dữ liệu nhiệt độ, độ ẩm từ cảm biến DHT11
- Lưu dữ liệu vào bộ nhớ EEPROM AT93C56 qua giao tiếp SPI
- Hiển thị dữ liệu lên LCD 16x2 thông qua giao tiếp I2C

Toàn bộ dữ liệu được xử lý và hiển thị theo chu kỳ 2 giây/lần.

3. Danh sách thư mục
---------------------
├── 01_BÁO CÁO BTL VXL.pdf        - File báo cáo chính thức
│   
│
├── 02_Project Keilc v5/
│   ├── DebugConfig               
│   ├── Listings               
│   ├── Objects             
│   ├── RTE
│   ├── StdPeriph
│   ├── BTL126.cproject
│   ├── BTL126.csolution
│   ├── BTL126.uvguix.tien
│   ├── BTL126.uvoptx
│   ├── Code báo cáo-phiên bản cuối - Phiên bản code cuối cùng
│          ├── main.c                      - Chương trình chính
│          ├── config.h /config.c          - Định nghĩa chân và hàm chung
│          ├── dht11.c / dht11.h           - Giao tiếp với cảm biến DHT11
│          ├── lcd_i2c.c / lcd_i2c.h       - Giao tiếp LCD I2C
│          ├── eeprom_93c56.c / .h         - Giao tiếp EEPROM AT93C56 qua SPI
│          ├── delay.c / delay.h           - Tạo độ trễ (ms/us)
│          └── stm32f10x_conf.h            - Cấu hình thư viện ngoại vi sử dụng
│   ├── BTL126.uvprojx
│
├── 03_Một số phiên bản code ban đầu, lỗi/                 
│   ├── chương trình tính trung bình lỗi.txt
│   ├── main.c ban đầu
│   ├── main.c chưa có báo  đầy eeprom
│
├── 04_Kết quả mạch thực tế/
│   ├── video lần đầu lấy dữ liệu thành công.mp4
│   ├── video chạy mạch báo cáo.mp4
│   ├── kiểm tra mạch trước ngày báo cáo.mp4
│   └── thông báo khi báo đầy EEPROM.jpg
│   └── mạch báo cáo.jpg
│   └── lỗi khi tính trung bình giá trị.jpg
│   └── lỗi khi cố đọc từ EEPROM.jpg
│   └── biểu đồ nhiệt độ theo thời gian.jpg
│
├── 05_Datasheet linh kiện đối chiếu/
│   ├── 93C56-Pinout.jpg       
│   └── STM32Pinout.jpg       
│   └── AT93C46.pdf 
│   └── DHT11-Technical-Data-Sheet-Translated-Version-1143054.pdf 
│   └── I2C_1602_LCD.pdf   
│   └── M93C86.pdf
│   └── PCF8574.pdf
│   └── STM32_reference_manual.pdf
└── 06_Link các video đã tham khảo.txt        // link một số video em đã xem trong quá trình làm đề tài
│
└── 07_README.txt 


