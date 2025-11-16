#include <iostream>
#include <iomanip>
#include <string>
#include <random>

struct Circle { double x,y,r; };
struct Rect { double xmin,ymin,xmax,ymax; double area() const {
    return std::max(0.0, xmax - xmin) * std::max(0.0, ymax - ymin);
}};

static  bool inside(const Circle c[3], double x, double y){
    for (int i=0;i<3;i++){
        double dx = x - c[i].x, dy = y - c[i].y;
        if (dx*dx + dy*dy > c[i].r * c[i].r) return false;
    }
    return true;
}

std::pair<double,double> run_once(const Rect& R, int N, std::mt19937_64& rng,
                             const Circle c[3], double S_exact) {
    if (!(R.xmin < R.xmax && R.ymin < R.ymax)) return {0.0, S_exact>0?1.0:0.0};
    std::uniform_real_distribution<double> UX(R.xmin, R.xmax), UY(R.ymin, R.ymax);
    long long M = 0;
    for (int i=0;i<N;i++){
        double x = UX(rng), y = UY(rng);
        if (inside(c,x,y)) ++M;
    }
    double est = (double)M / (double)N * R.area();
    double rel = (S_exact==0.0) ? 0.0 : fabs(est - S_exact) / S_exact;
    return {est, rel};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // Три круга из постановки отчёта
    Circle c[3] = {
        {1.0, 1.0, 1.0},
        {1.5, 2.0, sqrt(5.0)/2.0},
        {2.0, 1.5, sqrt(5.0)/2.0}
    };
    // Точная площадь
    const double S_exact = 0.25*M_PI + 1.25*asin(0.8) - 1.0;

    // Широкий bbox (объединение)
    Rect Rw;
    Rw.xmin = std::min({c[0].x-c[0].r, c[1].x-c[1].r, c[2].x-c[2].r});
    Rw.ymin = std::min({c[0].y-c[0].r, c[1].y-c[1].r, c[2].y-c[2].r});
    Rw.xmax = std::max({c[0].x+c[0].r, c[1].x+c[1].r, c[2].x+c[2].r});
    Rw.ymax = std::max({c[0].y+c[0].r, c[1].y+c[1].r, c[2].y+c[2].r});

    // Узкий bbox (пересечение)
    Rect Rt;
    Rt.xmin = std::max({c[0].x-c[0].r, c[1].x-c[1].r, c[2].x-c[2].r});
    Rt.ymin = std::max({c[0].y-c[0].r, c[1].y-c[1].r, c[2].y-c[2].r});
    Rt.xmax = std::min({c[0].x+c[0].r, c[1].x+c[1].r, c[2].x+c[2].r});
    Rt.ymax = std::min({c[0].y+c[0].r, c[1].y+c[1].r, c[2].y+c[2].r});

    std::cout.setf(std::ios::fixed);
    std::cout << std::setprecision(12);
    std::cout << "N S_wide rel_err_wide S_tight rel_err_tight\n";

    for (int N = 100; N <= 100000; N += 500) {
        // один и тот же сид для wide/tight при данном N — воспроизводимо и честно сопоставимо
        std::mt19937_64 rng0(0xC0FFEEULL ^ (uint64_t)N);
        std::mt19937_64 rngW = rng0, rngT = rng0;

        auto [Sw, Ew] = run_once(Rw, N, rngW, c, S_exact);
        auto [St, Et] = run_once(Rt, N, rngT, c, S_exact);

        std::cout << N << ' ' << Sw << ' ' << Ew << ' ' << St << ' ' << Et << '\n';
    }
    return 0;
}
