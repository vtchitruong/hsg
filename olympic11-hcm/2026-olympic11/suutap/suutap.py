import os
import sys
from bisect import bisect_left

input_file = os.path.join(sys.path[0], 'suutap.inp')
output_file = os.path.join(sys.path[0], 'suutap.out')

n = k = 0
c = []

min_len = 0

def input():
    global n, k, c

    sys.stdin = open(input_file, 'r')

    data = sys.stdin.read().split()

    iterator = iter(data)

    n = int(next(iterator))
    k = int(next(iterator))

    c = [0] * n

    for i in range(n):
        c[i] = int(next(iterator))


def process():
    global c, min_len

    # Sắp xếp và loại bỏ các màu trùng nhau để nén số
    colors = sorted(set(c))

    # Xóa các màu trùng nhau trong colors
    # colors chứa các màu của input và không trùng nhau
    colors = list(dict.fromkeys(colors))

    # Nén số: thay màu c[i] bằng chỉ số (tính từ 0) của màu đó trong mảng colors đã sắp xếp
    # Các viên đá cùng màu ban đầu sẽ nhận cùng một chỉ số mới
    c = [bisect_left(colors, value) for value in c]
    
    # Khởi tạo mảng tần số
    # f[m] là số lượng viên đá có màu m đang nằm trong phạm vi cửa sổ trượt
    f = [0] * len(colors)

    # Khởi tạo số lượng màu phân biệt
    distinct = 0

    # Khởi tạo con trỏ trái
    left = 0

    # Khởi tạo số lượng viên đá ít nhất
    min_len = n + 1

    # Dùng cửa sổ trượt
    for right in range(n):
        # Nếu tần số chuyển từ 0 thành 1 thì tăng một màu
        if f[c[right]] == 0:
            distinct += 1

        # Cập nhật tần số của màu nằm ở con trỏ phải
        f[c[right]] += 1

        # Nếu số lượng màu phân biệt đã thỏa điều kiện ít nhất k
        while distinct >= k:
            # Cập nhật lại số lượng viên đá
            min_len = min(min_len, right - left + 1)

            # Cập nhật tần số của màu nằm ở con trỏ trái
            f[c[left]] -= 1

            # Nếu tần số quay về 0 thì giảm đi một màu
            if f[c[left]] == 0:
                distinct -= 1

            # Thu nhỏ cửa sổ bằng con trỏ trái
            left += 1


def output():
    sys.stdout = open(output_file, 'w')

    if min_len > n:
        print(-1)
    else:
        print(min_len)


if __name__ ==  '__main__':
    input()
    process()
    output()

    sys.stdin.close()
    sys.stdout.close()