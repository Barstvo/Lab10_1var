#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const int N = 5;
    const int ML = 1024;

    cout << "Введите строку цен : ";
    char line[ML], str[ML];
    cin.getline(line, ML);

    int strl = 0;
    for (int i = 0; line[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)line[i];
        if (c > 32 && strl < ML - 1)
            str[strl++] = line[i];
    }
    str[strl] = '\0';

    char maxid[ML] = "";
    int maxc = 0;

    cout << "Введите " << N << " заказов от столовых:\n";
    for (int i = 0; i < N && cin.getline(line, ML); ++i) {
        char ord[ML];
        int ordl = 0;
        for (int j = 0; line[j] != '\0'; ++j) {
            unsigned char c = (unsigned char)line[j];
            if (c > 32 && ordl < ML - 1)
                ord[ordl++] = line[j];
        }
        ord[ordl] = '\0';

        int sk = -1;
        for (int j = 0; ord[j] != '\0'; ++j) {
            if (ord[j] == ')') {
                sk = j;
                break;
            }
        }
        if (sk <= 0) 
            continue;

        char id[ML];
        int idl = sk;
        if (idl >= ML - 1)
            idl = ML - 1;
        for (int j = 0; j < idl; ++j)
            id[j] = ord[j];
        id[idl] = '\0';

        int c = 0, k = 0;
        for (int j = sk + 1; j < ordl; j = k + 1) {
            k = ordl;
            for (int m = j; m < ordl; ++m) {
                if (ord[m] == ',') {
                    k = m;
                    break;
                }
            }

            int dv = -1;
            for (int m = j; m < k; ++m) {
                if (ord[m] == ':') {
                    dv = m;
                    break;
                }
            }
            if (dv > j && dv < k) {
                char name[ML];
                int nlen = dv - j;
                if (nlen >= ML) nlen = ML - 1;
                for (int m = 0; m < nlen; ++m)
                    name[m] = ord[j + m];
                name[nlen] = '\0';

                int kg = 0;
                for (int m = dv + 1; m < k; ++m) {
                    if (ord[m] >= '0' && ord[m] <= '9')
                        kg = kg * 10 + (ord[m] - '0');
                    else
                        break;
                }

                int j1 = -1;
                for (int m = 0; m + nlen < strl; ++m) {
                    if (str[m + nlen] == ':') {
                        bool same = true;
                        for (int n = 0; n < nlen; ++n) {
                            if (str[m + n] != name[n]) {
                                same = false;
                                break;
                            }
                        }
                        if (same) {
                            j1 = m;
                            break;
                        }
                    }
                }

                if (j1 != -1) {
                    int dv1 = j1 + nlen + 1;
                    int k1 = strl;
                    for (int n = dv1; n < strl; ++n) {
                        if (str[n] == ',') {
                            k1 = n;
                            break;
                        }
                    }

                    int pr = 0;
                    for (int n = dv1; n < k1; ++n) {
                        if (str[n] >= '0' && str[n] <= '9')
                            pr = pr * 10 + (str[n] - '0');
                        else
                            break;
                    }
                    c += kg * pr;
                }
            }
        }

        if (c > maxc) {
            maxc = c;
            int j = 0;
            while (id[j] != '\0' && j < ML - 1) {
                maxid[j] = id[j];
                ++j;
            }
            maxid[j] = '\0';
        }
        else if (c == maxc) {
            int k = 0;
            while (maxid[k] != '\0' && k < ML - 1) {
                ++k;
            }
            if (k > 0 && k < ML - 1)
                maxid[k++] = ' ';
            int j = 0;
            while (id[j] != '\0' && k < ML - 1)
                maxid[k++] = id[j++];
            maxid[k] = '\0';
        }
    }

    cout << "Столовые с максимальной стоимостью заказа: " << maxid << "\n";
    return 0;
}