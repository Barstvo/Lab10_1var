#include <iostream>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const int l = 3000;
    const int ord_count = 4;

    cout << "Введите строку цен : ";
    char str[l], str1[l];
    if (!cin.getline(str, l)) return 0;
    int i1 = 0;
    for (int i = 0; str[i] != '\0' && i1 < l - 1; ++i) {
        char a = str[i];
        if (a != ' ' && a != '\t' && a != '\r') {
            str1[i1++] = a;
        }
    }
    str1[i1] = '\0';

    cout << "Введите заказы от столовых (" << ord_count << " строк):\n";
    char ord[l];
    int ordi = 0;
    int mcost = -1;
    for (int i = 0; i < ord_count; ++i) {
        char ordch[l], ordch1[l];
        if (!cin.getline(ordch, l)) break;

        int ch_l = 0, ckob = -1;
        for (int j = 0; ordch[j] != '\0' && ch_l < l - 1; ++j) {
            char a = ordch[j];
            if (a != ' ' && a != '\t' && a != '\r') {
                if (a == ')' && ckob == -1) ckob = ch_l;
                ordch1[ch_l++] = a;
            }
        }
        ordch1[ch_l] = '\0';

        int result = 0, post = 0;
        if (ckob != -1) {
            post = ckob + 1;
        }

        while (post < ch_l) {
            while (post < ch_l && ordch1[post] == ',') ++post;
            if (post >= ch_l) break;

            int enditem = post, dv = -1;
            while (enditem < ch_l && ordch1[enditem] != ',') {
                if (ordch1[enditem] == ':' && dv == -1) dv = enditem;
                ++enditem;
            }

            if (dv != -1 && dv > post) {
                int namel = dv - post;
                int kg = 0;
                for (int k = dv + 1; k < enditem && ordch1[k] >= '0' && ordch1[k] <= '9'; ++k) {
                    kg = kg * 10 + (ordch1[k] - '0');
                }

                int iname = 0;
                while (iname < i1) {
                    while (iname < i1 && str1[iname] == ',') ++iname;
                    if (iname >= i1) break;

                    int dvname = iname, pcol = -1;
                    while (dvname < i1 && str1[dvname] != ',') {
                        if (str1[dvname] == ':' && pcol == -1) pcol = dvname;
                        ++dvname;
                    }

                    if (pcol != -1 && (pcol - iname) == namel) {
                        bool same = true;
                        int k = 0;
                        while (k < namel && same) {
                            if (ordch1[post + k] != str1[iname + k]) same = false;
                            ++k;
                        }
                        if (same) {
                            int price = 0;
                            for (int m = pcol + 1; m < dvname && str1[m] >= '0' && str1[m] <= '9'; ++m) {
                                price = price * 10 + (str1[m] - '0');
                            }
                            result += kg * price;
                            break;
                        }
                    }
                    iname = dvname + 1;
                }
            }
            post = enditem + 1;
        }

        if (ckob > 0 && (result > mcost || result == mcost)) {
            if (result > mcost) {
                mcost = result;
                ordi = 0;
            }
            else if (ordi > 0 && ordi < l - 1) {
                ord[ordi++] = ' ';
            }
            for (int k = 0; k < ckob && ordi < l - 1; ++k) {
                ord[ordi++] = ordch1[k];
            }
            ord[ordi] = '\0';
        }
    }

    cout << "Столовые с максимальной стоимостью заказа: " << ord << "\n";
    return 0;
}