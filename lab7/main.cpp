#include <iostream>
using namespace std;

double x[15000], y[15000];
int n;
int rope[15000];
int m = 0;

double side(int a, int b, int c) {
    return (x[b] - x[a]) * (y[c] - y[a]) - (y[b] - y[a]) * (x[c] - x[a]);
}

double dist(int a, int b) {
    return (x[b] - x[a]) * (x[b] - x[a]) + (y[b] - y[a]) * (y[b] - y[a]);
}

void makeRope() {
    int start = 0;
    for (int i = 1; i < n; i++)
        if (x[i] < x[start] || (x[i] == x[start] && y[i] < y[start]))
            start = i;

    int cur = start;
    do {
        rope[m++] = cur;
        int next = 0;
        for (int i = 1; i < n; i++) {
            double s = side(cur, next, i);
            if (s < 0 || (s == 0 && dist(cur, i) > dist(cur, next)))
                next = i;
        }
        cur = next;
    } while (x[cur] != x[start] || y[cur] != y[start]);
}


double farthest(double px, double py) {
    double best = 0;
    for (int k = 0; k < m; k++) {
        double dx = x[rope[k]] - px;
        double dy = y[rope[k]] - py;
        if (dx * dx + dy * dy > best)
            best = dx * dx + dy * dy;
    }
    return best;
}


double bestY(double px, double low, double high) {
    for (int step = 0; step < 90; step++) {
        double a = low + (high - low) / 3;
        double b = high - (high - low) / 3;
        if (farthest(px, a) < farthest(px, b))
            high = b;
        else
            low = a;
    }
    return low;
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> x[i] >> y[i];

    makeRope();

    double left = x[0], right = x[0], down = y[0], up = y[0];
    for (int i = 1; i < n; i++) {
        if (x[i] < left)  left = x[i];
        if (x[i] > right) right = x[i];
        if (y[i] < down)  down = y[i];
        if (y[i] > up)    up = y[i];
    }

    for (int step = 0; step < 90; step++) {
        double a = left + (right - left) / 3;
        double b = right - (right - left) / 3;
        if (farthest(a, bestY(a, down, up)) < farthest(b, bestY(b, down, up)))
            right = b;
        else
            left = a;
    }

    cout << fixed;
    cout.precision(3);
    cout << left << " " << bestY(left, down, up) << endl;
    return 0;
}