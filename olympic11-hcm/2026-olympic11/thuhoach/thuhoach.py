import os
import sys

input_file = os.path.join(sys.path[0], 'thuhoach.inp')
output_file = os.path.join(sys.path[0], 'thuhoach.out')

n = k = l = 0

# ps là mảng cộng dồn
# ps[f] là tổng giá trị của các thửa ruộng từ thửa 1 đến thửa f
ps = []

# d[m][f] là tổng giá trị lớn nhất thu được bằng cách đặt đúng m máy trong phạm vi f thửa ruộng đầu tiên
d = []

INF = 4 * 10 ** 18

def input():
    global n, k, l, ps

    sys.stdin = open(input_file, 'r')

    # Đọc toàn bộ dữ liệu vô bộ nhớ đệm và tách thành các token
    data = sys.stdin.read().split()

    iterator = iter(data)

    n = int(next(iterator))
    k = int(next(iterator))
    l = int(next(iterator))

    ps = [0] * (n + 1)

    for i in range(1, n + 1):
        w = int(next(iterator))
        ps[i] = ps[i - 1] + w


def process():
    global d

    # Khởi tạo mảng d
    d = [[-INF] * (n + 1) for _ in range(k + 1)]

    for f in range (n + 1):
        d[0][f] = 0
    
    # Duyệt các máy gặt từ 1 đến k
    for m in range(1, k + 1):
        # Duyệt các thửa ruộng từ (m * l) đến n
        # Cần ít nhất (m * l) thửa ruộng để đặt đủ m máy gặt mà không chồng lấn
        for f in range(m * l, n + 1):
            # Tổng giá trị của l thửa ruộng liên tiếp kết thúc tại thửa f: đoạn [f - l + 1, f]
            window_sum = ps[f] - ps[f - l]

            # Chọn phương án tốt hơn giữa hai phương án
            # 1. Không đặt máy gặt kết thúc tại thửa f: d[m][f - 1]
            # 2. Đặt máy gặt thứ m để gặt đoạn [f - l + 1, f]: d[m - 1][f - l] + window_sum
            d[m][f] = max(d[m][f - 1], d[m - 1][f - l] + window_sum)


def output():
    sys.stdout = open(output_file, 'w')
    
    # In ra tổng giá trị lớn nhất khi đặt đủ k máy gặt trên n thửa ruộng
    print(d[k][n])


if __name__ == '__main__':
    input()
    process()
    output()

    sys.stdin.close()
    sys.stdout.close()