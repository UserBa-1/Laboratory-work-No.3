#include <windows.h>
#include <omp.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <vector>
#include <random>
#include <cmath>

using namespace std;

const long long INF = 1000000000000000LL;   
typedef vector<vector<long long>> Matrix;
typedef vector<vector<int>> IntMatrix;

int readInt(string text, int minVal, int maxVal)
{
    while (true) {
        cout << text;
        string line;
        if (!getline(cin, line)) exit(0);
        stringstream ss(line);
        long long value;
        string rest;
        if (ss >> value && !(ss >> rest) && value >= minVal && value <= maxVal)
            return (int)value;
        cout << "  Помилка! Введіть ціле число від " << minVal << " до " << maxVal << ".\n";
    }
}

bool readRow(string line, int n, vector<long long>& row)
{
    stringstream ss(line);
    string word;
    row.clear();
    while (ss >> word) {
        if (word == "INF" || word == "inf" || word == "Inf" || word == "-") {
            row.push_back(INF);
            continue;
        }
        try {
            size_t pos = 0;
            long long v = stoll(word, &pos);
            if (pos != word.size() || llabs(v) > 1000000000LL) return false;
            row.push_back(v);
        }
        catch (...) {
            return false;
        }
    }
    return (int)row.size() == n;
}

double poly(double a, double b)
{
    return 0.5 * a * a - 0.25 * a * a * b + 0.1 * a * b - 0.05 * b + 0.8 * a - 0.6 * b + 0.2;
}

double polySeq(vector<double>& A, vector<double>& B, vector<double>& C)
{
    int n = (int)A.size();
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        C[i] = poly(A[i], B[i]);
        sum += C[i];
    }
    return sum;
}

double polyPar(vector<double>& A, vector<double>& B, vector<double>& C, int threads)
{
    int n = (int)A.size();
    double sum = 0.0;
#pragma omp parallel for num_threads(threads) reduction(+:sum) schedule(static)
    for (int i = 0; i < n; i++) {
        C[i] = poly(A[i], B[i]);
        sum += C[i];
    }
    return sum;
}

void task1()
{
    cout << "\n===== ЗАВДАННЯ 1: Сума поліномів (Варіант 7) =====\n";
    cout << "C[i] = 0.5*A[i]^2 - 0.25*A[i]^2*B[i] + 0.1*A[i]*B[i] - 0.05*B[i] + 0.8*A[i] - 0.6*B[i] + 0.2\n";
    cout << "Кількість логічних процесорів: " << omp_get_num_procs() << "\n\n";

    int n = readInt("Введіть розмірність N (10000 - 1000000): ", 10000, 1000000);
    int reps = readInt("Кількість повторів для заміру часу (1 - 1000): ", 1, 1000);
    int t1 = readInt("Кількість потоків, варіант 1 (1 - 64): ", 1, 64);
    int t2 = readInt("Кількість потоків, варіант 2 (1 - 64): ", 1, 64);

    vector<double> A(n), B(n), Cs(n), Cp1(n), Cp2(n);
    mt19937 gen(12345);
    uniform_real_distribution<double> dist(-10.0, 10.0);
    for (int i = 0; i < n; i++) {
        A[i] = dist(gen);
        B[i] = dist(gen);
    }

    double sumS = 0, sumP1 = 0, sumP2 = 0;

    double start = omp_get_wtime();
    for (int r = 0; r < reps; r++) sumS = polySeq(A, B, Cs);
    double timeS = omp_get_wtime() - start;

    start = omp_get_wtime();
    for (int r = 0; r < reps; r++) sumP1 = polyPar(A, B, Cp1, t1);
    double timeP1 = omp_get_wtime() - start;

    start = omp_get_wtime();
    for (int r = 0; r < reps; r++) sumP2 = polyPar(A, B, Cp2, t2);
    double timeP2 = omp_get_wtime() - start;

    double maxDiff = 0;
    for (int i = 0; i < n; i++) {
        double d1 = fabs(Cs[i] - Cp1[i]);
        double d2 = fabs(Cs[i] - Cp2[i]);
        if (d1 > maxDiff) maxDiff = d1;
        if (d2 > maxDiff) maxDiff = d2;
    }

    cout << fixed << setprecision(6);
    cout << "\nПерші 5 елементів:\n";
    for (int i = 0; i < 5; i++)
        cout << "  A[" << i << "]=" << setw(10) << A[i] << "  B[" << i << "]=" << setw(10) << B[i]
        << "  C[" << i << "]=" << setw(12) << Cs[i] << "\n";

    cout << "\n------------------- РЕЗУЛЬТАТИ -------------------\n";
    cout << "Версія                 | Час (с)     | Прискорення | Сума C\n";
    cout << "Послідовна             | " << setw(11) << timeS << " | " << setw(11) << 1.0 << " | " << sumS << "\n";
    cout << "Паралельна (" << setw(2) << t1 << " потоків) | " << setw(11) << timeP1 << " | "
        << setw(11) << timeS / timeP1 << " | " << sumP1 << "\n";
    cout << "Паралельна (" << setw(2) << t2 << " потоків) | " << setw(11) << timeP2 << " | "
        << setw(11) << timeS / timeP2 << " | " << sumP2 << "\n";
    cout << "Максимальна розбіжність результатів: " << scientific << maxDiff << fixed << "\n";
}

Matrix variant7Matrix()
{
    const long long I = INF;
    Matrix m = {
        { 0, I, I, I, I, I, I },
        { I, 0, 5, I, I, I, I },
        { 2, I, 0, I, I, -2, 6 },
        { 7, 8, I, 0, I, I, I },
        { I, 10, I, I, 0, I, 9 },
        { 12, I, 13, I, I, 0, I },
        { -5, 15, I, -6, I, I, 0 }
    };
    return m;
}

void initNext(Matrix& d, IntMatrix& next)
{
    int n = (int)d.size();
    next.assign(n, vector<int>(n, -1));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (d[i][j] < INF) {
                if (i == j) next[i][j] = i;
                else next[i][j] = j;
            }
}

void floydSeq(Matrix& d, IntMatrix& next)
{
    int n = (int)d.size();
    initNext(d, next);
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++) {
            if (d[i][k] >= INF) continue;
            for (int j = 0; j < n; j++)
                if (d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                    next[i][j] = next[i][k];
                }
        }
}

void floydPar(Matrix& d, IntMatrix& next, int threads, vector<double>& threadTime)
{
    int n = (int)d.size();
    initNext(d, next);
    threadTime.assign(threads, 0.0);
#pragma omp parallel num_threads(threads)
    {
        int id = omp_get_thread_num();
        double t0 = omp_get_wtime();
        for (int k = 0; k < n; k++) {

#pragma omp for schedule(static)
            for (int i = 0; i < n; i++) {
                long long dik = d[i][k];
                if (dik >= INF) continue;
                for (int j = 0; j < n; j++)
                    if (d[k][j] < INF && dik + d[k][j] < d[i][j]) {
                        d[i][j] = dik + d[k][j];
                        next[i][j] = next[i][k];
                    }
            }
        }
        threadTime[id] = omp_get_wtime() - t0;
    }
}

bool negativeCycle(Matrix& d)
{
    for (int i = 0; i < (int)d.size(); i++)
        if (d[i][i] < 0) return true;
    return false;
}

string getPath(IntMatrix& next, int u, int v)
{
    if (next[u][v] == -1) return "шляху не існує";
    string s = to_string(u + 1);
    while (u != v) {
        u = next[u][v];
        s += " -> " + to_string(u + 1);
    }
    return s;
}

void printMatrix(Matrix& m, string title)
{
    int n = (int)m.size();
    cout << "\n" << title << ":\n     ";
    for (int j = 0; j < n; j++) cout << setw(6) << j + 1;
    cout << "\n";
    for (int i = 0; i < n; i++) {
        cout << setw(4) << i + 1 << " ";
        for (int j = 0; j < n; j++) {
            if (m[i][j] >= INF) cout << setw(6) << "INF";
            else cout << setw(6) << m[i][j];
        }
        cout << "\n";
    }
}

void printPaths(IntMatrix& next)
{
    int n = (int)next.size();
    cout << "\nМатриця найкоротших шляхів:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j) cout << "  " << i + 1 << " -> " << j + 1 << ": " << getPath(next, i, j) << "\n";
}

Matrix inputMatrix()
{
    int n = readInt("Кількість вершин (2 - 20): ", 2, 20);
    Matrix m(n);
    cout << "Вводьте рядки по " << n << " чисел через пробіл (INF - немає ребра):\n";
    for (int i = 0; i < n; i++) {
        while (true) {
            cout << "  Рядок " << i + 1 << ": ";
            string line;
            if (!getline(cin, line)) exit(0);
            if (readRow(line, n, m[i]) && m[i][i] == 0) break;
            cout << "  Помилка! Потрібно " << n << " цілих чисел (або INF), на діагоналі - 0.\n";
        }
    }
    return m;
}
Matrix randomMatrix(int n)
{
    mt19937 gen(777);
    uniform_int_distribution<int> w(1, 100), p(0, 99);
    Matrix m(n, vector<long long>(n, INF));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (i == j) m[i][j] = 0;
            else if (p(gen) < 30) m[i][j] = w(gen);   
        }
    return m;
}

void task2()
{
    cout << "\n===== ЗАВДАННЯ 2: Алгоритм Флойда-Уоршелла (OpenMP) =====\n";
    cout << "1 - Матриця Варіанту 7 (Тест 7 з Додатку 2)\n";
    cout << "2 - Ввести матрицю вручну\n";
    cout << "3 - Згенерувати випадковий граф (для замірів часу)\n";
    int src = readInt("Ваш вибір: ", 1, 3);

    Matrix graph;
    if (src == 1) graph = variant7Matrix();
    else if (src == 2) graph = inputMatrix();
    else graph = randomMatrix(readInt("Кількість вершин (10 - 3000): ", 10, 3000));
    int n = (int)graph.size();
    bool showMatrix = n <= 20;
    if (showMatrix) printMatrix(graph, "Вхідна матриця відстаней");

    int t1 = readInt("Кількість потоків, варіант 1 (1 - 64): ", 1, 64);
    int t2 = readInt("Кількість потоків, варіант 2 (1 - 64): ", 1, 64);

    Matrix dS = graph;
    IntMatrix nS;
    double start = omp_get_wtime();
    floydSeq(dS, nS);
    double timeS = omp_get_wtime() - start;

    Matrix d1 = graph, d2 = graph;
    IntMatrix n1, n2;
    vector<double> tt1, tt2;
    start = omp_get_wtime();
    floydPar(d1, n1, t1, tt1);
    double timeP1 = omp_get_wtime() - start;
    start = omp_get_wtime();
    floydPar(d2, n2, t2, tt2);
    double timeP2 = omp_get_wtime() - start;

    if (negativeCycle(dS)) {
        cout << "\nУВАГА: граф містить цикл від'ємної ваги! Найкоротші шляхи не визначені.\n";
        return;
    }
    if (dS != d1 || dS != d2)
        cout << "\nУВАГА: результати послідовної та паралельної версій різняться!\n";

    cout << "\n1 - Найкоротші шляхи для всіх пар вершин\n";
    cout << "2 - Найкоротший шлях для заданої пари вершин\n";
    int mode = readInt("Ваш вибір: ", 1, 2);
    if (mode == 1) {
        if (showMatrix) {
            printMatrix(dS, "Матриця мінімальних відстаней");
            printPaths(nS);
        }
        else cout << "(Граф завеликий для виводу матриць, наведено лише час виконання)\n";
    }
    else {
        int u = readInt("Початкова вершина (1 - " + to_string(n) + "): ", 1, n) - 1;
        int v = readInt("Кінцева вершина (1 - " + to_string(n) + "): ", 1, n) - 1;
        if (dS[u][v] >= INF) cout << "Шляху з " << u + 1 << " до " << v + 1 << " не існує.\n";
        else cout << "Мінімальна відстань: " << dS[u][v] << "\nШлях: " << getPath(nS, u, v) << "\n";
    }

    cout << fixed << setprecision(6);
    cout << "\n------------------- ЧАС ВИКОНАННЯ -------------------\n";
    cout << "Послідовна версія (основний потік): " << timeS << " с\n";
    cout << "\nПаралельна версія, " << t1 << " потоків:\n";
    for (int i = 0; i < t1; i++) cout << "  Потік " << i << ": " << tt1[i] << " с\n";
    cout << "  Загальний час: " << timeP1 << " с, прискорення: " << timeS / timeP1 << "\n";
    cout << "\nПаралельна версія, " << t2 << " потоків:\n";
    for (int i = 0; i < t2; i++) cout << "  Потік " << i << ": " << tt2[i] << " с\n";
    cout << "  Загальний час: " << timeP2 << " с, прискорення: " << timeS / timeP2 << "\n";
}

int main()
{
    SetConsoleOutputCP(65001);   // UTF-8, щоб працювали українські літери
    SetConsoleCP(65001);

    while (true) {
        cout << "\n===== ЛАБОРАТОРНА РОБОТА №3: Застосування OpenMP =====\n";
        cout << "1 - Завдання 1 (сума поліномів, Варіант 7)\n";
        cout << "2 - Завдання 2 (алгоритм Флойда-Уоршелла, Варіант 7)\n";
        cout << "0 - Вихід\n";
        int choice = readInt("Ваш вибір: ", 0, 2);
        if (choice == 0) break;
        if (choice == 1) task1();
        else task2();
        cout << "\nНатисніть Enter, щоб повернутися до меню...";
        string temp;
        getline(cin, temp);
    }
    cout << "До побачення!\n";
    return 0;
}
