
# PT-TKTT
# ĐỀ 2: BÀI TOÁN NGƯỜI BÁN HÀNG – TSP

## 1. Giới thiệu

Chương trình được xây dựng phục vụ tiểu luận môn Phân tích và thiết kế thuật toán với đề tài Bài toán người bán hàng (Traveling Salesman Problem – TSP).

Cho n thành phố và ma trận khoảng cách giữa các thành phố. Yêu cầu tìm hành trình xuất phát từ thành phố 0, đi qua mỗi thành phố còn lại đúng một lần và quay trở về thành phố xuất phát sao cho tổng chi phí nhỏ nhất.

Chương trình hỗ trợ 5 giải thuật theo các chiến lược thiết kế khác nhau, kiểm thử tính đúng đắn, đo đạc thực nghiệm và trực quan hóa kết quả trên Web.

## 2. Công nghệ sử dụng

- Ngôn ngữ lập trình: C++17 trở lên.
- Môi trường phát triển C++: Microsoft Visual Studio.
- Môi trường phát triển Web: Visual Studio Code.
- Công nghệ Web: HTML, CSS, JavaScript.
- Thư viện vẽ biểu đồ: Chart.js.
- Định dạng dữ liệu đầu vào: TXT.
- Định dạng số liệu thực nghiệm: CSV.
- Chế độ biên dịch khuyến nghị khi thực nghiệm: Release x64.

## 3. Các giải thuật được sử dụng

| Giải thuật | Chiến lược | Loại lời giải |
| --- | --- | --- |
| Brute Force | Vét cạn | Chính xác |
| Held-Karp | Quy hoạch động | Chính xác |
| Branch and Bound | Nhánh cận | Chính xác |
| Nearest Neighbor | Tham lam | Gần đúng |
| 2-opt | Cải thiện cục bộ | Gần đúng |

Các giải thuật chính xác đảm bảo tìm được lời giải tối ưu khi được cài đặt đúng và chạy hoàn thành.

Các giải thuật gần đúng ưu tiên tốc độ thực thi nhưng không đảm bảo luôn tìm được lời giải tối ưu.

## 4. Cấu trúc mã nguồn

| Tên file/thư mục | Chức năng |
| --- | --- |
| `TSP.h` | Khai báo giải thuật, cấu trúc kết quả, đọc và kiểm tra dữ liệu |
| `BruteForce.cpp` | Hiện thực giải thuật vét cạn |
| `HeldKarp.cpp` | Hiện thực giải thuật quy hoạch động |
| `BranchBound.cpp` | Hiện thực giải thuật nhánh cận |
| `NearestNeighbor.cpp` | Hiện thực giải thuật tham lam |
| `2OPT.cpp` | Hiện thực giải thuật cải thiện cục bộ |
| `SinhDuLieu.cpp` | Sinh bộ dữ liệu hợp lệ và không hợp lệ |
| `KiemTraDuLieu.cpp` | Kiểm tra tính hợp lệ và đầy đủ của bộ dữ liệu |
| `KiemThuThuatToan.cpp` | Kiểm thử tính đúng đắn của 5 giải thuật |
| `TieuLuan.cpp` | Chương trình chính cho phép người dùng tương tác |
| `ThucNghiem.cpp` | Tự động đo đạc và xuất số liệu thực nghiệm |
| `tests/` | Lưu các bộ dữ liệu đầu vào |
| `results/` | Lưu số liệu thực nghiệm |
| `Web/index.html` | Bố cục giao diện Web |
| `Web/style.css` | Định dạng giao diện Web |
| `Web/script.js` | Xử lý số liệu, tính thống kê và vẽ biểu đồ |
| `Web/data/` | Lưu bộ số liệu thực nghiệm đã đo trước |
| `README.md` | Tài liệu giới thiệu và hướng dẫn sử dụng |

## 5. Bộ dữ liệu

### 5.1. Phân loại dữ liệu

Bộ dữ liệu gồm 140 file, trong đó có 130 file hợp lệ và 10 file không hợp lệ.

| Loại dữ liệu | Số file | Mục đích |
| --- | ---: | --- |
| Random | 95 | Đánh giá hiệu năng trên dữ liệu ngẫu nhiên |
| Uniform | 19 | Khảo sát trường hợp thuận lợi của nhánh cận và 2-opt |
| Hard BnB | 12 | Khảo sát trường hợp bất lợi cho nhánh cận |
| Known | 4 | Kiểm thử với chi phí tối ưu biết trước |
| Invalid | 10 | Kiểm tra khả năng phát hiện và xử lý lỗi |
| **Tổng cộng** | **140** | **130 file hợp lệ và 10 file không hợp lệ** |

- **Random:** Dữ liệu được sinh từ tọa độ ngẫu nhiên của các thành phố và sử dụng khoảng cách Manhattan.
- **Uniform:** Khoảng cách giữa các thành phố khác nhau đều bằng 10. Mọi hành trình hợp lệ có cùng chi phí.
- **Hard BnB:** Chia các thành phố thành hai nhóm, khoảng cách trong nhóm nhỏ và khoảng cách giữa hai nhóm lớn nhằm làm giảm hiệu quả cắt nhánh.
- **Known:** Các bộ test nhỏ có chi phí tối ưu biết trước.
- **Invalid:** Các trường hợp lỗi như trọng số âm, thiếu hoặc thừa phần tử, ma trận không đối xứng và file rỗng.

Hard BnB là dữ liệu bất lợi được thiết kế có chủ đích, không khẳng định là trường hợp xấu nhất tuyệt đối.

### 5.2. Kích thước dữ liệu

Bộ dữ liệu được sinh theo 19 mức kích thước:

```
5, 6, 7, 8, 9, 10, 11, 12,
14, 16, 18, 20,
50, 100, 200, 300, 500, 700, 1000
```

Mỗi mức kích thước có 5 bộ Random và 1 bộ Uniform.

Dữ liệu Hard BnB được sinh tại các mức kích thước không vượt quá 20.

Bộ sinh số ngẫu nhiên sử dụng seed cố định bằng 42 nhằm đảm bảo khả năng tái tạo dữ liệu trong cùng môi trường sinh dữ liệu.

### 5.3. Định dạng file dữ liệu

- Dòng đầu tiên: số lượng thành phố n.
- Các dòng tiếp theo: ma trận khoảng cách kích thước n × n.
- Các phần tử được phân cách bằng khoảng trắng.

Ví dụ nội dung file `known_4_01.txt`:

```text
4
0 10 15 20
10 0 35 25
15 35 0 30
20 25 30 0
```

Chi phí tối ưu của bộ dữ liệu trên là 80.

### 5.4. Quy ước đặt tên file

Ví dụ: `random_100_3.txt`.

| Thành phần | Ý nghĩa |
| --- | --- |
| `random` | Loại dữ liệu |
| `100` | Số lượng thành phố |
| `3` | Số thứ tự bộ dữ liệu |
| `.txt` | Định dạng file văn bản |

### 5.5. Điều kiện dữ liệu hợp lệ

- Số thành phố nằm trong khoảng từ 2 đến 1000.
- Ma trận có đúng n × n phần tử nguyên.
- Trọng số không âm.
- Đường chéo chính bằng 0.
- Ma trận khoảng cách đối xứng.
- Không chứa dữ liệu thừa sau ma trận.

## 6. Hướng dẫn chạy chương trình C++

### 6.1. Chuẩn bị môi trường

1. Mở dự án bằng Microsoft Visual Studio.
2. Cài đặt môi trường phát triển Desktop Development with C++.
3. Chọn chuẩn ngôn ngữ C++17 hoặc mới hơn.
4. Chọn kiến trúc x64.
5. Đảm bảo thư mục làm việc chứa thư mục `tests/` và các file mã nguồn.

### 6.2. Cấu hình biên dịch

Do chương trình có nhiều file chứa hàm `main()`, tại mỗi thời điểm chỉ được biên dịch một file chứa hàm `main()`.

Để bật hoặc tắt một file:

Nhấn chuột phải vào file → Properties → Configuration Properties → General → Excluded From Build.

| Giá trị | Ý nghĩa |
| --- | --- |
| No | Cho phép biên dịch file |
| Yes | Không biên dịch file |

Khi chạy chương trình chính, kiểm thử giải thuật hoặc thực nghiệm, cần bật cả 5 file hiện thực giải thuật và file chứa hàm `main()` tương ứng.

Các file giải thuật cần bật:

- `BruteForce.cpp`
- `HeldKarp.cpp`
- `BranchBound.cpp`
- `NearestNeighbor.cpp`
- `2OPT.cpp`

Các file chứa hàm `main()` còn lại phải được loại khỏi quá trình biên dịch để tránh lỗi trùng hàm `main()`.

### 6.3. Sinh dữ liệu

Chạy file `SinhDuLieu.cpp`.

Chương trình tự động tạo thư mục `tests/` và sinh 140 file dữ liệu.

Kết quả:

```text
Tong du lieu hop le: 130
Du lieu khong hop le: 10
Tong so file: 140/140
```

Không cần chạy lại nếu bộ dữ liệu đã tồn tại và không có thay đổi.

### 6.4. Kiểm tra dữ liệu

Chạy file `KiemTraDuLieu.cpp`.

Chương trình kiểm tra toàn bộ bộ dữ liệu, phát hiện file thiếu, file thừa, dữ liệu sai kích thước và dữ liệu không hợp lệ.

Kết quả kiểm thử đã đạt:

```text
So file du kien: 140
So file da gap: 140
PASS: 141
FAIL: 0
```

Có 141 lượt PASS vì chương trình kiểm tra thêm một trường hợp file không tồn tại.

Đối với dữ liệu không hợp lệ, PASS có nghĩa là chương trình đã phát hiện và từ chối dữ liệu đúng như mong đợi.

### 6.5. Kiểm thử giải thuật

Chạy file `KiemThuThuatToan.cpp` cùng 5 file giải thuật.

Chương trình kiểm tra 46 bộ dữ liệu nhỏ bằng cả 5 giải thuật, đối chiếu chi phí và kiểm tra tính hợp lệ của hành trình.

| Loại dữ liệu | Số bộ kiểm thử |
| --- | ---: |
| Known | 4 |
| Random | 30 |
| Uniform | 6 |
| Hard BnB | 6 |
| **Tổng cộng** | **46** |

Kết quả kiểm thử đã đạt:

```text
PASS: 230
FAIL: 0
CHUA HOAN THANH: 0
```

Đối với giải thuật gần đúng, PASS có nghĩa là lời giải hợp lệ và không có chi phí nhỏ hơn chi phí tối ưu tham chiếu, không có nghĩa là luôn tìm được tối ưu.

### 6.6. Chạy chương trình chính

Chạy file `TieuLuan.cpp` cùng 5 file giải thuật.

Người dùng có thể lựa chọn loại dữ liệu, bộ dữ liệu và giải thuật cần thực hiện.

Menu lựa chọn giải thuật:

```text
1. Brute Force
2. Held-Karp
3. Branch and Bound
4. Nearest Neighbor
5. 2-Opt
6. Chay ca 5 thuat toan
0. Quay lai
```

Chương trình hiển thị:

- Chi phí hành trình.
- Đường đi.
- Thời gian thực thi.
- Số phép toán cơ bản.
- Tỷ lệ sai lệch khi xác định được chi phí tối ưu.

Nếu dữ liệu không hợp lệ, chương trình thông báo nguyên nhân và không thực hiện giải thuật.

## 7. Thực nghiệm

### 7.1. Chạy thực nghiệm

Chạy file `ThucNghiem.cpp` cùng 5 file giải thuật.

Khuyến nghị sử dụng chế độ Release x64 để giảm thời gian thực thi và đảm bảo các giải thuật được đo trong cùng điều kiện biên dịch.

Chương trình tự động chạy các bộ dữ liệu phù hợp, không yêu cầu người dùng lựa chọn từng file.

### 7.2. Phạm vi thực nghiệm

Thực nghiệm sử dụng 15 mức kích thước:

```
5, 6, 7, 8, 9, 10, 11, 12,
14, 16, 50, 100, 200, 500, 1000
```

| Giải thuật | Kích thước tối đa | Số mức |
| --- | ---: | ---: |
| Brute Force | 12 | 8 |
| Held-Karp | 16 | 10 |
| Branch and Bound | 12 | 8 |
| Nearest Neighbor | 1000 | 15 |
| 2-opt | 1000 | 15 |

Nhánh cận được giới hạn thời gian khoảng 2 giây cho mỗi lần chạy.

Các giới hạn được lựa chọn nhằm giảm thời gian thực nghiệm và tài nguyên bộ nhớ cần sử dụng.

### 7.3. Phương pháp đo đạc

- Random: mỗi mức có 5 bộ dữ liệu, mỗi bộ chạy một lần.
- Uniform: mỗi bộ dữ liệu chạy lặp lại 5 lần.
- Hard BnB: mỗi bộ được chọn chạy lặp lại 5 lần bằng giải thuật nhánh cận.
- Known và Invalid: chỉ phục vụ kiểm thử, không đưa vào thống kê hiệu năng.

Số lượt chạy thực nghiệm theo cấu hình hiện tại:

| Giải thuật | Random | Uniform | Hard BnB | Tổng lượt |
| --- | ---: | ---: | ---: | ---: |
| Brute Force | 40 | 40 | 0 | 80 |
| Held-Karp | 50 | 50 | 0 | 100 |
| Branch and Bound | 40 | 40 | 40 | 120 |
| Nearest Neighbor | 75 | 75 | 0 | 150 |
| 2-opt | 75 | 75 | 0 | 150 |
| **Tổng cộng** | **280** | **280** | **40** | **600** |

Thời gian thực thi được đo bằng `chrono::steady_clock`, không bao gồm thời gian đọc file, kiểm tra kết quả sau khi chạy và xuất CSV.

### 7.4. Phép toán cơ bản

| Giải thuật | Phép toán cơ bản được đếm |
| --- | --- |
| Brute Force | Phép cộng chi phí cạnh |
| Held-Karp | Phép cộng chi phí khi chuyển trạng thái và quay về điểm xuất phát |
| Branch and Bound | Phép so sánh trọng số khi tính cận dưới |
| Nearest Neighbor | Phép so sánh khoảng cách với thành phố chưa thăm |
| 2-opt | Phép so sánh kiểm tra khả năng cải thiện hành trình |

Số phép toán là số lần thực hiện thao tác đại diện của từng giải thuật, không phải tổng số lệnh CPU.

Do các giải thuật sử dụng những phép toán đại diện khác nhau, số phép toán chủ yếu được dùng để đánh giá xu hướng tăng trưởng của khối lượng tính toán.

### 7.5. Tỷ lệ sai lệch

Tỷ lệ sai lệch được tính theo công thức:

```
Sai lệch (%) = (Chi phí tìm được - Chi phí tối ưu)
               / Chi phí tối ưu × 100
```

Công thức áp dụng khi biết chi phí tối ưu và chi phí tối ưu lớn hơn 0.

Chi phí tối ưu được xác định từ giải thuật chính xác đã chạy hoàn thành hoặc công thức của bộ dữ liệu đặc biệt.

| Tỷ lệ sai lệch | Ý nghĩa |
| --- | --- |
| 0% | Lời giải bằng tối ưu |
| Lớn hơn 0% | Chi phí lời giải cao hơn tối ưu |
| N/A | Không xác định được tỷ lệ sai lệch |

Nếu chưa xác định được tối ưu, tỷ lệ sai lệch được để trống trong CSV.

## 8. Số liệu thực nghiệm CSV

Sau khi chạy thực nghiệm, chương trình tạo file:

`results/raw_results.csv`

### 8.1. Ý nghĩa các cột

| Tên cột | Ý nghĩa |
| --- | --- |
| `algorithm` | Tên giải thuật |
| `type` | Loại dữ liệu |
| `n` | Số thành phố |
| `file` | Đường dẫn file dữ liệu |
| `run` | Số thứ tự lần chạy trên bộ dữ liệu |
| `status` | Trạng thái thực thi |
| `time_ms` | Thời gian thực thi tính bằng ms |
| `operations` | Số phép toán cơ bản |
| `cost` | Chi phí hành trình |
| `optimal_cost` | Chi phí tối ưu tham chiếu |
| `gap_percent` | Tỷ lệ sai lệch (%) |

### 8.2. Trạng thái thực thi

| Trạng thái | Ý nghĩa |
| --- | --- |
| `SUCCESS` | Giải thuật chạy hoàn thành và kết quả vượt qua kiểm tra |
| `TIMEOUT` | Giải thuật vượt giới hạn thời gian |
| `ERROR` | Kết quả không hợp lệ hoặc không nhất quán |

Các giải thuật vượt giới hạn kích thước được bỏ qua.

### 8.3. Lưu trữ số liệu

File `raw_results.csv` sẽ bị ghi đè khi chạy lại chương trình thực nghiệm.

Để bảo toàn số liệu đã đo, sao chép file CSV chính thức vào:

`Web/data/raw_results_off.csv`

File này được sử dụng để trình diễn biểu đồ mà không cần chạy lại toàn bộ thực nghiệm.

## 9. Hướng dẫn sử dụng Web

### 9.1. Khởi động Web

1. Mở thư mục `Web` bằng Visual Studio Code.
2. Cài đặt extension Live Server.
3. Kiểm tra file `data/raw_results_off.csv` đã tồn tại.
4. Nhấn chuột phải vào `index.html`.
5. Chọn Open with Live Server.
6. Trình duyệt sẽ mở giao diện thống kê thực nghiệm.

Web sử dụng Chart.js thông qua CDN nên cần kết nối Internet, trừ khi đã lưu thư viện về máy và cấu hình sử dụng bản cục bộ.

### 9.2. Các chức năng

- Sử dụng bộ số liệu thực nghiệm đã đo sẵn.
- Nhập file CSV thực nghiệm mới.
- Lọc theo giải thuật và loại dữ liệu.
- Tính trung bình và độ lệch chuẩn mẫu.
- Vẽ đồ thị thời gian thực thi.
- Vẽ đồ thị số phép toán cơ bản.
- Vẽ đường lý thuyết và đường thực nghiệm.
- Vẽ đồ thị so sánh chung giữa các giải thuật.
- Vẽ đồ thị tỷ lệ sai lệch.
- Chuyển đổi giữa thang tuyến tính và logarit.
- Xuất biểu đồ dưới định dạng PNG.
- Xuất số liệu tổng hợp dưới định dạng CSV.

### 9.3. Ý nghĩa các thông số

| Thông số | Ý nghĩa |
| --- | --- |
| Số giải thuật | Số giải thuật có trong bộ số liệu |
| Số lượt đo | Tổng số lần thực thi được lưu trong CSV |
| Số mức kích thước | Số giá trị n khác nhau |
| Lượt thành công | Số lượt chạy hoàn thành và vượt qua kiểm tra |
| Thời gian TB | Thời gian thực thi trung bình |
| ĐLC thời gian | Độ lệch chuẩn của thời gian thực thi |
| Phép toán TB | Số phép toán trung bình |
| ĐLC phép toán | Mức độ phân tán của số phép toán |
| Sai lệch TB | Tỷ lệ sai lệch trung bình so với tối ưu |
| ĐLC sai lệch | Mức độ phân tán của tỷ lệ sai lệch |
| Logarit | Thang đo giúp quan sát số liệu chênh lệch nhiều bậc |
| Tuyến tính | Thang đo theo khoảng cách giá trị thông thường |
| N/A | Không đủ thông tin để xác định giá trị |

Trung bình và độ lệch chuẩn được tính từ các lượt chạy thành công có số liệu tương ứng.

### 9.4. Các đường lý thuyết

| Giải thuật | Hàm tham chiếu thời gian |
| --- | --- |
| Brute Force | n! |
| Held-Karp | n² × 2ⁿ |
| Branch and Bound | n² × n! |
| Nearest Neighbor | n² |
| 2-opt | n² |

Đường lý thuyết được nhân với hệ số phù hợp để so sánh xu hướng tăng trưởng với số liệu thực nghiệm.

Đối với Branch and Bound, đường lý thuyết là đường tham chiếu cận trên.

Đối với 2-opt, đường tham chiếu chỉ mô tả độ phức tạp của một lượt quét, không phải toàn bộ quá trình cải thiện hành trình.

### 9.5. Xuất kết quả

Nhấn nút **Xuất PNG** để lưu biểu đồ phục vụ báo cáo và slide.

Nhấn nút **Xuất CSV tổng hợp** để lưu file `summary_results.csv`, chứa các giá trị trung bình và độ lệch chuẩn theo giải thuật, loại dữ liệu và kích thước.

| File | Nội dung |
| --- | --- |
| `raw_results.csv` | Số liệu thô của từng lần chạy |
| `raw_results_off.csv` | Bản sao số liệu thực nghiệm đã đo trước |
| `summary_results.csv` | Số liệu trung bình và độ lệch chuẩn |
| `.png` | Hình ảnh biểu đồ thực nghiệm |

## 10. Quy trình sử dụng tổng thể

Khi sử dụng chương trình lần đầu:

1. Chạy `SinhDuLieu.cpp` để sinh dữ liệu.
2. Chạy `KiemTraDuLieu.cpp` để kiểm tra dữ liệu.
3. Chạy `KiemThuThuatToan.cpp` để kiểm thử giải thuật.
4. Chạy `TieuLuan.cpp` để sử dụng chương trình chính.
5. Chạy `ThucNghiem.cpp` để đo đạc và xuất CSV.
6. Mở Web để thống kê và vẽ biểu đồ.
7. Xuất biểu đồ và số liệu tổng hợp.

Quy trình thực nghiệm:

```text
SinhDuLieu.cpp
       |
       v
KiemTraDuLieu.cpp
       |
       v
KiemThuThuatToan.cpp
       |
       v
ThucNghiem.cpp
       |
       v
raw_results.csv
       |
       v
Web (HTML, CSS, JavaScript)
       |
       +--> summary_results.csv
       |
       +--> Bieu do PNG
```

Khi trình diễn hoặc vấn đáp, có thể chạy `TieuLuan.cpp` để minh họa trực tiếp giải thuật và mở Web để sử dụng bộ số liệu đã đo trước.

Không bắt buộc chạy lại toàn bộ thực nghiệm nếu mã nguồn và bộ dữ liệu không thay đổi.

## 11. Hạn chế của chương trình

- Chỉ hỗ trợ bài toán TSP đối xứng với trọng số nguyên không âm.
- Các giải thuật chính xác bị giới hạn kích thước do chi phí tính toán lớn.
- Nhánh cận có thể không hoàn thành trong thời gian quy định.
- Nearest Neighbor và 2-opt không đảm bảo luôn tìm được lời giải tối ưu.
- Không xác định được chi phí tối ưu của một số bộ dữ liệu ngẫu nhiên kích thước lớn.
- Các giải thuật sử dụng những phép toán đại diện khác nhau.
- Đường lý thuyết của nhánh cận là đường tham chiếu cận trên.
- Đường tham chiếu của 2-opt chỉ mô tả một lượt quét.
- Dữ liệu Hard BnB chưa được chứng minh là trường hợp xấu nhất tuyệt đối.
- Kết quả thời gian thực thi phụ thuộc vào cấu hình máy, trình biên dịch và môi trường chạy.

## 12. Thông tin môi trường thực nghiệm

| Thông số | Thông tin |
| --- | --- |
| Máy tính | HP Laptop 15-fd1xxx |
| Hệ điều hành | Windows 11 Home (64-bit) |
| CPU | Intel Core Ultra 7 155H |
| Số nhân và luồng | 16 nhân, 22 luồng |
| RAM | 16 GB |
| Môi trường lập trình | Visual Studio 2026 Community |
| Phiên bản Visual Studio | Insiders (12412.241) |
| Trình biên dịch | MSVC 19.52.37032 |
| Chuẩn ngôn ngữ | C++17 |
| Chế độ biên dịch thực tế | Release |
| Kiến trúc biên dịch | x64 |
| Công cụ đo thời gian | `chrono::steady_clock` |
| Đơn vị đo thời gian | Mili giây (ms) |
| Seed sinh dữ liệu | 42 |

## 13. Thông tin nhóm thực hiện

- Môn học: Phân tích và thiết kế thuật toán.
- Đề 2: Bài toán người bán hàng (TSP).
- Giảng viên hướng dẫn: Dương Thái Bảo
- Thành viên 1: Dương Khánh Ngọc - 2551010151
- Thành viên 2: Lê Bảo Thy - 2551010227
- Thành viên 3: Đào Thị Diễm Phúc - 2551010179
## 14. Tài liệu tham khảo

- Giáo trình môn Phân tích và thiết kế thuật toán.
- Tài liệu tra cứu C++: https://en.cppreference.com/
- Tài liệu Chart.js: https://www.chartjs.org/docs/
- ChatGPT (OpenAI): Công cụ hỗ trợ xây dựng chương trình kiểm thử, thực nghiệm, trực quan hóa kết quả và tài liệu hướng dẫn.

Số liệu thực nghiệm được thu thập từ quá trình chạy chương trình trên máy của nhóm.
