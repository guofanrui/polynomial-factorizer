#include <bits/stdc++.h>

using namespace std;

const double bijiao = 1e-9;

struct Poly {
    double coefficient[20] = {};
    int deg = -1;
};

void remove_zero(Poly &f) {
    while (f.deg >= 0 && fabs(f.coefficient[f.deg]) < bijiao)
        f.deg--;
}

void poly_print(Poly g) {
    if (g.deg < 0) {
        cout << "0\n";
    } else {
        bool flag = 0;
        for (int i = g.deg; i >= 0; i--) {
            if (fabs(g.coefficient[i]) < bijiao)
                continue;
            if (flag) {
                if (g.coefficient[i] > 0)
                    cout << " + ";
            }
            if (g.coefficient[i] < 0)
                cout << " - ";

            flag = 1;
            double cur_coef = fabs(g.coefficient[i]);
            if (cur_coef - 1 > bijiao || i == 0)
                cout << cur_coef;
            if (i >= 1)
                cout << "x";
            if (i >= 2)
                cout << "^" << i;
        }
    }
}

void poly_normalize(Poly &f) {
    if (f.deg < 0)
        return;
    double first_coef = f.coefficient[f.deg];
    for (int i = 0; i <= f.deg; i++)
        f.coefficient[i] /= first_coef;
}

Poly poly_gcd(Poly f, Poly g) {
    remove_zero(f);
    remove_zero(g);

    while (g.deg >= 0) {
        for (int i = f.deg; i >= g.deg; i--) {
            double q = f.coefficient[i] / g.coefficient[g.deg];
            for (int j = 0; j <= g.deg; j++)
                f.coefficient[i - j] -= q * g.coefficient[g.deg - j];
        }
        remove_zero(f);

        Poly r = f;
        f = g;
        g = r;
    }

    remove_zero(f);
    poly_normalize(f);
    return f;
}

Poly poly_division(Poly f, Poly g) {
    remove_zero(f);
    remove_zero(g);
    Poly ans;

    if (f.deg < g.deg) {
        return ans;
    }

    if (g.deg == -1)
        return ans;

    ans.deg = f.deg - g.deg;
    for (int i = f.deg; i >= g.deg; i--) {
        if (fabs(f.coefficient[i]) < bijiao) {
            ans.coefficient[i - g.deg] = 0;
            continue;
        }
        ans.coefficient[i - g.deg] = f.coefficient[i] / g.coefficient[g.deg];
        for (int j = 0; j <= g.deg; j++)
            f.coefficient[i - j] -= ans.coefficient[i - g.deg] * g.coefficient[g.deg - j];
    }

    return ans;
}

vector<pair<Poly, int>> all;

void yun_decomposition(Poly g, Poly w, int i) {

    if (w.deg <= 0)
        return;

    Poly y = poly_gcd(g, w);
    Poly q = poly_division(w, y);

    if (q.deg >= 1) {
        all.push_back({q, i});
    }

    yun_decomposition(poly_division(g, y), y, i + 1);
}

int main() {
    while (true) {
        Poly f, df;
        cout << "f的次数: ";
        if (!(cin >> f.deg))
            break;
        if (f.deg < 0 || f.deg >= 20) {
            cout << "次数必须在 0 到 19 之间。\n\n";
            continue;
        }
        df.deg = f.deg - 1;

        for (int i = f.deg; i >= 0; i--) {
            cout << "x^" << i << ": ";
            cin >> f.coefficient[i];
        }

        for (int i = 1; i <= f.deg; i++)
            df.coefficient[i - 1] = f.coefficient[i] * i;

        Poly g = poly_gcd(f, df);

        cout << "\nf和f'的最大公因式是:";
        poly_print(g);
        cout << "\n\n";

        Poly w = poly_division(f, g);
        yun_decomposition(g, w, 1);

        cout << "f(x) = ";
        if (fabs(f.coefficient[f.deg]) != 1)
            cout << fabs(f.coefficient[f.deg]) << ' ';

        for (auto &[f, d] : all) {

            cout << '(';

            poly_normalize(f);
            poly_print(f);

            if (d != 1)
                cout << ")^" << d << ' ';
            else
                cout << ") ";
        }
        cout << "\n\n";
        all.clear();
    }
    return 0;
}
