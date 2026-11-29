#include <iostream>
#include <vector>
#include <algorithm>

#define input_file "suutap.inp"
#define output_file "suutap.out"

using namespace std;

int n, k;
vector<int> c;

int min_len;

void input()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen(input_file, "r", stdin);

    if (!(cin >> n >> k))
        return;

    c.resize(n);

    for (int i = 0; i < n; ++i)
        cin >> c[i];
}

void process()
{
    // Sao chép mảng c thành mảng colors
    vector<int> colors = c;

    // Sắp xếp mảng colors theo thứ tự tăng dần
    sort(colors.begin(), colors.end());

    // Xóa các màu trùng nhau trong colors
    // colors chứa các màu của input và không trùng nhau
    colors.erase(unique(colors.begin(), colors.end()), colors.end());

    // Nén số: thay màu c[i] bằng chỉ số (tính từ 0) của màu đó trong mảng colors đã sắp xếp
    // Các viên đá cùng màu ban đầu sẽ nhận cùng một chỉ số mới
    for (int i = 0; i < n; ++i)
    {
        c[i] = lower_bound(colors.begin(), colors.end(), c[i]) - colors.begin();
    }

    // Khởi tạo mảng tần số
    // f[m] là số lượng viên đá có màu m đang nằm trong phạm vi cửa sổ trượt
    vector<int> f((int)colors.size(), 0);

    // Khởi tạo số lượng màu phân biệt
    int distinct = 0;

    // Khởi tạo con trỏ trái
    int left = 0;

    // Khởi tạo số lượng viên đá ít nhất
    min_len = n + 1;

    // Dùng cửa sổ trượt
    for (int right = 0; right < n; ++right)
    {
        // Nếu tần số chuyển từ 0 thành 1 thì tăng một màu
        if (f[c[right]] == 0)
            ++distinct;

        // Cập nhật tần số của màu nằm ở con trỏ phải
        f[c[right]]++;

        // Nếu số lượng màu phân biệt đã thỏa điều kiện ít nhất k
        while (distinct >= k)
        {
            // Cập nhật lại số lượng viên đá
            min_len = min(min_len, right - left + 1);

            // Cập nhật tần số của màu nằm ở con trỏ trái
            --f[c[left]];

            // Nếu tần số quay về 0 thì giảm đi một màu
            if (f[c[left]] == 0)
                --distinct;

            // Thu nhỏ cửa sổ bằng con trỏ trái
            ++left;
        }
    }
}

void output()
{
    freopen(output_file, "w", stdout);

    cout << (min_len > n ? -1 : min_len);
}

int main()
{
    input();
    process();
    output();

    return 0;
}