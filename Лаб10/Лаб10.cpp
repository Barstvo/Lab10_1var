#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const int L = 3000, C = 20, MI = 100, MN = 100;

    cout << "Введите строку цен : ";
    char str[L], clstr[L];
    if (!cin.getline(str, L)) return 0;

    int clen = 0;
    for (int i = 0; str[i] != '\0' && clen < L - 1; ++i) {
        if (str[i] > 32) clstr[clen++] = str[i];
    }
    clstr[clen] = '\0';

    char names[MI][MN];
    int prices[MI];
    int item_count = 0;

    for (int p = 0; p < clen && item_count < MI; ) {
        while (p < clen && clstr[p] == ',') ++p;
        if (p >= clen) break;
        int end = p, c = -1;
        while (end < clen && clstr[end] != ',') {
            if (clstr[end] == ':' && c == -1) c = end;
            ++end;
        }
        if (c > p) {
            int nlen = c - p;
            if (nlen >= MN) nlen = MN - 1;
            for (int k = 0; k < nlen; ++k) names[item_count][k] = clstr[p + k];
            names[item_count][nlen] = '\0';

            int val = 0;
            for (int k = c + 1; k < end && clstr[k] >= '0' && clstr[k] <= '9'; ++k) {
                val = val * 10 + (clstr[k] - '0');
            }
            prices[item_count++] = val;
        }
        p = end + 1;
    }

    cout << "Введите заказы от столовых (" << C << " строк):\n";
    char r[L];
    int rl = 0;
    int mcost = -1;

    for (int i = 0; i < C && cin.getline(str, L); ++i) {
        int len = 0, p = -1;
        for (int j = 0; str[j] != '\0' && len < L - 1; ++j) {
            if (str[j] > 32) {
                if (str[j] == ')' && p == -1) p = len;
                clstr[len++] = str[j];
            }
        }
        clstr[len] = '\0';
        if (p <= 0) continue;

        int cost = 0;
        for (int p1 = p + 1; p1 < len; ) {
            while (p1 < len && clstr[p1] == ',') ++p1;
            if (p1 >= len) break;

            int end = p1, c = -1;
            while (end < len && clstr[end] != ',') {
                if (clstr[end] == ':' && c == -1) c = end;
                ++end;
            }

            if (c > p1) {
                int nlen = c - p1, kg = 0;
                for (int k = c + 1; k < end && clstr[k] >= '0' && clstr[k] <= '9'; ++k) {
                    kg = kg * 10 + (clstr[k] - '0');
                }

                for (int m = 0; m < item_count; ++m) {
                    int k = 0;
                    while (k < nlen && names[m][k] != '\0' &&
                        clstr[p1 + k] == names[m][k]) {
                        ++k;
                    }
                    if (k == nlen && names[m][k] == '\0') {
                        cost += kg * prices[m];
                        break;
                    }
                }
            }
            p1 = end + 1;
        }

        if (cost > mcost || cost == mcost) {
            if (cost > mcost) {
                mcost = cost;
                rl = 0;
            }
            else if (rl > 0 && rl < L - 1) {
                r[rl++] = ' ';
            }
            for (int k = 0; k < p && rl < L - 1; ++k) {
                r[rl++] = clstr[k];
            }
            r[rl] = '\0';
        }
    }

    cout << "Столовые с максимальной стоимостью заказа: " << r << "\n";
    return 0;
}