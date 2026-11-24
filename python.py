INF = 10**9

TESTS = {
    1: [
        [0, INF, INF, INF, INF, INF, INF],
        [1, 0, -1, 5, INF, INF, INF],
        [2, 4, 0, 3, INF, -2, 6],
        [7, 8, -4, 0, INF, INF, INF],
        [INF, 10, INF, 11, 0, INF, 9],
        [12, INF, 13, INF, 14, 0, INF],
        [-5, 15, INF, -6, INF, 16, 0]
    ],
    2: [
        [0, INF, 1, INF, 3, INF, 4],
        [INF, 0, INF, 5, INF, INF, INF],
        [2, INF, 0, INF, INF, -2, 6],
        [7, 8, INF, 0, INF, INF, INF],
        [INF, 10, INF, 11, 0, INF, 9],
        [12, INF, 13, INF, INF, 0, INF],
        [-3, 14, INF, -1, INF, INF, 0]
    ],
    3: [
        [0, INF, 1, INF, 15, INF, INF],
        [INF, 0, -1, 3, INF, 4, INF],
        [2, INF, 0, -2, INF, INF, 6],
        [7, 8, 5, 0, INF, INF, INF],
        [INF, 10, INF, 11, 0, INF, 9],
        [12, INF, 13, INF, 14, 0, INF],
        [15, INF, INF, -6, INF, -3, 0]
    ],
    4: [
        [0, INF, 1, INF, 3, INF, 4],
        [2, 0, INF, 5, INF, INF, INF],
        [-2, INF, 0, INF, INF, -2, 6],
        [INF, 8, INF, 0, INF, INF, INF],
        [INF, INF, INF, 7, 0, INF, 9],
        [11, INF, 12, INF, INF, 0, INF],
        [INF, -4, INF, -1, INF, 10, 0]
    ],
    5: [
        [0, 1, 2, 7, INF, 12, INF],
        [INF, 0, -1, 5, INF, INF, INF],
        [INF, INF, 0, 3, INF, 4, 6],
        [INF, 8, -4, 0, INF, INF, INF],
        [INF, 10, INF, 11, 0, INF, 9],
        [INF, INF, 13, INF, 14, 0, INF],
        [-5, 15, INF, -6, INF, 16, 0]
    ],
    6: [
        [0, 2, -5, INF, INF, INF, 4],
        [1, 0, INF, 5, INF, INF, INF],
        [3, INF, 0, INF, INF, -2, 6],
        [7, 8, INF, 0, INF, INF, -4],
        [INF, -1, INF, 11, 0, INF, 9],
        [10, INF, 12, INF, INF, 0, INF],
        [-3, INF, INF, INF, INF, INF, 0]
    ],
    7: [
        [0, INF, INF, INF, INF, INF, INF],
        [INF, 0, 5, INF, INF, INF, INF],
        [2, INF, 0, INF, INF, -2, 6],
        [7, 8, INF, 0, INF, INF, INF],
        [INF, 10, INF, INF, 0, INF, 9],
        [12, INF, 13, INF, INF, 0, INF],
        [-5, 15, INF, -6, INF, INF, 0]
    ],
    8: [
        [0, INF, 1, INF, 3, INF, 4],
        [INF, 0, INF, INF, INF, INF, INF],
        [2, INF, 0, INF, INF, -2, 6],
        [7, 8, INF, 0, INF, INF, INF],
        [INF, 10, INF, 11, 0, INF, 9],
        [INF, INF, INF, INF, INF, 0, INF],
        [-3, 14, INF, -1, INF, INF, 0]
    ],
    9: [
        [0, INF, 1, INF, 3, INF, 4],
        [INF, 0, 2, 5, INF, 7, INF],
        [INF, 12, 0, INF, INF, -2, 6],
        [INF, 8, INF, 0, 13, INF, INF],
        [INF, 10, INF, 11, 0, -3, 9],
        [INF, INF, INF, INF, INF, 0, INF],
        [INF, 14, INF, -1, INF, INF, 0]
    ],
    10: [
        [0, INF, INF, INF, 3, INF, 4],
        [INF, 0, -1, INF, INF, INF, INF],
        [2, 5, 0, INF, 8, -2, 6],
        [7, INF, 12, 0, INF, 11, INF],
        [INF, 1, INF, 10, 0, INF, 9],
        [INF, INF, INF, -4, INF, 0, INF],
        [8, INF, -3, 10, INF, INF, 0]
    ]
}

def read_int(prompt, low, high):
    while True:
        try:
            val = int(input(prompt))
            if low <= val <= high:
                return val
            print(f"Введіть число від {low} до {high}.")
        except ValueError:
            print("Помилка вводу. Введіть ціле число.")

def read_manual_matrix():
    n = read_int("Введіть кількість вершин (2..20): ", 2, 20)
    print("Вводьте рядки через пробіл (для нескінченності пишіть inf):")
    mat = []
    for i in range(n):
        while True:
            parts = input(f"Рядок {i + 1}: ").strip().split()
            if len(parts) != n:
                print(f"Потрібно ввести рівно {n} значень.")
                continue
            row = []
            ok = True
            for p in parts:
                if p.lower() in ("inf", "∞"):
                    row.append(INF)
                else:
                    try:
                        row.append(int(p))
                    except ValueError:
                        ok = False
                        break
            if ok:
                mat.append(row)
                break
            print("Некоректні дані, повторіть рядок.")
    return mat

def floyd_warshall(mat):
    n = len(mat)
    dist = [row[:] for row in mat]
    nxt = [[j if (i != j and mat[i][j] < INF) else -1 for j in range(n)] for i in range(n)]

    for k in range(n):
        for i in range(n):
            for j in range(n):
                if dist[i][k] < INF and dist[k][j] < INF and dist[i][k] + dist[k][j] < dist[i][j]:
                    dist[i][j] = dist[i][k] + dist[k][j]
                    nxt[i][j] = nxt[i][k]

    has_neg_cycle = any(dist[i][i] < 0 for i in range(n))
    return dist, nxt, has_neg_cycle

def print_matrix(mat, title, is_next=False):
    print(f"\n{title}:")
    for row in mat:
        line = []
        for val in row:
            if is_next:
                line.append(f"{'-':>4}" if val == -1 else f"{val + 1:>4}")
            else:
                line.append(f"{'INF':>4}" if val >= INF else f"{val:>4}")
        print(" ".join(line))

def reconstruct_path(nxt, u, v):
    if nxt[u][v] == -1:
        return None
    path = [u + 1]
    cur = u
    steps = 0
    while cur != v:
        cur = nxt[cur][v]
        if cur == -1 or steps > len(nxt):
            return None
        path.append(cur + 1)
        steps += 1
    return path

def main():
    while True:
        print("\n=== АЛГОРИТМ ФЛОЙДА-УОРШЕЛЛА ===")
        print("1 - Обрати тест із Додатку 2 (1..10)")
        print("2 - Ввести матрицю вручну")
        print("0 - Вихід")
        choice = read_int("Ваш вибір: ", 0, 2)
        if choice == 0:
            break

        if choice == 1:
            t_num = read_int("Номер тесту (1..10): ", 1, 10)
            mat = TESTS[t_num]
        else:
            mat = read_manual_matrix()

        dist, nxt, has_neg = floyd_warshall(mat)
        if has_neg:
            print("\nУВАГА: У графі виявлено цикл від'ємної ваги! Найкоротші шляхи не визначені.")
            print_matrix(dist, "Матриця відстаней після ітерацій")
            continue

        print("\nРежим роботи:")
        print("1 - Для всіх пар вершин")
        print("2 - Для конкретної пари вершин")
        mode = read_int("Оберіть режим: ", 1, 2)

        if mode == 1:
            print_matrix(dist, "Матриця мінімальних відстаней")
            print_matrix(nxt, "Матриця найкоротших шляхів (наступна вершина)", is_next=True)
        else:
            n = len(mat)
            u = read_int(f"Початкова вершина (1..{n}): ", 1, n) - 1
            v = read_int(f"Кінцева вершина (1..{n}): ", 1, n) - 1
            if dist[u][v] >= INF:
                print(f"Шляху з вершини {u + 1} у вершину {v + 1} не існує.")
            elif u == v:
                print(f"Відстань: 0, Шлях: {u + 1}")
            else:
                path = reconstruct_path(nxt, u, v)
                print(f"Мінімальна відстань: {dist[u][v]}")
                print("Найкоротший шлях:", " -> ".join(map(str, path)))

if __name__ == "__main__":
    main()