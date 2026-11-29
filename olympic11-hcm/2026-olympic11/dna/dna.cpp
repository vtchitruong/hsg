#include <iostream>
#include <vector>

#define input_file "dna.inp"
#define output_file "dna.out"

using namespace std;

int n, k;
int result = 0;

// Hàm dùng để lấy mã của một nucleotitde
int get_id(char nuc)
{
    if (nuc == 'A')
        return 0;
    if (nuc == 'T')
        return 1;
    if (nuc == 'G')
        return 2;

    return 3;
}

// Hàm dùng để kiểm tra chuỗi DNA là bất thường
int is_abnormal(const string &d)
{
    // Mảng tần số
    vector<int> f(4, 0);

    // Vị trí xuất hiện cuối cùng của mỗi nucleotide
    vector<int> last_position(4, -1);

    // Duyệt chuỗi DNA
    for (int i = 0; i < (int)d.size(); ++i)
    {
        // Lấy mã số của nucleotide
        int id = get_id(d[i]);

        // Điều kiện bất thường 3: khoảng cách giữa các nucleotide cùng loại liên tiếp > k
        if (last_position[id] != -1 && (i - last_position[id] > k))
            return 1;

        last_position[id] = i;
        f[id]++;
    }

    // Độ da dạng
    int diversity = 0;

    // Duyệt mảng tần số
    for (int id = 0; id < 4; ++id)
    {
        // Nếu nucleotide id xuất hiện từ một lần trở lên
        if (f[id] > 0)
        {
            // thì tăng độ đa dạng
            diversity++;

            // Điều kiện bất thường 2: nucleotide id chỉ xuất hiện đúng một lần
            if (f[id] == 1)
                return 1;
        }
    }

    // Điều kiện bất thường 1: độ đa dạng nhỏ hơn 3
    if (diversity < 3)
        return 1;

    return 0;
}

void input()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen(input_file, "r", stdin);

    if (!(cin >> n >> k))
        return;

    for (int i = 0; i < n; ++i)
    {
        string dna;
        cin >> dna;

        // Kiểm tra chuỗi DNA
        int mark = is_abnormal(dna);

        // Chuyển đổi số nhị phân thành thập phân
        result = (result << 1) | mark;
    }
}

void output()
{
    freopen(output_file, "w", stdout);

    cout << result;
}

int main()
{
    input();
    output();

    return 0;
}