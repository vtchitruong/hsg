#include <iostream>
#include <vector>
#include <algorithm>

#define input_file "thuhoach.inp"
#define output_file "thuhoach.out"

using namespace std;

typedef long long int lli;

int n, k, l;

// ps là mảng cộng dồn
// ps[f] là tổng giá trị của các thửa ruộng từ thửa 1 đến thửa f
vector<lli> ps;

// d[m][f] là tổng giá trị lớn nhất thu được bằng cách đặt đúng m máy trong phạm vi f thửa ruộng đầu tiên
vector<vector<lli>> d;

const lli INF = 4e18;

void input()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen(input_file, "r", stdin);

    if (!(cin >> n >> k >> l))
        return;

    ps.resize(n + 1, 0);

    for (int i = 1; i < n + 1; ++i)
    {
        lli w;
        cin >> w;
        ps[i] = ps[i - 1] + w;
    }
}

void process()
{
    // Khởi tạo mảng d
    d.resize(k + 1, vector<lli>(n + 1, -INF));

    for (int f = 0; f < n + 1; ++f)
    {
        d[0][f] = 0;
    }

    // Duyệt các máy gặt từ 1 đến k
    for (int m = 1; m <= k; ++m)
    {
        // Duyệt các thửa ruộng từ (m * l) đến n
        // Cần ít nhất (m * l) thửa ruộng để đặt đủ m máy gặt mà không chồng lấn
        for (int f = m * l; f <= n; ++f)
        {
            // Tổng giá trị của l thửa ruộng liên tiếp kết thúc tại thửa f: đoạn [f - l + 1, f]
            lli window_sum = ps[f] - ps[f - l];

            // Chọn phương án tốt hơn giữa hai phương án
            // 1. Không đặt máy gặt kết thúc tại thửa f: d[m][f - 1]
            // 2. Đặt máy gặt thứ m để gặt đoạn [f - l + 1, f]: d[m - 1][f - l] + window_sum
            d[m][f] = max(d[m][f - 1], d[m - 1][f - l] + window_sum);
        }
    }
}

void output()
{
    freopen(output_file, "w", stdout);

    // In ra tổng giá trị lớn nhất khi đặt đủ k máy gặt trên n thửa ruộng
    cout << d[k][n];
}

int main()
{
    input();
    process();
    output();

    return 0;
}