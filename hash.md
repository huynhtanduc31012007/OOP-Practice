# Thuật toán Hash (Băm chuỗi)

Trong Lập trình thi đấu (Competitive Programming), **String Hash** (Băm chuỗi) là một kỹ thuật mạnh mẽ giúp so sánh hai xâu ký tự với độ phức tạp thời gian là $O(1)$ sau khi đã mất một khoảng thời gian tiền xử lý là $O(N)$. 

Kỹ thuật này đặc biệt hữu ích trong các bài toán so khớp chuỗi (String Matching), tìm xâu con chung dài nhất, hay đếm số lượng xâu con phân biệt.

---

## 1. Ý tưởng cốt lõi

Thay vì so sánh trực tiếp từng ký tự của hai xâu (có thể mất thời gian lên tới $O(N)$), thuật toán Hash chuyển đổi mỗi xâu thành một con số nguyên duy nhất (gọi là **mã hash**). 

Để tính mã hash của một xâu $S$ có độ dài $n$ ($S = s_1 s_2 \dots s_n$), ta coi $S$ như một con số biểu diễn trong hệ cơ số $B$. Công thức Polynomial Rolling Hash phổ biến nhất là:

$$H(S) = \left( s_1 \cdot B^{n-1} + s_2 \cdot B^{n-2} + \dots + s_n \cdot B^0 \right) \pmod M$$

Trong đó:
*   **$B$ (Base - Cơ số):** Thường được chọn là một số nguyên tố lớn hơn số lượng ký tự có thể có trong bảng chữ cái (ví dụ: $B = 31$, $B = 311$, hoặc $B = 257$ nếu bảng chữ cái là ASCII).
*   **$M$ (Modulo - Số dư):** Quá trình tính toán với cơ số $B$ sẽ khiến con số tăng lên rất nhanh và gây ra lỗi tràn số (overflow). Do đó, ta cần lấy phần dư cho một số nguyên tố lớn $M$ (thường chọn $M = 10^9 + 7$ hoặc $M = 10^9 + 9$).

---

## 2. Tính mã Hash của một xâu con trong $O(1)$

Sức mạnh thực sự của String Hash nằm ở khả năng truy xuất mã hash của một xâu con bất kỳ $S[i \dots j]$ trong thời gian $O(1)$. 

**Bước 1: Tiền xử lý (Preprocessing) trong $O(N)$**
Ta xây dựng một mảng $H$ trong đó $H[i]$ lưu mã hash của tiền tố độ dài $i$:
$$H[i] = (H[i-1] \cdot B + s_i) \pmod M$$
Đồng thời, ta tính trước một mảng $P$ lưu các lũy thừa của $B$: $P[i] = B^i \pmod M$.

**Bước 2: Truy vấn xâu con $S[i \dots j]$ trong $O(1)$**
Mã hash của đoạn từ $i$ đến $j$ được tính bằng công thức:
$$H(i, j) = \left( H[j] - H[i-1] \cdot P[j - i + 1] \right) \pmod M$$

*Lưu ý:* Trong ngôn ngữ C++, phép trừ modulo có thể sinh ra số âm. Do đó, ta cần cộng thêm $M$ để đảm bảo kết quả luôn dương:
$$H(i, j) = \left( H[j] - (H[i-1] \cdot P[j - i + 1]) \pmod M + M \right) \pmod M$$

---

## 3. Cài đặt C++ cơ bản

Dưới đây là một mẫu code (template) cơ bản áp dụng Hash để kiểm tra xem hai xâu con có giống nhau hay không.

```cpp
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int BASE = 311;
const long long MOD = 1e9 + 7;

vector<long long> H, P;

// Hàm khởi tạo mảng Hash và mảng lũy thừa
void buildHash(const string& s) {
    int n = s.length();
    H.assign(n + 1, 0);
    P.assign(n + 1, 0);
    P[0] = 1;

    for (int i = 1; i <= n; i++) {
        // Lưu ý: Chuỗi string trong C++ bắt đầu từ 0, nên ký tự thứ i là s[i-1]
        H[i] = (H[i - 1] * BASE + s[i - 1]) % MOD;
        P[i] = (P[i - 1] * BASE) % MOD;
    }
}

// Lấy mã hash của xâu con từ vị trí i đến j (1-indexed)
long long getHash(int i, int j) {
    long long hash_val = (H[j] - H[i - 1] * P[j - i + 1]) % MOD;
    if (hash_val < 0) hash_val += MOD;
    return hash_val;
}

int main() {
    string s = "abracadabra";
    buildHash(s);

    // Kiểm tra xâu con s[1..4] ("abra") và s[8..11] ("abra")
    if (getHash(1, 4) == getHash(8, 11)) {
        cout << "Hai xâu con giống nhau!" << endl;
    }
    return 0;
}
```

---

## 4. Xung đột Hash (Collision) & Double Hash

### Xung đột Hash
Xung đột xảy ra khi hai xâu $S$ và $T$ hoàn toàn khác nhau nhưng vô tình sinh ra cùng một mã Hash: $H(S) = H(T)$. Theo **Nghịch lý ngày sinh (Birthday Paradox)**, nếu bạn lấy modulo $M = 10^9 + 7$, thì chỉ cần so sánh khoảng $\approx \sqrt{10^9}$ (khoảng $3 \times 10^4$) xâu là đã có xác suất đụng độ rất cao. Trong các nền tảng thi đấu như Codeforces, các hằng số phổ biến ($M = 10^9+7$, $B = 311$) thường bị hacker cố tình tạo test case để sinh ra đụng độ.

### Double Hash (Băm kép)
Để tránh đụng độ và tránh bị hack, ta sử dụng đồng thời **hai hệ cơ số** hoặc **hai số modulo** khác nhau. 
Mã hash của xâu $S$ lúc này sẽ là một cặp giá trị (pair):
$$H_{double}(S) = \langle H_1(S), H_2(S) \rangle$$

*   **Hệ 1:** Sử dụng $B_1 = 311, M_1 = 10^9 + 7$
*   **Hệ 2:** Sử dụng $B_2 = 331, M_2 = 10^9 + 9$

Chỉ khi cả hai thành phần của cặp mã hash này hoàn toàn trùng khớp, ta mới kết luận hai xâu giống nhau. Xác suất đụng độ lúc này giảm xuống chỉ còn $\frac{1}{M_1 \times M_2}$, là một con số đủ nhỏ để an toàn trước mọi test case.



## 5. Hash Tràn (Overflow Hash / Modulo $2^{64}$)

**Hash tràn** là một kỹ thuật biến thể của String Hash, trong đó thay vì thực hiện phép toán chia lấy dư (`% MOD`) một cách thủ công với các số nguyên tố lớn (như $10^9+7$ hay $998244353$), chúng ta tận dụng tính chất tràn số của kiểu dữ liệu 64-bit không dấu (`unsigned long long` trong C++).

Kiểu dữ liệu `unsigned long long` có giới hạn biểu diễn là $2^{64} - 1$. Trong C++, khi một toán hạng vượt quá giới hạn này, nó sẽ tự động quay vòng (overflow) về $0$. Tính chất này về mặt toán học hoàn toàn tương đương với việc thực hiện phép toán modulo cho $M = 2^{64}$.

### Ưu điểm
- **Tốc độ thực thi cực nhanh:** Tránh được hoàn toàn phép toán `%` (chia lấy dư) — một trong những phép toán tốn kém nhiều chu kỳ CPU nhất. Code chạy mượt và nhanh hơn đáng kể.
- **Cài đặt siêu gọn:** Mã nguồn (code) sạch sẽ và đơn giản hơn, không cần phải quan tâm đến việc cộng thêm `MOD` trước khi chia lấy dư để tránh số âm như cách làm thông thường.

### Cảnh báo nguy hiểm (Anti-Hash)
- Modulo $2^{64}$ **không phải là số nguyên tố**. Do thuật toán tràn số là cố định (Deterministic) và số mũ 2 có tính chu kỳ dễ phân tích, các nền tảng thi đấu như **Codeforces** thường có những bộ test (điển hình là chuỗi Thue-Morse) được thiết kế đặc biệt (Anti-hash) để tạo ra các Hash Collision (Đụng độ Hash).
- **Lời khuyên:** Chỉ dùng Hash tràn đơn thuần khi bạn chắc chắn kỳ thi/nền tảng không có Anti-hash. Để an toàn tuyệt đối trên các nền tảng lớn, hãy dùng **Double Hash** (kết hợp 2 module nguyên tố, hoặc 1 module nguyên tố lớn kết hợp với Hash tràn).

### Code C++ minh họa

```cpp
#include <bits/stdc++.h>
using namespace std;

const int BASE = 311; // Cơ số, thường chọn số nguyên tố lớn hơn bảng chữ cái

struct OverflowHash {
    // Sử dụng unsigned long long để tận dụng tràn số
    vector<unsigned long long> h, p; 

    OverflowHash(const string& s) {
        int n = s.size();
        h.assign(n + 1, 0);
        p.assign(n + 1, 1);
        
        for (int i = 1; i <= n; i++) {
            // Không cần % MOD, tự động tràn khi vượt quá 2^64 - 1
            h[i] = h[i - 1] * BASE + s[i - 1]; 
            p[i] = p[i - 1] * BASE;
        }
    }

    // Lấy mã hash của chuỗi con từ L đến R (1-indexed)
    unsigned long long getHash(int L, int R) {
        // Tự động xử lý tràn số ngay cả khi có phép trừ (không sợ giá trị âm)
        return h[R] - h[L - 1] * p[R - L + 1];
    }
};

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0);
    string s = "abracadabra";
    OverflowHash hash_s(s);
    
    // Hash của "abra" từ 1->4 và 8->11
    cout << hash_s.getHash(1, 4) << "\n";
    cout << hash_s.getHash(8, 11) << "\n";
    
    return 0;
}