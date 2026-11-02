#include <iostream>
using namespace std;

const int MAXN = 15000;

int d[MAXN], dur[MAXN];   // строк і тривалість кожної задачі
int heapArr[MAXN];        // максимальна купа тривалостей
int heapSize = 0;

void heapPush(int v) {
    int i = heapSize++;
    heapArr[i] = v;
    while (i > 0 && heapArr[(i - 1) / 2] < heapArr[i]) {
        int p = (i - 1) / 2;
        int tmp = heapArr[p]; heapArr[p] = heapArr[i]; heapArr[i] = tmp;
        i = p;
    }
}

int heapPopMax() {
    int top = heapArr[0];
    heapArr[0] = heapArr[--heapSize];
    int i = 0;
    while (true) {
        int l = 2 * i + 1, r = 2 * i + 2, big = i;
        if (l < heapSize && heapArr[l] > heapArr[big]) big = l;
        if (r < heapSize && heapArr[r] > heapArr[big]) big = r;
        if (big == i) break;
        int tmp = heapArr[big]; heapArr[big] = heapArr[i]; heapArr[i] = tmp;
        i = big;
    }
    return top;
}

int main() {
    int n, stop;
    cin >> n >> stop;

    // читаємо пари (x, t) і одразу рахуємо строк d = stop - x
    int m = 0;
    for (int i = 0; i < n; i++) {
        int x, t;
        cin >> x >> t;
        int deadline = stop - x;
        if (deadline >= t) {      // задача має влізти хоча б сама
            d[m] = deadline;
            dur[m] = t;
            m++;
        }
    }

    // сортування вставками за строком d (за зростанням)
    for (int i = 1; i < m; i++) {
        int kd = d[i], kt = dur[i];
        int j = i - 1;
        while (j >= 0 && d[j] > kd) {
            d[j + 1] = d[j];
            dur[j + 1] = dur[j];
            j--;
        }
        d[j + 1] = kd;
        dur[j + 1] = kt;
    }

    long long total = 0;
    for (int i = 0; i < m; i++) {
        heapPush(dur[i]);
        total += dur[i];
        if (total > d[i]) {
            total -= heapPopMax();
        }
    }

    cout << heapSize << endl;
    return 0;
}