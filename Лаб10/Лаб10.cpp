#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const int l = 3000, ord_count = 20, max_items = 100, max_name = 100;

    cout << "Введите строку цен : ";
    char str[l], clstr[l];
    if (!cin.getline(str, l)) return 0;

    int clen = 0;
    for (int i = 0; str[i] != '\0' && clen < l - 1; ++i) {
        if (str[i] > 32) clstr[clen++] = str[i];
    }
    clstr[clen] = '\0';

    char names[max_items][max_name];
    int prices[max_items];
    int item_count = 0;

    for (int p = 0; p < clen && item_count < max_items; ) {
        while (p < clen && clstr[p] == ',') ++p;
        if (p >= clen) break;
        int end = p, c = -1;
        while (end < clen && clstr[end] != ',') {
            if (clstr[end] == ':' && c == -1) c = end;
            ++end;
        }
        if (c > p) {
            int nlen = c - p;
            if (nlen >= max_name) nlen = max_name - 1;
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

    cout << "Введите заказы от столовых (" << ord_count << " строк):\n";
    char r[l];
    int rl = 0;
    int mcost = -1;

    for (int i = 0; i < ord_count && cin.getline(str, l); ++i) {
        int len = 0, paren = -1;
        for (int j = 0; str[j] != '\0' && len < l - 1; ++j) {
            if (str[j] > 32) {
                if (str[j] == ')' && paren == -1) paren = len;
                clstr[len++] = str[j];
            }
        }
        clstr[len] = '\0';
        if (paren <= 0) continue;

        int cost = 0;
        for (int p = paren + 1; p < len; ) {
            while (p < len && clstr[p] == ',') ++p;
            if (p >= len) break;

            int end = p, c = -1;
            while (end < len && clstr[end] != ',') {
                if (clstr[end] == ':' && c == -1) c = end;
                ++end;
            }

            if (c > p) {
                int nlen = c - p, kg = 0;
                for (int k = c + 1; k < end && clstr[k] >= '0' && clstr[k] <= '9'; ++k) {
                    kg = kg * 10 + (clstr[k] - '0');
                }

                for (int m = 0; m < item_count; ++m) {
                    int k = 0;
                    while (k < nlen && names[m][k] != '\0' &&
                        clstr[p + k] == names[m][k]) {
                        ++k;
                    }
                    if (k == nlen && names[m][k] == '\0') {
                        cost += kg * prices[m];
                        break;
                    }
                }
            }
            p = end + 1;
        }

        if (cost > mcost || cost == mcost) {
            if (cost > mcost) {
                mcost = cost;
                rl = 0;
            }
            else if (rl > 0 && rl < l - 1) {
                r[rl++] = ' ';
            }
            for (int k = 0; k < paren && rl < l - 1; ++k) {
                r[rl++] = clstr[k];
            }
            r[rl] = '\0';
        }
    }

    cout << "Столовые с максимальной стоимостью заказа: " << r << "\n";
    return 0;
}