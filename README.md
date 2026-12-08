# OlympicCoding

## Sàng nguyên tố (Sieve of Eratosthenes)

### 1. Ý tưởng

Sàng nguyên tố là thuật toán tìm **tất cả số nguyên tố ≤ n** trong một lần duyệt.

- Khởi tạo mọi số từ `0..n` là "có thể là nguyên tố".
- Số `0` và `1` không phải số nguyên tố.
- Duyệt `i` từ `2` đến `√n`. Nếu `i` vẫn còn là nguyên tố thì **mọi bội của `i` (bắt đầu từ `i * i`) đều là hợp số** → đánh dấu `false`.
- Những số còn `true` sau cùng chính là số nguyên tố.

Ví dụ với `n = 30`:

```
2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 ... 30
         ^  ^           ^           ^           ^
         gạch bội của 2: 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30
            gạch bội của 3: 9, 15, 21, 27
               gạch bội của 5: 25
=> Số nguyên tố: 2, 3, 5, 7, 11, 13, 17, 19, 23, 29
```

### 2. Độ phức tạp

- **Thời gian:** `O(n log log n)` — mỗi hợp số bị gạch một số lần rất nhỏ.
- **Bộ nhớ:** `O(n)` — mảng đánh dấu.

### 3. Cài đặt

```cpp
#include <iostream>
#include <vector>

using namespace std;

vector<bool> sieve(int n) {
    vector<bool> is_prime(n + 1, true);
    if (n >= 0) is_prime[0] = false;
    if (n >= 1) is_prime[1] = false;

    for (long long i = 2; i * i <= n; ++i) {
        if (is_prime[i]) {
            // Bắt đầu từ i * i để tránh tràn số với i lớn khi dùng long long
            for (long long j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}

int main() {
    int n;
    cin >> n;

    vector<bool> is_prime = sieve(n);

    for (int i = 2; i <= n; ++i) {
        if (is_prime[i]) {
            cout << i << " ";
        }
    }
    cout << "\n";
    return 0;
}
```

### 4. Những điểm cần chú ý

| Điểm | Giải thích |
| --- | --- |
| **Duyệt `i` đến `√n`** | Mọi hợp số ≤ n đều có ước nhỏ nhất ≤ `√n`. Khi `i > √n`, bội nhỏ nhất còn lại `i * i` đã `> n` nên không cần xét nữa. |
| **Bắt đầu từ `i * i`, không phải `2 * i`** | Các bội `2i, 3i, ..., (i-1)i` đều đã bị gạch bởi các số nguyên tố nhỏ hơn. Bỏ qua chúng giúp tiết kiệm khoảng 2 lần thao tác. |
| **Dùng `long long` cho biến lặp** | Để tránh tràn số khi tính `i * i`. Với `int` và `n` gần `2^31`, `i * i` có thể overflow. |
| **Điều kiện `n >= 0` / `n >= 1`** | Bảo vệ khi `n = 0`. Nếu đọc `is_prime[1]` với `n = 0` sẽ truy cập ngoài mảng → lỗi. |
| **`vector<bool>` là specialization** | Được nén thành bit giúp tiết kiệm bộ nhớ (~n/8 byte), nhưng truy cập hơi chậm hơn `vector<char>`. Nếu cần tốc độ tối đa có thể dùng `vector<char>` hoặc `vector<uint8_t>`. |
| **`is_prime[i]` trong vòng ngoài** | Chỉ cần gạch bội khi `i` còn là nguyên tố. Nếu `i` đã là hợp số thì các bội của nó chắc chắn đã bị gạch. |

### 5. Các biến thể

#### 5.1. Sàng biến đổi (chỉ lưu số lẻ) — nhanh gấp đôi

Mọi số chẵn > 2 đều là hợp số, nên chỉ cần quản lý các số lẻ.

```cpp
vector<bool> sieve_odd(int n) {
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;

    if (n >= 4) {
        for (long long i = 4; i <= n; i += 2) is_prime[i] = false;
    }
    for (long long i = 3; i * i <= n; i += 2) {
        if (is_prime[i]) {
            for (long long j = i * i; j <= n; j += 2 * i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}
```

#### 5.2. Sàng đoạn (Segmented Sieve) — tìm nguyên tố trong `[L, R]` với `R` lớn

Dùng sàng nhỏ đến `√R`, rồi gạch trên đoạn `[L, R]` bằng các nguyên tố đó. Phù hợp khi `R ≈ 10^12` nhưng `R - L` vừa phải.

#### 5.3. Sàng nhỏ nhất (Smallest Prime Factor — SPF)

Lưu ước nguyên tố nhỏ nhất của mỗi số, phục vụ phân tích thừa số nhanh `O(log n)`.

```cpp
vector<int> spf;
void build_spf(int n) {
    spf.assign(n + 1, 0);
    for (int i = 2; i <= n; ++i) spf[i] = i;
    for (long long i = 2; i * i <= n; ++i) {
        if (spf[i] == i) {                  // i là nguyên tố
            for (long long j = i * i; j <= n; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
}
```

Sau đó phân tích `x`:

```cpp
while (x > 1) {
    int p = spf[x];
    int cnt = 0;
    while (x % p == 0) { x /= p; ++cnt; }
    // p là thừa số nguyên tố, cnt là số mũ
}
```

### 6. Ứng dụng thường gặp

- Đếm số nguyên tố ≤ n.
- Phân tích thừa số nguyên tố (qua SPF).
- Đếm ước số, tổng ước (từ phân tích thừa số).
- Kiểm tra nguyên tố cho nhiều truy vấn → sàng trước một lần rồi tra `O(1)`.
- Tiền xử lý phi hàm Euler `φ(n)`, hàm Möbius, ...
