#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

#ifndef BLOCK_SIZE
#define BLOCK_SIZE 32
#endif
using Matrix = std::vector<double>;

static void initialize(Matrix& m, double seed) {
    for (std::size_t i = 0; i < m.size(); ++i)
        m[i] = std::sin((static_cast<double>(i) + 1.0) * seed) * 0.5;
}
static void multiply_ijk(const Matrix& a, const Matrix& b, Matrix& c, int n) {
    std::fill(c.begin(), c.end(), 0.0);
    for (int i=0;i<n;++i) for (int j=0;j<n;++j) {
        double sum=0.0;
        for (int k=0;k<n;++k)
            sum += a[static_cast<std::size_t>(i)*n+k] *
                   b[static_cast<std::size_t>(k)*n+j];
        c[static_cast<std::size_t>(i)*n+j]=sum;
    }
}
static void multiply_blocked(const Matrix& a,const Matrix& b,Matrix& c,int n) {
    std::fill(c.begin(), c.end(), 0.0);
    constexpr int block=BLOCK_SIZE;
    for(int ii=0;ii<n;ii+=block) for(int kk=0;kk<n;kk+=block)
    for(int jj=0;jj<n;jj+=block) {
        const int ie=std::min(ii+block,n), ke=std::min(kk+block,n), je=std::min(jj+block,n);
        for(int i=ii;i<ie;++i) {
            const std::size_t row=static_cast<std::size_t>(i)*n;
            for(int k=kk;k<ke;++k) {
                const double aik=a[row+k];
                const std::size_t brow=static_cast<std::size_t>(k)*n;
                for(int j=jj;j<je;++j) c[row+j]+=aik*b[brow+j];
            }
        }
    }
}
static double max_error(const Matrix& a,const Matrix& b) {
    double e=0.0; for(std::size_t i=0;i<a.size();++i) e=std::max(e,std::abs(a[i]-b[i])); return e;
}
template<class F> static double median_ms(F&& f,int reps) {
    std::vector<double> t; t.reserve(static_cast<std::size_t>(reps)); f();
    for(int r=0;r<reps;++r) {
        auto s=std::chrono::steady_clock::now(); f(); auto e=std::chrono::steady_clock::now();
        t.push_back(std::chrono::duration<double,std::milli>(e-s).count());
    }
    std::sort(t.begin(),t.end()); auto m=t.size()/2;
    return t.size()%2 ? t[m] : (t[m-1]+t[m])/2.0;
}
int main(int argc,char** argv) {
    try {
        int n=argc>1?std::stoi(argv[1]):512, reps=argc>2?std::stoi(argv[2]):5;
        if(n<=0||reps<=0) throw std::invalid_argument("N and repetitions must be positive");
        std::size_t count=static_cast<std::size_t>(n)*n;
        Matrix a(count),b(count),ref(count),opt(count); initialize(a,0.017); initialize(b,0.031);
        double base=median_ms([&]{multiply_ijk(a,b,ref,n);},reps);
        double blocked=median_ms([&]{multiply_blocked(a,b,opt,n);},reps);
        double err=max_error(ref,opt), speedup=base/blocked;
        double tol=1e-9*std::max(1.0,static_cast<double>(n));
        std::cout<<std::fixed<<std::setprecision(6)
          <<"N,block_size,repetitions,baseline_median_ms,blocked_median_ms,speedup,max_abs_difference\n"
          <<n<<','<<BLOCK_SIZE<<','<<reps<<','<<base<<','<<blocked<<','<<speedup<<','<<err<<'\n';
        if(err>tol) { std::cerr<<"Correctness check failed: "<<err<<" > "<<tol<<'\n'; return EXIT_FAILURE; }
        return EXIT_SUCCESS;
    } catch(const std::exception& e) { std::cerr<<"Error: "<<e.what()<<'\n'; return EXIT_FAILURE; }
}
