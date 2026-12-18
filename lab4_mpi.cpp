#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <string>
#include <limits>
#include <cmath>
#include <mpi.h>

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
    return ((((-0.0004 * x + 0.009) * x - 0.07) * x + 0.26) * x - 0.6) * x + 1.7;
}

void runTask1(int rank, int size) {
    int n = 0;
    if (rank == 0) {
        cout << "\n=== ЗАВДАННЯ 1: Обчислення полінома (Варіант 10, MPI) ===\n";
        cout << "Формула: C[i] = -0.0004 * A[i]^5 + 0.009 * A[i]^4 - 0.07 * A[i]^3 + 0.26 * A[i]^2 - 0.6 * A[i] + 1.7\n";
        cout << "Кількість процесів MPI: " << size << "\n\n";
        n = readInt("Введіть розмірність масиву A (від 10000 до 1000000): ", 10000, 1000000);
    }
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    vector<double> A, C_seq;
    double sum_seq = 0.0, time_seq = 0.0;

    if (rank == 0) {
        A.resize(n);
        C_seq.resize(n);
        mt19937 gen(42);
        uniform_real_distribution<double> dist(-10.0, 10.0);
        for (int i = 0; i < n; i++) A[i] = dist(gen);

        double ts = MPI_Wtime();
        for (int i = 0; i < n; i++) {
            C_seq[i] = calcPoly(A[i]);
            sum_seq += C_seq[i];
        }
        time_seq = (MPI_Wtime() - ts) * 1000.0;
    }

    vector<int> counts(size), displs(size);
    int base = n / size, rem = n % size, offset = 0;
    for (int i = 0; i < size; i++) {
        counts[i] = base + (i < rem ? 1 : 0);
        displs[i] = offset;
        offset += counts[i];
    }

    vector<double> local_A(counts[rank]);
    MPI_Barrier(MPI_COMM_WORLD);
    double tp_start = MPI_Wtime();

    MPI_Scatterv(A.data(), counts.data(), displs.data(), MPI_DOUBLE,
                 local_A.data(), counts[rank], MPI_DOUBLE, 0, MPI_COMM_WORLD);

    double local_sum = 0.0;
    for (int i = 0; i < counts[rank]; i++) {
        local_sum += calcPoly(local_A[i]);
    }

    double sum_par = 0.0;
    MPI_Reduce(&local_sum, &sum_par, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    double time_par = (MPI_Wtime() - tp_start) * 1000.0;

    if (rank == 0) {
        bool ok = fabs(sum_seq - sum_par) < 1e-6;

        cout << fixed << setprecision(4);
        cout << "\n--- Послідовна версія (1 процес) ---\n";
        cout << "  Сума: " << sum_seq << "\n";
        cout << "  Час виконання: " << time_seq << " мс\n";

        cout << "\n--- Паралельна версія (MPI, " << size << " проц.) ---\n";
        cout << "  Сума: " << sum_par << "\n";
        cout << "  Загальний час виконання: " << time_par << " мс\n";
        cout << "  Прискорення (Speedup):   " << setprecision(2) << (time_seq / time_par) << "x\n";

        cout << "\nПеревірка результатів: "
             << (ok ? "усі версії дали однаковий результат.\n" : "УВАГА! Є розбіжність результатів.\n");

        cout << "\nПриклад обчислених значень (перші 3 елементи):\n";
        for (int i = 0; i < 3; i++) {
            cout << "  i=" << i << ": A[i]=" << setprecision(3) << A[i]
                 << " -> C[i]=" << setprecision(4) << C_seq[i] << "\n";
        }
    }
}

vector<vector<int>> getTestMatrix(int choice) {
    if (choice == 1) {
        return {
            {0, 5, INF, 10},
            {INF, 0, 3, INF},
            {INF, INF, 0, 1},
            {INF, INF, INF, 0}
        };
    } else if (choice == 2) {
        return {
            {0, INF, 3, INF, INF, INF, 2},
            {INF, 0, INF, 4, INF, INF, INF},
            {INF, INF, 0, 6, 1, INF, INF},
            {INF, 2, INF, 0, INF, 3, INF},
            {INF, INF, INF, 5, 0, 2, INF},
            {INF, 1, INF, INF, INF, 0, INF},
            {INF, INF, INF, 7, 4, INF, 0}
        };
    } else {
        // Граф із циклом від'ємної ваги
        return {
            {0, 1, INF},
            {INF, 0, -3},
            {1, INF, 0}
        };
    }
}

void runTask2(int rank, int size) {
    int mode = 0, n = 0;
    vector<int> flatDist, flatNext;

    if (rank == 0) {
        cout << "\n=== ЗАВДАННЯ 2: Паралельний Флойд-Уоршелл (MPI) ===\n";
        cout << "1 - Тест 1 (4x4)\n";
        cout << "2 - Тест 2 (7x7)\n";
        cout << "3 - Тест 3 (з циклом від'ємної ваги)\n";
        cout << "4 - Випадковий граф (для заміру прискорення)\n";
        mode = readInt("Оберіть тест: ", 1, 4);

        if (mode <= 3) {
            auto mat = getTestMatrix(mode);
            n = (int)mat.size();
            flatDist.resize(n * n);
            flatNext.resize(n * n);
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    flatDist[i * n + j] = mat[i][j];
                    flatNext[i * n + j] = (mat[i][j] < INF && i != j) ? (j + 1) : 0;
                }
            }
        } else {
            n = readInt("Введіть кількість вершин (50..500): ", 50, 500);
            flatDist.resize(n * n);
            flatNext.resize(n * n);
            mt19937 gen(42);
            uniform_int_distribution<int> wDist(1, 50);
            uniform_int_distribution<int> eDist(0, 3);
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (i == j) {
                        flatDist[i * n + j] = 0;
                        flatNext[i * n + j] = 0;
                    } else if (eDist(gen) != 0) {
                        flatDist[i * n + j] = wDist(gen);
                        flatNext[i * n + j] = j + 1;
                    } else {
                        flatDist[i * n + j] = INF;
                        flatNext[i * n + j] = 0;
                    }
                }
            }
        }
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    vector<int> seqDist;
    double time_seq = 0.0;
    if (rank == 0) {
        seqDist = flatDist;
        double ts = MPI_Wtime();
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                int dik = seqDist[i * n + k];
                if (dik == INF) continue;
                for (int j = 0; j < n; j++) {
                    int dkj = seqDist[k * n + j];
                    if (dkj < INF && dik + dkj < seqDist[i * n + j]) {
                        seqDist[i * n + j] = dik + dkj;
                    }
                }
            }
        }
        time_seq = (MPI_Wtime() - ts) * 1000.0;
    }

    // Розподіл рядків між процесами
    vector<int> rowCounts(size), rowStarts(size), sendCounts(size), displs(size);
    int base = n / size, rem = n % size, rOff = 0;
    for (int p = 0; p < size; p++) {
        rowCounts[p] = base + (p < rem ? 1 : 0);
        rowStarts[p] = rOff;
        sendCounts[p] = rowCounts[p] * n;
        displs[p] = rOff * n;
        rOff += rowCounts[p];
    }

    int localRows = rowCounts[rank];
    vector<int> localDist(localRows * n), localNext(localRows * n);
    vector<int> rowK(n);

    MPI_Barrier(MPI_COMM_WORLD);
    double tp_start = MPI_Wtime();

    MPI_Scatterv(flatDist.data(), sendCounts.data(), displs.data(), MPI_INT,
                 localDist.data(), localRows * n, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatterv(flatNext.data(), sendCounts.data(), displs.data(), MPI_INT,
                 localNext.data(), localRows * n, MPI_INT, 0, MPI_COMM_WORLD);

    for (int k = 0; k < n; k++) {
        int owner = 0;
        for (int p = 0; p < size; p++) {
            if (k >= rowStarts[p] && k < rowStarts[p] + rowCounts[p]) {
                owner = p;
                break;
            }
        }
        if (rank == owner) {
            int localK = k - rowStarts[rank];
            for (int j = 0; j < n; j++) rowK[j] = localDist[localK * n + j];
        }
        MPI_Bcast(rowK.data(), n, MPI_INT, owner, MPI_COMM_WORLD);

        for (int i = 0; i < localRows; i++) {
            int dik = localDist[i * n + k];
            if (dik == INF) continue;
            for (int j = 0; j < n; j++) {
                int dkj = rowK[j];
                if (dkj < INF && dik + dkj < localDist[i * n + j]) {
                    localDist[i * n + j] = dik + dkj;
                    localNext[i * n + j] = localNext[i * n + k];
                }
            }
        }
    }

    MPI_Gatherv(localDist.data(), localRows * n, MPI_INT,
                flatDist.data(), sendCounts.data(), displs.data(), MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Gatherv(localNext.data(), localRows * n, MPI_INT,
                flatNext.data(), sendCounts.data(), displs.data(), MPI_INT, 0, MPI_COMM_WORLD);

    double time_par = (MPI_Wtime() - tp_start) * 1000.0;

    if (rank == 0) {
        bool negCycle = false;
        for (int i = 0; i < n; i++) {
            if (flatDist[i * n + i] < 0) {
                negCycle = true;
                break;
            }
        }

        if (negCycle) {
            cout << "\nУВАГА: Виявлено цикл від'ємної ваги! Найкоротші шляхи не існують.\n";
            return;
        }

        cout << fixed << setprecision(4);
        cout << "\n--- Послідовна версія (1 процес) ---\n";
        cout << "  Час виконання: " << time_seq << " мс\n";
        cout << "\n--- Паралельна версія (MPI, " << size << " проц.) ---\n";
        cout << "  Загальний час виконання: " << time_par << " мс\n";
        cout << "  Прискорення (Speedup):   " << setprecision(2) << (time_seq / time_par) << "x\n";

        if (n <= 15) {
            cout << "\nМатриця мінімальних відстаней:\n";
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (flatDist[i * n + j] >= INF / 2) cout << setw(5) << "INF";
                    else cout << setw(5) << flatDist[i * n + j];
                }
                cout << "\n";
            }

            cout << "\nМатриця найкоротших шляхів (next):\n";
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (flatNext[i * n + j] == 0) cout << setw(5) << "-";
                    else cout << setw(5) << flatNext[i * n + j];
                }
                cout << "\n";
            }
        }
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        SetConsoleOutputCP(65001);
        SetConsoleCP(65001);
    }

    while (true) {
        int ch = 0;
        if (rank == 0) {
            cout << "\n=== ЛАБОРАТОРНА РОБОТА 4 (MPI, процесів: " << size << ") ===\n";
            cout << "1 - Завдання 1 (Сума поліномів, Варіант 10)\n";
            cout << "2 - Завдання 2 (Паралельний Флойд-Уоршелл)\n";
            cout << "0 - Вихід\n";
            ch = readInt("Ваш вибір: ", 0, 2);
        }
        MPI_Bcast(&ch, 1, MPI_INT, 0, MPI_COMM_WORLD);
        if (ch == 0) break;
        if (ch == 1) runTask1(rank, size);
        else runTask2(rank, size);
    }

    MPI_Finalize();
    return 0;
}