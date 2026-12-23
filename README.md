# PT-TKTT
# ĐỀ 2: BÀI TOÁN NGƯỜI BÁN HÀNG – TSP

## 1. Giới thiệu

Chương trình được xây dựng phục vụ tiểu luận môn Phân tích và thiết kế thuật toán với đề tài Bài toán người bán hàng (Traveling Salesman Problem – TSP).

Cho n thành phố và ma trận khoảng cách giữa các thành phố. Yêu cầu tìm hành trình xuất phát từ thành phố 0, đi qua mỗi thành phố còn lại đúng một lần và quay về thành phố xuất phát sao cho tổng chi phí nhỏ nhất.

Chương trình hiện thực 5 giải thuật, hỗ trợ kiểm tra dữ liệu, kiểm thử tính đúng đắn, đo đạc thực nghiệm và trực quan hóa kết quả trên Web.

## 2. Công nghệ sử dụng

- Ngôn ngữ lập trình: C++17.
- Môi trường phát triển: Visual Studio và Visual Studio Code.
- Công nghệ Web: HTML, CSS, JavaScript.
- Thư viện vẽ biểu đồ: Chart.js 4.4.9.
- Định dạng dữ liệu: TXT.
- Định dạng số liệu thực nghiệm: CSV.
- Chế độ biên dịch thực nghiệm: Release x64.

## 3. Các giải thuật

| Giải thuật | Chiến lược | Loại lời giải |
| --- | --- | --- |
| Brute Force | Vét cạn | Chính xác |
| Held-Karp | Quy hoạch động | Chính xác |
| Branch and Bound | Nhánh cận | Chính xác |
| Nearest Neighbor | Tham lam | Gần đúng |
| 2-opt | Cải thiện cục bộ | Gần đúng |

Các giải thuật chính xác tìm được lời giải tối ưu khi chạy hoàn thành. Các giải thuật gần đúng không đảm bảo luôn tìm được lời giải tối ưu.

## 4. Cấu trúc mã nguồn

| File/thư mục | Chức năng |
| --- | --- |
| `TSP.h` | Khai báo giải thuật, cấu trúc kết quả, đọc và kiểm tra dữ liệu, kiểm tra hành trình |
| `BruteForce.cpp` | Hiện thực giải thuật vét cạn |
| `HeldKarp.cpp` | Hiện thực giải thuật quy hoạch động |
| `BranchBound.cpp` | Hiện thực giải thuật nhánh cận |
| `NearestNeighbor.cpp` | Hiện thực giải thuật tham lam |
| `2OPT.cpp` | Hiện thực giải thuật cải thiện cục bộ |
| `SinhDuLieu.cpp` | Sinh bộ dữ liệu kiểm thử |
| `KiemTraDuLieu.cpp` | Kiểm tra tính hợp lệ và đầy đủ của bộ dữ liệu |
| `KiemThuThuatToan.cpp` | Kiểm thử tính đúng đắn của các giải thuật |
| `TieuLuan.cpp` | Chương trình chính tương tác với người dùng |
| `ThucNghiem.cpp` | Đo đạc và xuất số liệu thực nghiệm |
| `tests/` | Lưu bộ dữ liệu đầu vào |
| `results/` | Lưu số liệu thực nghiệm |
| `Web/` | Thống kê và vẽ biểu đồ |
| `Charts/` | Lưu các biểu đồ PNG đã xuất |
| `README.md` | Tài liệu hướng dẫn sử dụng |

Cấu trúc thư mục:

```text
TIEULUANOFF/
├── Source/
│   ├── 2OPT.cpp
│   ├── BranchBound.cpp
│   ├── BruteForce.cpp
│   ├── HeldKarp.cpp
│   ├── KiemThuThuatToan.cpp
│   ├── KiemTraDuLieu.cpp
│   ├── NearestNeighbor.cpp
│   ├── SinhDuLieu.cpp
│   ├── ThucNghiem.cpp
│   ├── TieuLuan.cpp
│   ├── TSP.h
│   ├── TIEULUANOFF.vcxproj
│   └── TIEULUANOFF.vcxproj.filters
│   ├── tests/
│   │   ├── random/
│   │   ├── uniform/
│   │   ├── hard_bnb/
│   │   ├── known/
│   │   └── invalid/
│   ├── results/
│   │   ├── raw_results.csv
│   │   └── summary_results.csv
│   └── Web/
│       ├── index.html
│       ├── style.css
│       ├── script.js
│       └── data/
│           └── raw_results_off.csv
├── Charts/
│   ├── Random/
│   ├── Uniform/
│   └── Hard_BnB/
├── BaiTapLamThem/
│   ├── Hamiltonian_Flights.cpp/
│   ├── LeetCode_847.cpp/
│   └── LeetCode_943.cpp/
├── README.md
└── TIEULUANOFF.slnx
```

## 5. Bộ dữ liệu

### 5.1. Phân loại dữ liệu

Bộ dữ liệu gồm 140 file, trong đó có 130 file hợp lệ và 10 file không hợp lệ.

| Loại dữ liệu | Số file | Mục đích |
| --- | ---: | --- |
| Random | 95 | Khảo sát dữ liệu ngẫu nhiên |
| Uniform | 19 | Khảo sát trường hợp thuận lợi |
| Hard BnB | 12 | Khảo sát trường hợp bất lợi của nhánh cận |
| Known | 4 | Kiểm thử với đáp án biết trước |
| Invalid | 10 | Kiểm tra khả năng xử lý lỗi |
| **Tổng cộng** | **140** | |

- **Random:** Sinh tọa độ ngẫu nhiên trong khoảng từ 0 đến 10000, sử dụng khoảng cách Manhattan để tính ma trận khoảng cách.
- **Uniform:** Khoảng cách giữa các thành phố khác nhau đều bằng 10, chi phí tối ưu bằng `10 × n`. Đại diện cho trường hợp thuận lợi của nhánh cận và 2-opt.
- **Hard BnB:** Chia thành phố thành hai nhóm, trọng số trong nhóm từ 1 đến 10, giữa hai nhóm từ 1000 đến 2000, nhằm làm giảm hiệu quả cắt nhánh. Đây là trường hợp bất lợi, không khẳng định là trường hợp xấu nhất tuyệt đối.
- **Known:** Các bộ dữ liệu nhỏ có chi phí tối ưu biết trước, dùng để kiểm tra tính đúng đắn của giải thuật.
- **Invalid:** Dữ liệu không hợp lệ như kích thước sai, trọng số âm, thiếu hoặc thừa phần tử, ma trận không đối xứng, dữ liệu không phải số và file rỗng.

Random, Uniform và Hard BnB được sử dụng để thực nghiệm và vẽ biểu đồ. Known và Invalid chỉ phục vụ kiểm thử.

### 5.2. Kích thước dữ liệu

Bộ dữ liệu được sinh theo 19 mức kích thước:

```text
5, 6, 7, 8, 9, 10, 11, 12,
14, 16, 18, 20,
50, 100, 200, 300, 500, 700, 1000
```

- Mỗi mức có 5 bộ Random và 1 bộ Uniform.
- Hard BnB được sinh tại các mức không vượt quá 20.
- Known và Invalid được sử dụng riêng cho kiểm thử.

### 5.3. Khả năng tái sinh

Bộ sinh dữ liệu sử dụng `mt19937` với seed cố định bằng 42.

Nhóm đã kiểm chứng khả năng tái sinh bằng cách so sánh mã băm SHA-256 của các file trước và sau khi sinh lại.

```text
So file cu: 140
So file moi: 140
Giong nhau: 140
Khac nhau hoac bi thieu: 0
PASS: Tai sinh chinh xac!
```

Kết quả cho thấy 100% file có nội dung trùng khớp trong cùng môi trường sinh dữ liệu.

### 5.4. Định dạng dữ liệu

Dòng đầu tiên chứa số thành phố n. Các dòng tiếp theo chứa ma trận khoảng cách n × n, các phần tử được phân cách bằng khoảng trắng.

Ví dụ `known_4_01.txt`:

```text
4
0 10 15 20
10 0 35 25
15 35 0 30
20 25 30 0
```

Chi phí tối ưu: 80.

Ví dụ tên file `random_100_3.txt` biểu thị bộ dữ liệu Random có 100 thành phố, số thứ tự 3.

### 5.5. Điều kiện dữ liệu hợp lệ

- Số thành phố từ 2 đến 1000.
- Ma trận có đúng n × n phần tử nguyên.
- Trọng số không âm.
- Đường chéo chính bằng 0.
- Ma trận đối xứng.
- Không chứa dữ liệu thừa.

## 6. Hướng dẫn chạy chương trình C++

### 6.1. Chuẩn bị môi trường

1. Mở dự án bằng Microsoft Visual Studio.
2. Cài đặt Desktop Development with C++.
3. Chọn chuẩn C++17 hoặc mới hơn.
4. Chọn Release x64 khi thực nghiệm.
5. Đảm bảo thư mục làm việc chứa mã nguồn và thư mục `tests/`.

Có thể mở trực tiếp file `.vcxproj` hoặc file Solution `.slnx` nếu đường dẫn dự án đã được cấu hình đúng.

### 6.2. Cấu hình biên dịch

Do có nhiều file chứa hàm `main()`, tại mỗi thời điểm chỉ được biên dịch một file chứa hàm `main()`.

Để bật hoặc tắt file:

Chuột phải vào file → Properties → Configuration Properties → General → Excluded From Build.

| Giá trị | Ý nghĩa |
| --- | --- |
| No | Cho phép biên dịch |
| Yes | Loại khỏi quá trình biên dịch |

Khi chạy `TieuLuan.cpp`, `KiemThuThuatToan.cpp` hoặc `ThucNghiem.cpp`, cần bật cả 5 file hiện thực giải thuật.

### 6.3. Sinh dữ liệu

Chạy `SinhDuLieu.cpp` để tạo 140 file dữ liệu trong thư mục `tests/`.

Không cần sinh lại nếu bộ dữ liệu đã tồn tại và không thay đổi.

### 6.4. Kiểm tra dữ liệu

Chạy `KiemTraDuLieu.cpp` để kiểm tra số lượng file, kích thước và tính hợp lệ của dữ liệu.

Kết quả:

```text
So file du kien: 140
So file da gap: 140
PASS: 141
FAIL: 0
```

Có 141 lượt PASS vì chương trình kiểm tra thêm trường hợp file không tồn tại.

### 6.5. Kiểm thử giải thuật

Chạy `KiemThuThuatToan.cpp` cùng 5 file giải thuật.

Chương trình kiểm thử 46 bộ dữ liệu gồm 4 Known, 30 Random, 6 Uniform và 6 Hard BnB.

Kết quả:

```text
PASS: 230
FAIL: 0
CHUA HOAN THANH: 0
```

Các giải thuật chính xác được đối chiếu với đáp án biết trước hoặc kết quả vét cạn. Các giải thuật gần đúng được kiểm tra tính hợp lệ của hành trình và chi phí.

### 6.6. Chạy chương trình chính

Chạy `TieuLuan.cpp` cùng 5 file giải thuật.

Người dùng lựa chọn loại dữ liệu, bộ dữ liệu và giải thuật cần chạy.

```text
1. Brute Force
2. Held-Karp
3. Branch and Bound
4. Nearest Neighbor
5. 2-Opt
6. Chay ca 5 thuat toan
0. Quay lai
```

Chương trình hiển thị chi phí, hành trình, thời gian thực thi và số phép toán cơ bản.

Khi chọn chạy cả 5 giải thuật, chương trình so sánh chất lượng lời giải nếu xác định được chi phí tối ưu.

Dữ liệu không hợp lệ sẽ bị từ chối và thông báo nguyên nhân.

## 7. Thực nghiệm

### 7.1. Phạm vi thực nghiệm

Chạy `ThucNghiem.cpp` cùng 5 file giải thuật.

| Giải thuật | Kích thước tối đa | Số mức |
| --- | ---: | ---: |
| Brute Force | 12 | 8 |
| Held-Karp | 20 | 12 |
| Branch and Bound | 12 | 8 |
| Nearest Neighbor | 1000 | 19 |
| 2-opt | 1000 | 19 |

Nhánh cận được giới hạn thời gian 2 giây trong thực nghiệm và 30 giây trong chương trình chính.

### 7.2. Phương pháp đo

- Random: mỗi mức có 5 bộ dữ liệu, mỗi bộ chạy một lần.
- Uniform: mỗi bộ dữ liệu chạy lặp lại 5 lần.
- Hard BnB: mỗi bộ được chọn chạy lặp lại 5 lần bằng nhánh cận, với n từ 5 đến 12.
- Known và Invalid chỉ phục vụ kiểm thử.

Thời gian thực thi được đo bằng `chrono::steady_clock`, không bao gồm thời gian đọc file, kiểm tra kết quả và ghi CSV.

Trung bình và độ lệch chuẩn mẫu được tính từ các lượt chạy thành công.

### 7.3. Số lượt thực nghiệm

| Giải thuật | Random | Uniform | Hard BnB | Tổng |
| --- | ---: | ---: | ---: | ---: |
| Brute Force | 40 | 40 | 0 | 80 |
| Held-Karp | 60 | 60 | 0 | 120 |
| Branch and Bound | 40 | 40 | 40 | 120 |
| Nearest Neighbor | 95 | 95 | 0 | 190 |
| 2-opt | 95 | 95 | 0 | 190 |
| **Tổng cộng** | **330** | **330** | **40** | **700** |

Kết quả thực nghiệm chính thức:

```text
So muc kich thuoc: 19
Tong so luot chay: 700
SUCCESS: 700
TIMEOUT: 0
ERROR: 0
```

### 7.4. Phép toán cơ bản

| Giải thuật | Thao tác được đếm |
| --- | --- |
| Brute Force | Phép cộng chi phí cạnh |
| Held-Karp | Phép cộng chi phí chuyển trạng thái và quay về điểm xuất phát |
| Branch and Bound | Phép so sánh trọng số khi tính cận dưới |
| Nearest Neighbor | Phép so sánh khoảng cách với thành phố chưa thăm |
| 2-opt | Phép kiểm tra khả năng cải thiện hành trình của một cặp cạnh |

Các giải thuật sử dụng những phép toán đại diện khác nhau, không phải tổng số lệnh CPU.

### 7.5. Tỷ lệ sai lệch

```text
Sai lệch (%) = (Chi phí tìm được - Chi phí tối ưu)
               / Chi phí tối ưu × 100
```

Công thức được sử dụng khi biết chi phí tối ưu và chi phí tối ưu lớn hơn 0.

Nếu chưa xác định được tỷ lệ sai lệch, giá trị tương ứng được để trống trong CSV.

## 8. Số liệu thực nghiệm

Chương trình thực nghiệm xuất file `results/raw_results.csv` với các cột:

| Cột | Ý nghĩa |
| --- | --- |
| algorithm | Tên giải thuật |
| type | Loại dữ liệu |
| n | Số thành phố |
| file | File dữ liệu |
| run | Lần chạy |
| status | Trạng thái |
| time_ms | Thời gian thực thi (ms) |
| operations | Số phép toán |
| cost | Chi phí hành trình |
| optimal_cost | Chi phí tối ưu tham chiếu |
| gap_percent | Tỷ lệ sai lệch (%) |

Các trạng thái gồm:

- `SUCCESS`: Chạy hoàn thành và vượt qua kiểm tra kết quả.
- `TIMEOUT`: Nhánh cận vượt giới hạn thời gian.
- `ERROR`: Giải thuật không hoàn thành hoặc kết quả không hợp lệ, không nhất quán.

Các giải thuật vượt giới hạn kích thước được bỏ qua.

File `raw_results.csv` sẽ bị ghi đè khi chạy lại thực nghiệm. Bộ số liệu chính thức gồm 700 lượt đo được lưu tại `Web/data/raw_results_off.csv` để sử dụng trên Web.

## 9. Hướng dẫn sử dụng Web

### 9.1. Khởi động

1. Mở thư mục `Source/Web` bằng Visual Studio Code.
2. Cài đặt extension Live Server.
3. Kiểm tra file `data/raw_results_off.csv`.
4. Nhấn chuột phải vào `index.html`.
5. Chọn Open with Live Server.

Web sử dụng Chart.js qua CDN nên cần kết nối Internet để tải thư viện.

### 9.2. Chức năng

- Sử dụng số liệu đã đo sẵn hoặc nhập CSV mới.
- Lọc theo giải thuật, loại dữ liệu và thang đo.
- Tính trung bình và độ lệch chuẩn mẫu.
- Vẽ biểu đồ thực nghiệm và lý thuyết.
- Xuất biểu đồ PNG và CSV tổng hợp.

### 9.3. Các biểu đồ

| Biểu đồ | Nội dung |
| --- | --- |
| 1 | Thời gian thực nghiệm và lý thuyết |
| 2 | Số phép toán thực nghiệm và lý thuyết |
| 3 | So sánh thời gian trung bình giữa các giải thuật |
| 4 | So sánh số phép toán trung bình giữa các giải thuật |
| 5 | So sánh tỷ lệ sai lệch của Nearest Neighbor và 2-opt |

Khi chọn Logarit, biểu đồ 1 và 2 sử dụng logarit trên trục tung; biểu đồ 3 và 4 sử dụng logarit trên cả hai trục.

Biểu đồ 5 luôn sử dụng thang tuyến tính và chỉ hiển thị các điểm có tỷ lệ sai lệch xác định được.

### 9.4. Đường tham chiếu lý thuyết

| Giải thuật | Thời gian | Số phép toán |
| --- | --- | --- |
| Brute Force | n! | n! |
| Held-Karp | n² × 2ⁿ | 2(n − 1) + (n − 1)(n − 2) × 2^(n − 3) |
| Branch and Bound | n² × n! | n² × n! |
| Nearest Neighbor | n² | n(n − 1)/2 |
| 2-opt | n² | max(0, n(n − 3)/2) |

Đường tham chiếu được nhân với hệ số c phù hợp, tính bằng trung bình nhân của các tỷ số giữa giá trị thực nghiệm và lý thuyết dương, hữu hạn.

Đối với nhánh cận, đây là đường tham chiếu cận trên. Đối với 2-opt, đây là đường tham chiếu cho số lần xét cặp cạnh trong một lượt quét, không phải toàn bộ thời gian thực thi.

### 9.5. Xuất kết quả

- Nhấn **Xuất PNG** để lưu biểu đồ.
- Nhấn **Xuất CSV tổng hợp** để lưu `summary_results.csv`.

Thư mục `Charts/` chứa 28 biểu đồ được tạo từ bộ số liệu chính thức:

| Loại dữ liệu | Số biểu đồ |
| --- | ---: |
| Random | 13 |
| Uniform | 13 |
| Hard BnB | 2 |
| **Tổng cộng** | **28** |

## 10. Quy trình sử dụng

```text
SinhDuLieu.cpp
       ↓
KiemTraDuLieu.cpp
       ↓
KiemThuThuatToan.cpp
       ↓
ThucNghiem.cpp
       ↓
raw_results.csv
       ↓
Web
       ├── summary_results.csv
       └── Biểu đồ PNG
```

Có thể chạy `TieuLuan.cpp` để trình diễn trực tiếp các giải thuật.

Không cần chạy lại toàn bộ thực nghiệm nếu mã nguồn giải thuật, cấu hình thực nghiệm và bộ dữ liệu không thay đổi.

## 11. Hạn chế

- Các giải thuật chính xác như Brute Force, Held–Karp và Branch and Bound bị giới hạn về kích thước dữ liệu do chi phí thời gian hoặc bộ nhớ tăng nhanh.
- Nearest Neighbor và 2-Opt có khả năng xử lý dữ liệu kích thước lớn nhưng không đảm bảo tìm được lời giải tối ưu toàn cục.
- Branch and Bound có thể vượt quá giới hạn thời gian thực thi đối với những bộ dữ liệu bất lợi.
- Chương trình chỉ xét bài toán TSP đối xứng với ma trận khoảng cách hợp lệ.
- Bộ dữ liệu thực nghiệm chủ yếu được sinh tự động, chưa phản ánh đầy đủ các điều kiện giao thông trong thực tế.
- Thời gian thực thi có thể dao động giữa các lần chạy do cấu hình phần cứng, hệ điều hành và các tiến trình nền.
  
## 12. Môi trường thực nghiệm

| Thông số | Thông tin |
| --- | --- |
| Hệ điều hành | Windows 11 Home 64-bit |
| CPU | Intel Core Ultra 7 155H |
| Số nhân và luồng | 16 nhân, 22 luồng |
| RAM | 16 GB |
| IDE | Visual Studio 2026 Community |
| Phiên bản | Insiders (12412.241) |
| Trình biên dịch | MSVC 19.52.37032 |
| Chuẩn ngôn ngữ | C++17 |
| Chế độ biên dịch | Release x64 |
| Công cụ đo | chrono::steady_clock |
| Đơn vị thời gian | ms |
| Seed | 42 |

## 13. Thông tin nhóm thực hiện và phân công công việc

- Môn học: Phân tích và thiết kế thuật toán.
- Đề 2: Bài toán người bán hàng (TSP).
- Giảng viên hướng dẫn: Dương Thái Bảo.

| STT | Họ và tên | MSSV | Công việc phụ trách |
|---|---|---|---|
| 1 | Đào Thị Diễm Phúc | 2551010179 | Thiết kế và hiện thực giải thuật, xây dựng mã giả, viết báo cáo và thuyết trình. |
| 2 | Dương Khánh Ngọc | 2551010151 | Thiết kế và hiện thực giải thuật, xây dựng mã giả, viết báo cáo và thiết kế slide. |
| 3 | Lê Bảo Thy | 2551010227 | Xây dựng bộ sinh dữ liệu kiểm thử, phát triển Web, xử lý, trực quan hóa kết quả thực nghiệm và làm video. |

Các thành viên cùng phối hợp kiểm tra chương trình, đánh giá kết quả thực nghiệm và hoàn thiện bài tiểu luận.

## 14. Tài liệu tham khảo

- Giáo trình môn Phân tích và thiết kế thuật toán.
- C++ Reference: https://en.cppreference.com/
- Chart.js: https://www.chartjs.org/docs/
- Nilsson, C., Heuristics for the Traveling Salesman Problem. Technical Report, January 2003.
- A. Levitin – Introduction to the Design and Analysis of Algorithms.
- T. H. Cormen và cộng sự – Introduction to Algorithms.
- J. Kleinberg và É. Tardos – Algorithm Design.

Số liệu thực nghiệm chính thức được nhóm trực tiếp đo trên máy tính của nhóm.
