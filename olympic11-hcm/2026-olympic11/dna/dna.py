import os
import sys

input_file = os.path.join(sys.path[0], 'dna.inp')
output_file = os.path.join(sys.path[0], 'dna.out')

n = k = 0
result = 0


# Hàm dùng để lấy mã của một nucleotitde
def get_id(nuc):
    if nuc == 'A':
        return 0
    if nuc == 'T':
        return 1
    if nuc == 'G':
        return 2

    return 3


# Hàm dùng để kiểm tra chuỗi DNA là bất thường
def is_abnormal(d):
    # Mảng tần số
    f = [0] * 4

    # Vị trí xuất hiện cuối cùng của mỗi nucleotide
    last_position = [-1] * 4

    # Duyệt chuỗi DNA
    for i in range(len(d)):
        # Lấy mã số của nucleotide
        id = get_id(d[i])

        # Điều kiện bất thường 3: khoảng cách giữa các nucleotide cùng loại liên tiếp > k
        if last_position[id] != -1 and i - last_position[id] > k:
            return 1

        last_position[id] = i
        f[id] += 1
    

    # Độ da dạng
    diversity = 0

    # Duyệt mảng tần số
    for id in range(4):
        # Nếu nucleotide id xuất hiện từ một lần trở lên
        if f[id] > 0:
            # thì tăng độ đa dạng
            diversity += 1

            # Điều kiện bất thường 2: nucleotide id chỉ xuất hiện đúng một lần
            if f[id] == 1:
                return 1

    # Điều kiện bất thường 1: độ đa dạng nhỏ hơn 3
    if diversity < 3:
        return 1

    return 0


def input():
    global n, k, result

    sys.stdin = open(input_file, 'r')

    # Đọc toàn bộ dữ liệu vô bộ nhớ đệm và tách thành các token
    data = sys.stdin.read().split()

    iterator = iter(data)

    n = int(next(iterator))
    k = int(next(iterator))

    for i in range(n):
        dna = str(next(iterator))

        # Kiểm tra chuỗi DNA
        mark = is_abnormal(dna)

        # Chuyển đổi số nhị phân thành thập phân
        result = (result << 1) | mark


def output():
    sys.stdout = open(output_file, 'w')
    print(result)


if __name__ == '__main__':
    input()
    output()

    sys.stdin.close()
    sys.stdout.close()