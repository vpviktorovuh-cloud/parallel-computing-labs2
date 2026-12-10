#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <string>
#include <limits>
#include <omp.h>

using namespace std;

const int INF = 1000000000;

int readInt(const string& prompt, int low, int high) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= low && val <= high) {
            return val;
        }
        cout << "Помилка вводу. Введіть число від " << low << " до " << high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double calcPoly(double x) {
    return ((((-0.0005 * x + 0.01) * x - 0.08) * x + 0.3) * x - 0.7) * x + 1.5;
}

void runTask1() {
    int n = readInt("Введіть розмірність масиву N (10000..1000000): ", 10000, 1000000);
    int t1 = readInt("Кількість потоків (варіант 1, напр. 2): ", 1, 64);
    int t2 = readInt("Кількість потоків (варіант 2, напр. 4): ", 1, 64);

    vector<double> A(n), C(n);
    mt19937 gen(42);
    uniform_real_distribution<double> dist(-10.0, 10.0);
    for (int i = 0; i < n; i++) {
        A[i] = dist(gen);
    }

    double t_start = omp_get_wtime();
    double sum_seq = 0.0;
    for (int i = 0; i < n; i++) {
        C[i] = calcPoly(A[i]);
        sum_seq += C[i];
    }
    double time_seq = omp_get_wtime() - t_start;

    auto runPar = [&](int threads) {
        double ts = omp_get_wtime();
        double sum_par = 0.0;
        #pragma omp parallel for reduction(+:sum_par) num_threads(threads)
        for (int i = 0; i < n; i++) {
            C[i] = calcPoly(A[i]);
            sum_par += C[i];
        }
        double elapsed = omp_get_wtime() - ts;
        return make_pair(sum_par, elapsed);
    };

    auto res1 = runPar(t1);
    auto res2 = runPar(t2);

    cout << fixed << setprecision(6);
    cout << "Перевірка елемента: A[0] = " << A[0] << " | C[0] = " << C[0] << "\n";
    cout << "\n--- Результати Завдання 1 (Варіант 10) ---\n";
    cout << "Послідовно:     сума = " << sum_seq << " | час = " << time_seq << " с\n";
    cout << "OpenMP (" << t1 << " пот.): сума = " << res1.first << " | час = " << res1.second
         << " с | прискорення = " << (time_seq / res1.second) << "x\n";
    cout << "OpenMP (" << t2 << " пот.): сума = " << res2.first << " | час = " << res2.second
         << " с | прискорення = " << (time_seq / res2.second) << "x\n";
}

vector<vector<int>> getTestMatrix(int id) {
    vector<vector<vector<int>>> tests = {
        {
            {0, INF, INF, INF, INF, INF, INF},
            {1, 0, -1, 5, INF, INF, INF},
            {2, 4, 0, 3, INF, -2, 6},
            {7, 8, -4, 0, INF, INF, INF},
            {INF, 10, INF, 11, 0, INF, 9},
            {12, INF, 13, INF, 14, 0, INF},
            {-5, 15, INF, -6, INF, 16, 0}
        },
        {
            {0, INF, 1, INF, 3, INF, 4},
            {INF, 0, INF, 5, INF, INF, INF},
            {2, INF, 0, INF, INF, -2, 6},
            {7, 8, INF, 0, INF, INF, INF},
            {INF, 10, INF, 11, 0, INF, 9},
            {12, INF, 13, INF, INF, 0, INF},
            {-3, 14, INF, -1, INF, INF, 0}
        },
        {
            {0, INF, 1, INF, 15, INF, INF},
            {INF, 0, -1, 3, INF, 4, INF},
            {2, INF, 0, -2, INF, INF, 6},
            {7, 8, 5, 0, INF, INF, INF},
            {INF, 10, INF, 11, 0, INF, 9},
            {12, INF, 13, INF, 14, 0, INF},
            {15, INF, INF, -6, INF, -3, 0}
        },
        {
            {0, INF, 1, INF, 3, INF, 4},
            {2, 0, INF, 5, INF, INF, INF},
            {-2, INF, 0, INF, INF, -2, 6},
            {INF, 8, INF, 0, INF, INF, INF},
            {INF, INF, INF, 7, 0, INF, 9},
            {11, INF, 12, INF, INF, 0, INF},
            {INF, -4, INF, -1, INF, 10, 0}
        },
        {
            {0, 1, 2, 7, INF, 12, INF},
            {INF, 0, -1, 5, INF, INF, INF},
            {INF, INF, 0, 3, INF, 4, 6},
            {INF, 8, -4, 0, INF, INF, INF},
            {INF, 10, INF, 11, 0, INF, 9},
            {INF, INF, 13, INF, 14, 0, INF},
            {-5, 15, INF, -6, INF, 16, 0}
        },
        {
            {0, 2, -5, INF, INF, INF, 4},
            {1, 0, INF, 5, INF, INF, INF},
            {3, INF, 0, INF, INF, -2, 6},
            {7, 8, INF, 0, INF, INF, -4},
            {INF, -1, INF, 11, 0, INF, 9},
            {10, INF, 12, INF, INF, 0, INF},
            {-3, INF, INF, INF, INF, INF, 0}
        },
        {
            {0, INF, INF, INF, INF, INF, INF},
            {INF, 0, 5, INF, INF, INF, INF},
            {2, INF, 0, INF, INF, -2, 6},
            {7, 8, INF, 0, INF, INF, INF},
            {INF, 10, INF, INF, 0, INF, 9},
            {12, INF, 13, INF, INF, 0, INF},
            {-5, 15, INF, -6, INF, INF, 0}
        },
        {
            {0, INF, 1, INF, 3, INF, 4},
            {INF, 0, INF, INF, INF, INF, INF},
            {2, INF, 0, INF, INF, -2, 6},
            {7, 8, INF, 0, INF, INF, INF},
            {INF, 10, INF, 11, 0, INF, 9},
            {INF, INF, INF, INF, INF, 0, INF},
            {-3, 14, INF, -1, INF, INF, 0}
        },
        {
            {0, INF, 1, INF, 3, INF, 4},
            {INF, 0, 2, 5, INF, 7, INF},
            {INF, 12, 0, INF, INF, -2, 6},
            {INF, 8, INF, 0, 13, INF, INF},
            {INF, 10, INF, 11, 0, -3, 9},
            {INF, INF, INF, INF, INF, 0, INF},
            {INF, 14, INF, -1, INF, INF, 0}
        },
        {
            {0, INF, INF, INF, 3, INF, 4},
            {INF, 0, -1, INF, INF, INF, INF},
            {2, 5, 0, INF, 8, -2, 6},
            {7, INF, 12, 0, INF, 11, INF},
            {INF, 1, INF, 10, 0, INF, 9},
            {INF, INF, INF, -4, INF, 0, INF},
            {8, INF, -3, 10, INF, INF, 0}
        }
    };
    return tests[id - 1];
}

void floydSeq(const vector<vector<int>>& mat, vector<vector<int>>& dist, vector<vector<int>>& nxt, double& elapsed) {
    int n = mat.size();
    dist = mat;
    nxt.assign(n, vector<int>(n, -1));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j && mat[i][j] < INF) nxt[i][j] = j;

    double ts = omp_get_wtime();
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] < INF && dist[k][j] < INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    nxt[i][j] = nxt[i][k];
                }
    elapsed = omp_get_wtime() - ts;
}

void floydPar(const vector<vector<int>>& mat, vector<vector<int>>& dist, vector<vector<int>>& nxt, int threads, double& total_time, vector<double>& thread_times) {
    int n = mat.size();
    dist = mat;
    nxt.assign(n, vector<int>(n, -1));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j && mat[i][j] < INF) nxt[i][j] = j;

    thread_times.assign(threads, 0.0);
    double ts = omp_get_wtime();
    #pragma omp parallel num_threads(threads)
    {
        int tid = omp_get_thread_num();
        double local_t = 0.0;
        for (int k = 0; k < n; k++) {
            double t0 = omp_get_wtime();
            #pragma omp for schedule(static)
            for (int i = 0; i < n; i++) {
                if (dist[i][k] >= INF) continue;
                for (int j = 0; j < n; j++) {
                    if (dist[k][j] < INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        nxt[i][j] = nxt[i][k];
                    }
                }
            }
            local_t += (omp_get_wtime() - t0);
        }
        thread_times[tid] = local_t;
    }
    total_time = omp_get_wtime() - ts;
}

void printMatrix(const vector<vector<int>>& m, const string& title, bool isNext) {
    cout << "\n" << title << ":\n";
    for (const auto& row : m) {
        for (int v : row) {
            if (isNext) cout << setw(4) << (v == -1 ? "-" : to_string(v + 1));
            else cout << setw(4) << (v >= INF ? "INF" : to_string(v));
        }
        cout << "\n";
    }
}

void runTask2() {
    cout << "\n1 - Обрати тест з Додатку 2 (1..10)\n";
    cout << "2 - Згенерувати випадковий граф (для заміру прискорення)\n";
    int src = readInt("Ваш вибір: ", 1, 2);

    vector<vector<int>> mat;
    if (src == 1) {
        int tid = readInt("Номер тесту (1..10): ", 1, 10);
        mat = getTestMatrix(tid);
    } else {
        int n = readInt("Кількість вершин (10..400): ", 10, 400);
        mat.assign(n, vector<int>(n, INF));
        mt19937 gen(42);
        uniform_int_distribution<int> w(1, 50);
        for (int i = 0; i < n; i++) {
            mat[i][i] = 0;
            for (int j = 0; j < n; j++)
                if (i != j && (gen() % 3 != 0)) mat[i][j] = w(gen);
        }
    }

    int t1 = readInt("Кількість потоків (варіант 1, напр. 2): ", 1, 64);
    int t2 = readInt("Кількість потоків (варіант 2, напр. 4): ", 1, 64);

    vector<vector<int>> d_seq, n_seq, d_p1, n_p1, d_p2, n_p2;
    double time_seq = 0, time_p1 = 0, time_p2 = 0;
    vector<double> tt1, tt2;

    floydSeq(mat, d_seq, n_seq, time_seq);
    floydPar(mat, d_p1, n_p1, t1, time_p1, tt1);
    floydPar(mat, d_p2, n_p2, t2, time_p2, tt2);

    bool neg = false;
    for (int i = 0; i < (int)d_seq.size(); i++)
        if (d_seq[i][i] < 0) neg = true;

    cout << fixed << setprecision(6);
    cout << "\n--- Заміри часу (Флойд-Уоршелл) ---\n";
    cout << "Послідовно: " << time_seq << " с\n";
    cout << "OpenMP (" << t1 << " пот.) загальний час: " << time_p1 << " с\n";
    for (int i = 0; i < t1; i++) cout << "  Потік " << i << ": " << tt1[i] << " с\n";
    cout << "OpenMP (" << t2 << " пот.) загальний час: " << time_p2 << " с\n";
    for (int i = 0; i < t2; i++) cout << "  Потік " << i << ": " << tt2[i] << " с\n";

    if (neg) {
        cout << "\nУВАГА: Виявлено цикл від'ємної ваги!\n";
        return;
    }

    if (mat.size() <= 15) {
        int mode = readInt("\nРежим виводу (1 - всі пари, 2 - одна пара): ", 1, 2);
        if (mode == 1) {
            printMatrix(d_seq, "Матриця мінімальних відстаней", false);
            printMatrix(n_seq, "Матриця найкоротших шляхів", true);
        } else {
            int n = mat.size();
            int u = readInt("Початкова вершина (1.." + to_string(n) + "): ", 1, n) - 1;
            int v = readInt("Кінцева вершина (1.." + to_string(n) + "): ", 1, n) - 1;
            if (d_seq[u][v] >= INF) {
                cout << "Шляху не існує.\n";
            } else {
                cout << "Відстань: " << d_seq[u][v] << " | Шлях: " << u + 1;
                int cur = u;
                while (cur != v) {
                    cur = n_seq[cur][v];
                    cout << " -> " << cur + 1;
                }
                cout << "\n";
            }
        }
    }
}

int main() {
    while (true) {
        cout << "\n=== ЛАБОРАТОРНА РОБОТА 3 (OpenMP) ===\n";
        cout << "1 - Завдання 1 (Сума поліномів, Варіант 10)\n";
        cout << "2 - Завдання 2 (Паралельний Флойд-Уоршелл)\n";
        cout << "0 - Вихід\n";
        int ch = readInt("Ваш вибір: ", 0, 2);
        if (ch == 0) break;
        if (ch == 1) runTask1();
        else runTask2();
    }
    return 0;
}
