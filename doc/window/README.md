# 窗函数接口设计与实现

## 1. 窗函数接口设计

### 1.1 基础接口设计

```c++
// WindowFunction.h
#ifndef WINDOW_FUNCTION_H
#define WINDOW_FUNCTION_H

#include <vector>
#include <functional>
#include <memory>
#include <string>
#include <map>

namespace SignalProcessing {

// 窗函数类型枚举
enum class WindowType {
    // 标准窗函数
    RECTANGULAR,    // 矩形窗
    BARTLETT,       // 巴特利特窗（三角窗）
    HANN,           // 汉宁窗
    HAMMING,        // 汉明窗
    BLACKMAN,       // 布莱克曼窗
    BLACKMAN_HARRIS,// 布莱克曼-哈里斯窗
    KAISER,         // 凯泽窗
    FLAT_TOP,       // 平顶窗
    GAUSSIAN,       // 高斯窗
    TUKEY,          // 图基窗
    
    // 自定义
    CUSTOM
};

// 窗函数参数结构
struct WindowParameters {
    WindowType type = WindowType::HANN;
    int size = 1024;
    bool symmetric = true;  // true: 对称窗, false: 周期窗
    
    // 窗特定参数
    double alpha = 0.0;    // 通用参数
    double beta = 0.0;     // 凯泽窗参数
    double sigma = 0.0;    // 高斯窗标准差
    double r = 0.0;        // 图基窗参数
    
    // 性能参数
    double coherent_gain = 1.0;    // 相干增益
    double equivalent_noise_bandwidth = 1.0;  // 等效噪声带宽
    double scallop_loss = 0.0;     // 扇形损失
};

// 窗函数接口
class IWindowFunction {
public:
    virtual ~IWindowFunction() = default;
    
    // 生成窗函数系数
    virtual std::vector<double> generate(int size, bool symmetric = true) const = 0;
    
    // 生成并应用窗函数
    virtual void apply(std::vector<double>& signal) const = 0;
    virtual void apply(std::vector<std::complex<double>>& signal) const = 0;
    
    // 获取窗函数属性
    virtual WindowType getType() const = 0;
    virtual std::string getName() const = 0;
    
    // 计算窗函数性能指标
    virtual double calculateCoherentGain() const = 0;
    virtual double calculateENBW() const = 0;
    virtual double calculateScallopLoss() const = 0;
    
    // 频谱特性
    virtual std::vector<double> getFrequencyResponse(int nfft = 4096) const = 0;
    
    // 复制
    virtual std::unique_ptr<IWindowFunction> clone() const = 0;
};

// 窗函数工厂
class WindowFactory {
public:
    static std::unique_ptr<IWindowFunction> create(WindowType type);
    static std::unique_ptr<IWindowFunction> create(const WindowParameters& params);
    static std::vector<WindowType> getAvailableWindows();
    static std::map<WindowType, std::string> getWindowNames();
};

} // namespace SignalProcessing

#endif // WINDOW_FUNCTION_H
```

### 1.2 策略模式接口

```c++
// 策略模式：可配置的窗函数生成器
class WindowGenerator {
private:
    std::unique_ptr<IWindowFunction> window_strategy;
    WindowParameters params;
    
public:
    WindowGenerator(WindowType type = WindowType::HANN, int size = 1024) {
        params.type = type;
        params.size = size;
        window_strategy = WindowFactory::create(type);
    }
    
    // 重新配置
    void reconfigure(const WindowParameters& new_params) {
        params = new_params;
        window_strategy = WindowFactory::create(new_params.type);
    }
    
    // 生成窗
    std::vector<double> generate() {
        return window_strategy->generate(params.size, params.symmetric);
    }
    
    // 应用窗
    template<typename T>
    void apply(std::vector<T>& signal) {
        if constexpr (std::is_same_v<T, double>) {
            window_strategy->apply(signal);
        } else if constexpr (std::is_same_v<T, std::complex<double>>) {
            window_strategy->apply(signal);
        } else {
            static_assert(sizeof(T) == 0, "Unsupported type for window application");
        }
    }
    
    // 获取性能指标
    struct PerformanceMetrics {
        double coherent_gain;
        double enbw;
        double scallop_loss;
        double mainlobe_width;
        double sidelobe_attenuation;
    };
    
    PerformanceMetrics getMetrics() {
        auto window = generate();
        return calculateMetrics(window);
    }
};
```

## 2. 具体窗函数实现

### 2.1 基础窗函数基类

```c++
// BaseWindow.h
#ifndef BASE_WINDOW_H
#define BASE_WINDOW_H

#include "WindowFunction.h"
#include <cmath>
#include <algorithm>

namespace SignalProcessing {

class BaseWindow : public IWindowFunction {
protected:
    int current_size = 0;
    bool current_symmetric = true;
    mutable std::vector<double> cached_window;
    mutable bool cache_valid = false;
    
protected:
    // 计算对称/周期窗索引
    virtual double getIndex(int n, int N, bool symmetric) const {
        if (symmetric) {
            // 对称窗：n = 0..N-1, 中心在 (N-1)/2
            return static_cast<double>(n) - static_cast<double>(N - 1) / 2.0;
        } else {
            // 周期窗：n = 0..N-1, 中心在 N/2
            return static_cast<double>(n) - static_cast<double>(N) / 2.0;
        }
    }
    
    // 归一化索引到 [-0.5, 0.5]
    virtual double getNormalizedIndex(int n, int N, bool symmetric) const {
        if (symmetric) {
            return (static_cast<double>(n) / (N - 1)) - 0.5;
        } else {
            return (static_cast<double>(n) + 0.5) / N - 0.5;
        }
    }
    
    // 缓存管理
    void invalidateCache() { cache_valid = false; }
    void updateCache(const std::vector<double>& window) {
        cached_window = window;
        cache_valid = true;
    }
    
public:
    virtual std::vector<double> generate(int size, bool symmetric = true) const override {
        if (cache_valid && current_size == size && 
            current_symmetric == symmetric && !cached_window.empty()) {
            return cached_window;
        }
        
        std::vector<double> window(size);
        
        for (int n = 0; n < size; n++) {
            window[n] = calculate(n, size, symmetric);
        }
        
        // 更新缓存
        const_cast<BaseWindow*>(this)->current_size = size;
        const_cast<BaseWindow*>(this)->current_symmetric = symmetric;
        const_cast<BaseWindow*>(this)->updateCache(window);
        
        return window;
    }
    
    virtual void apply(std::vector<double>& signal) const override {
        auto window = generate(static_cast<int>(signal.size()));
        
        for (size_t i = 0; i < signal.size(); i++) {
            signal[i] *= window[i];
        }
    }
    
    virtual void apply(std::vector<std::complex<double>>& signal) const override {
        auto window = generate(static_cast<int>(signal.size()));
        
        for (size_t i = 0; i < signal.size(); i++) {
            signal[i] *= window[i];
        }
    }
    
    virtual double calculateCoherentGain() const override {
        auto window = generate(current_size, current_symmetric);
        double sum = 0.0;
        for (double w : window) sum += w;
        return sum / window.size();
    }
    
    virtual double calculateENBW() const override {
        auto window = generate(current_size, current_symmetric);
        double sum1 = 0.0, sum2 = 0.0;
        for (double w : window) {
            sum1 += w;
            sum2 += w * w;
        }
        return (sum2 * window.size()) / (sum1 * sum1);
    }
    
    virtual double calculateScallopLoss() const override {
        // 计算扇形损失（最大插值误差）
        auto response = getFrequencyResponse();
        int center = static_cast<int>(response.size() / 2);
        double center_val = response[center];
        
        // 找到最近的零点
        int zero_bin = center + 1;
        while (zero_bin < response.size() && response[zero_bin] > response[zero_bin-1]) {
            zero_bin++;
        }
        
        double bin_offset = 0.5;  // 半bin偏移
        double loss = 20 * log10(center_val / interpolateFrequencyResponse(response, center, bin_offset));
        return loss;
    }
    
    virtual std::vector<double> getFrequencyResponse(int nfft = 4096) const override {
        std::vector<double> window = generate(current_size, current_symmetric);
        std::vector<std::complex<double>> padded(window.size() + nfft, 0.0);
        
        // 零填充
        for (size_t i = 0; i < window.size(); i++) {
            padded[i] = window[i];
        }
        
        // 计算FFT
        std::vector<std::complex<double>> spectrum = fft(padded);
        
        // 取幅度
        std::vector<double> magnitude(spectrum.size() / 2 + 1);
        for (size_t i = 0; i < magnitude.size(); i++) {
            magnitude[i] = 20 * log10(std::abs(spectrum[i]) + 1e-12);
        }
        
        return magnitude;
    }
    
protected:
    virtual double calculate(int n, int N, bool symmetric) const = 0;
    
private:
    double interpolateFrequencyResponse(const std::vector<double>& response, 
                                       int center, double offset) const {
        // 线性插值
        int idx1 = center;
        int idx2 = center + 1;
        double alpha = offset;
        
        double val1 = response[idx1];
        double val2 = response[idx2];
        
        return val1 * (1 - alpha) + val2 * alpha;
    }
};

} // namespace SignalProcessing

#endif // BASE_WINDOW_H
```

### 2.2 具体窗函数实现

```
// 矩形窗
class RectangularWindow : public BaseWindow {
public:
    WindowType getType() const override { return WindowType::RECTANGULAR; }
    std::string getName() const override { return "Rectangular"; }
    
    std::unique_ptr<IWindowFunction> clone() const override {
        return std::make_unique<RectangularWindow>(*this);
    }
    
protected:
    double calculate(int n, int N, bool symmetric) const override {
        return 1.0;  // 全为1
    }
};

// 汉宁窗
class HannWindow : public BaseWindow {
public:
    WindowType getType() const override { return WindowType::HANN; }
    std::string getName() const override { return "Hann"; }
    
    std::unique_ptr<IWindowFunction> clone() const override {
        return std::make_unique<HannWindow>(*this);
    }
    
protected:
    double calculate(int n, int N, bool symmetric) const override {
        if (symmetric) {
            return 0.5 * (1.0 - cos(2.0 * M_PI * n / (N - 1)));
        } else {
            return 0.5 * (1.0 - cos(2.0 * M_PI * (n + 0.5) / N));
        }
    }
};

// 汉明窗
class HammingWindow : public BaseWindow {
public:
    WindowType getType() const override { return WindowType::HAMMING; }
    std::string getName() const override { return "Hamming"; }
    
    std::unique_ptr<IWindowFunction> clone() const override {
        return std::make_unique<HammingWindow>(*this);
    }
    
protected:
    double calculate(int n, int N, bool symmetric) const override {
        double a0 = 0.54;
        double a1 = 0.46;
        
        if (symmetric) {
            return a0 - a1 * cos(2.0 * M_PI * n / (N - 1));
        } else {
            return a0 - a1 * cos(2.0 * M_PI * (n + 0.5) / N);
        }
    }
};

// 布莱克曼窗
class BlackmanWindow : public BaseWindow {
public:
    WindowType getType() const override { return WindowType::BLACKMAN; }
    std::string getName() const override { return "Blackman"; }
    
    std::unique_ptr<IWindowFunction> clone() const override {
        return std::make_unique<BlackmanWindow>(*this);
    }
    
protected:
    double calculate(int n, int N, bool symmetric) const override {
        double a0 = 0.42;
        double a1 = 0.5;
        double a2 = 0.08;
        
        if (symmetric) {
            double theta = 2.0 * M_PI * n / (N - 1);
            return a0 - a1 * cos(theta) + a2 * cos(2.0 * theta);
        } else {
            double theta = 2.0 * M_PI * (n + 0.5) / N;
            return a0 - a1 * cos(theta) + a2 * cos(2.0 * theta);
        }
    }
};

// 布莱克曼-哈里斯窗
class BlackmanHarrisWindow : public BaseWindow {
public:
    WindowType getType() const override { return WindowType::BLACKMAN_HARRIS; }
    std::string getName() const override { return "Blackman-Harris"; }
    
    std::unique_ptr<IWindowFunction> clone() const override {
        return std::make_unique<BlackmanHarrisWindow>(*this);
    }
    
protected:
    double calculate(int n, int N, bool symmetric) const override {
        // 4项系数
        const double a0 = 0.35875;
        const double a1 = 0.48829;
        const double a2 = 0.14128;
        const double a3 = 0.01168;
        
        if (symmetric) {
            double theta = 2.0 * M_PI * n / (N - 1);
            return a0 - a1 * cos(theta) + a2 * cos(2.0 * theta) - a3 * cos(3.0 * theta);
        } else {
            double theta = 2.0 * M_PI * (n + 0.5) / N;
            return a0 - a1 * cos(theta) + a2 * cos(2.0 * theta) - a3 * cos(3.0 * theta);
        }
    }
};

// 凯泽窗
class KaiserWindow : public BaseWindow {
private:
    double beta = 8.0;  // 默认形状参数
    
public:
    explicit KaiserWindow(double shape_param = 8.0) : beta(shape_param) {}
    
    WindowType getType() const override { return WindowType::KAISER; }
    std::string getName() const override { 
        return "Kaiser (beta=" + std::to_string(beta) + ")";
    }
    
    void setBeta(double b) { 
        beta = b; 
        invalidateCache();
    }
    
    double getBeta() const { return beta; }
    
    std::unique_ptr<IWindowFunction> clone() const override {
        auto copy = std::make_unique<KaiserWindow>(*this);
        copy->beta = beta;
        return copy;
    }
    
protected:
    double calculate(int n, int N, bool symmetric) const override {
        double x = getNormalizedIndex(n, N, symmetric) * 2.0;  // [-1, 1]
        
        if (beta == 0.0) {
            return 1.0;  // 矩形窗
        }
        
        double arg = beta * sqrt(1.0 - x * x);
        return bessel_i0(arg) / bessel_i0(beta);
    }
    
private:
    // 修正的0阶第一类贝塞尔函数
    double bessel_i0(double x) const {
        if (x == 0.0) return 1.0;
        
        x = fabs(x);
        if (x <= 3.75) {
            double t = x / 3.75;
            double t2 = t * t;
            return 1.0 + t2*(3.5156229 + t2*(3.0899424 + t2*(1.2067492
                + t2*(0.2659732 + t2*(0.360768e-1 + t2 * 0.45813e-2)))));
        } else {
            double t = 3.75 / x;
            return (exp(x) / sqrt(x)) * (0.39894228 + t*(0.1328592e-1
                + t*(0.225319e-2 + t*(-0.157565e-2 + t*(0.916281e-2
                + t*(-0.2057706e-1 + t*(0.2635537e-1 + t*(-0.1647633e-1
                + t*0.392377e-2))))))));
        }
    }
};

// 平顶窗
class FlatTopWindow : public BaseWindow {
public:
    WindowType getType() const override { return WindowType::FLAT_TOP; }
    std::string getName() const override { return "Flat-Top"; }
    
    std::unique_ptr<IWindowFunction> clone() const override {
        return std::make_unique<FlatTopWindow>(*this);
    }
    
protected:
    double calculate(int n, int N, bool symmetric) const override {
        // 标准平顶窗系数
        const double a0 = 1.0;
        const double a1 = 1.93;
        const double a2 = 1.29;
        const double a3 = 0.388;
        const double a4 = 0.032;
        
        if (symmetric) {
            double theta = 2.0 * M_PI * n / (N - 1);
            return a0 - a1 * cos(theta) + a2 * cos(2.0 * theta) 
                   - a3 * cos(3.0 * theta) + a4 * cos(4.0 * theta);
        } else {
            double theta = 2.0 * M_PI * (n + 0.5) / N;
            return a0 - a1 * cos(theta) + a2 * cos(2.0 * theta) 
                   - a3 * cos(3.0 * theta) + a4 * cos(4.0 * theta);
        }
    }
};

// 高斯窗
class GaussianWindow : public BaseWindow {
private:
    double sigma = 0.4;  // 标准差参数
    
public:
    explicit GaussianWindow(double sigma_param = 0.4) : sigma(sigma_param) {
        sigma = std::max(0.1, std::min(sigma, 0.5));  // 限制范围
    }
    
    WindowType getType() const override { return WindowType::GAUSSIAN; }
    std::string getName() const override { 
        return "Gaussian (σ=" + std::to_string(sigma) + ")";
    }
    
    void setSigma(double s) { 
        sigma = std::max(0.1, std::min(s, 0.5));
        invalidateCache();
    }
    
    double getSigma() const { return sigma; }
    
    std::unique_ptr<IWindowFunction> clone() const override {
        auto copy = std::make_unique<GaussianWindow>(*this);
        copy->sigma = sigma;
        return copy;
    }
    
protected:
    double calculate(int n, int N, bool symmetric) const override {
        double x = getNormalizedIndex(n, N, symmetric);
        return exp(-0.5 * pow(x / sigma, 2));
    }
};

// 图基窗
class TukeyWindow : public BaseWindow {
private:
    double r = 0.5;  // 锥度比例 [0,1]
    
public:
    explicit TukeyWindow(double taper_ratio = 0.5) : r(taper_ratio) {
        r = std::max(0.0, std::min(r, 1.0));
    }
    
    WindowType getType() const override { return WindowType::TUKEY; }
    std::string getName() const override { 
        return "Tukey (r=" + std::to_string(r) + ")";
    }
    
    void setRatio(double ratio) { 
        r = std::max(0.0, std::min(ratio, 1.0));
        invalidateCache();
    }
    
    double getRatio() const { return r; }
    
    std::unique_ptr<IWindowFunction> clone() const override {
        auto copy = std::make_unique<TukeyWindow>(*this);
        copy->r = r;
        return copy;
    }
    
protected:
    double calculate(int n, int N, bool symmetric) const override {
        if (r <= 0.0) return 1.0;  // 矩形窗
        if (r >= 1.0) {
            // 汉宁窗
            if (symmetric) {
                return 0.5 * (1.0 - cos(2.0 * M_PI * n / (N - 1)));
            } else {
                return 0.5 * (1.0 - cos(2.0 * M_PI * (n + 0.5) / N));
            }
        }
        
        double pos;
        if (symmetric) {
            pos = static_cast<double>(n) / (N - 1);
        } else {
            pos = (static_cast<double>(n) + 0.5) / N;
        }
        
        if (pos < r/2.0) {
            return 0.5 * (1.0 + cos(M_PI * (2.0*pos/r - 1.0)));
        } else if (pos > 1.0 - r/2.0) {
            return 0.5 * (1.0 + cos(M_PI * (2.0*(1.0-pos)/r - 1.0)));
        } else {
            return 1.0;
        }
    }
};
```

## 3. 窗函数工厂实现

```
// WindowFactory.cpp
#include "WindowFactory.h"

namespace SignalProcessing {

std::unique_ptr<IWindowFunction> WindowFactory::create(WindowType type) {
    switch (type) {
        case WindowType::RECTANGULAR:
            return std::make_unique<RectangularWindow>();
        case WindowType::BARTLETT:
            return std::make_unique<BartlettWindow>();
        case WindowType::HANN:
            return std::make_unique<HannWindow>();
        case WindowType::HAMMING:
            return std::make_unique<HammingWindow>();
        case WindowType::BLACKMAN:
            return std::make_unique<BlackmanWindow>();
        case WindowType::BLACKMAN_HARRIS:
            return std::make_unique<BlackmanHarrisWindow>();
        case WindowType::KAISER:
            return std::make_unique<KaiserWindow>(8.0);
        case WindowType::FLAT_TOP:
            return std::make_unique<FlatTopWindow>();
        case WindowType::GAUSSIAN:
            return std::make_unique<GaussianWindow>(0.4);
        case WindowType::TUKEY:
            return std::make_unique<TukeyWindow>(0.5);
        default:
            throw std::invalid_argument("Unknown window type");
    }
}

std::unique_ptr<IWindowFunction> WindowFactory::create(const WindowParameters& params) {
    auto window = create(params.type);
    
    // 设置特定参数
    if (params.type == WindowType::KAISER) {
        if (auto kaiser = dynamic_cast<KaiserWindow*>(window.get())) {
            kaiser->setBeta(params.beta);
        }
    } else if (params.type == WindowType::GAUSSIAN) {
        if (auto gaussian = dynamic_cast<GaussianWindow*>(window.get())) {
            gaussian->setSigma(params.sigma);
        }
    } else if (params.type == WindowType::TUKEY) {
        if (auto tukey = dynamic_cast<TukeyWindow*>(window.get())) {
            tukey->setRatio(params.r);
        }
    }
    
    return window;
}

std::vector<WindowType> WindowFactory::getAvailableWindows() {
    return {
        WindowType::RECTANGULAR,
        WindowType::BARTLETT,
        WindowType::HANN,
        WindowType::HAMMING,
        WindowType::BLACKMAN,
        WindowType::BLACKMAN_HARRIS,
        WindowType::KAISER,
        WindowType::FLAT_TOP,
        WindowType::GAUSSIAN,
        WindowType::TUKEY
    };
}

std::map<WindowType, std::string> WindowFactory::getWindowNames() {
    return {
        {WindowType::RECTANGULAR, "Rectangular"},
        {WindowType::BARTLETT, "Bartlett (Triangular)"},
        {WindowType::HANN, "Hann"},
        {WindowType::HAMMING, "Hamming"},
        {WindowType::BLACKMAN, "Blackman"},
        {WindowType::BLACKMAN_HARRIS, "Blackman-Harris"},
        {WindowType::KAISER, "Kaiser"},
        {WindowType::FLAT_TOP, "Flat-Top"},
        {WindowType::GAUSSIAN, "Gaussian"},
        {WindowType::TUKEY, "Tukey"}
    };
}

} // namespace SignalProcessing
```

## 4. 窗函数分析工具

```
// WindowAnalyzer.h
#ifndef WINDOW_ANALYZER_H
#define WINDOW_ANALYZER_H

#include "WindowFunction.h"
#include <vector>
#include <map>

namespace SignalProcessing {

class WindowAnalyzer {
public:
    struct WindowCharacteristics {
        double coherent_gain;           // 相干增益
        double equivalent_noise_bandwidth;  // ENBW
        double scallop_loss;            // 扇形损失 (dB)
        double mainlobe_width;          // 主瓣宽度 (bins)
        double sidelobe_attenuation;    // 旁瓣衰减 (dB)
        double peak_sidelobe_level;     // 峰值旁瓣电平 (dB)
        double asymptotic_decay;        // 渐进衰减 (dB/octave)
    };
    
    // 分析单个窗函数
    static WindowCharacteristics analyze(const IWindowFunction& window, 
                                        int size = 1024,
                                        bool symmetric = true);
    
    // 比较多个窗函数
    static std::map<WindowType, WindowCharacteristics> 
    compareWindows(const std::vector<WindowType>& windows,
                  int size = 1024, bool symmetric = true);
    
    // 生成性能对比表
    static void printComparisonTable(const std::map<WindowType, 
                                   WindowCharacteristics>& results);
    
    // 频谱可视化数据
    struct SpectrumData {
        std::vector<double> frequencies;
        std::vector<double> magnitude_db;
        double sampling_rate = 1.0;
    };
    
    static SpectrumData getSpectrumData(const IWindowFunction& window,
                                       int size = 1024,
                                       bool symmetric = true,
                                       int nfft = 4096,
                                       double fs = 1.0);
    
    // 窗函数选择助手
    static WindowType recommendWindow(double mainlobe_width_req,
                                     double sidelobe_attenuation_req,
                                     double enbw_limit);
    
private:
    static double calculateMainlobeWidth(const std::vector<double>& spectrum);
    static double calculateSidelobeAttenuation(const std::vector<double>& spectrum);
    static double calculatePeakSidelobeLevel(const std::vector<double>& spectrum);
    static double calculateAsymptoticDecay(const std::vector<double>& spectrum);
};
```

## 5. 自适应窗函数

```
// AdaptiveWindow.h
#ifndef ADAPTIVE_WINDOW_H
#define ADAPTIVE_WINDOW_H

#include "WindowFunction.h"
#include <functional>

namespace SignalProcessing {

// 自适应窗函数：根据信号特性调整窗参数
class AdaptiveWindow : public IWindowFunction {
private:
    WindowType base_type = WindowType::KAISER;
    std::function<double(const std::vector<double>&)> parameter_adjuster;
    mutable double current_beta = 8.0;
    
public:
    AdaptiveWindow(WindowType type = WindowType::KAISER) : base_type(type) {
        // 默认调整器：基于信号动态范围
        parameter_adjuster = [](const std::vector<double>& signal) -> double {
            double rms = 0.0;
            double peak = 0.0;
            for (double val : signal) {
                rms += val * val;
                peak = std::max(peak, std::abs(val));
            }
            rms = std::sqrt(rms / signal.size());
            
            double crest_factor = peak / (rms + 1e-12);
            
            // 动态范围大 → 需要更好的旁瓣抑制
            if (crest_factor > 10.0) return 12.0;  // 高旁瓣抑制
            else if (crest_factor > 5.0) return 8.0;  // 中等
            else return 4.0;  // 低旁瓣抑制
        };
    }
    
    void setParameterAdjuster(std::function<double(const std::vector<double>&)> adjuster) {
        parameter_adjuster = adjuster;
    }
    
    std::vector<double> generate(int size, bool symmetric = true) const override {
        auto window = WindowFactory::create(base_type);
        
        if (base_type == WindowType::KAISER) {
            if (auto kaiser = dynamic_cast<KaiserWindow*>(window.get())) {
                kaiser->setBeta(current_beta);
            }
        }
        
        return window->generate(size, symmetric);
    }
    
    void apply(std::vector<double>& signal) const override {
        // 基于信号调整参数
        current_beta = parameter_adjuster(signal);
        
        auto window = generate(static_cast<int>(signal.size()));
        for (size_t i = 0; i < signal.size(); i++) {
            signal[i] *= window[i];
        }
    }
    
    // ... 其他接口实现
};
```

## 6. 多窗函数分析

```
// MultiWindowAnalysis.h
#ifndef MULTI_WINDOW_ANALYSIS_H
#define MULTI_WINDOW_ANALYSIS_H

#include "WindowFunction.h"

namespace SignalProcessing {

// 多窗分析：同时应用多个窗函数
class MultiWindowAnalyzer {
private:
    std::vector<std::unique_ptr<IWindowFunction>> windows;
    
public:
    void addWindow(WindowType type) {
        windows.push_back(WindowFactory::create(type));
    }
    
    // 应用多个窗并返回结果
    std::vector<std::vector<double>> applyWindows(const std::vector<double>& signal) {
        std::vector<std::vector<double>> results;
        results.reserve(windows.size());
        
        for (const auto& window : windows) {
            std::vector<double> windowed = signal;
            window->apply(windowed);
            results.push_back(std::move(windowed));
        }
        
        return results;
    }
    
    // 频谱平均（减少方差）
    std::vector<double> averagedSpectrum(const std::vector<double>& signal, 
                                        int nfft = 1024) {
        auto windowed_signals = applyWindows(signal);
        std::vector<double> avg_spectrum(nfft/2 + 1, 0.0);
        
        for (const auto& ws : windowed_signals) {
            auto spectrum = computeSpectrum(ws, nfft);
            for (size_t i = 0; i < spectrum.size(); i++) {
                avg_spectrum[i] += spectrum[i];
            }
        }
        
        for (auto& val : avg_spectrum) {
            val /= windowed_signals.size();
        }
        
        return avg_spectrum;
    }
};
```

## 7. 窗函数优化器

```
// WindowOptimizer.h
#ifndef WINDOW_OPTIMIZER_H
#define WINDOW_OPTIMIZER_H

#include "WindowFunction.h"

namespace SignalProcessing {

// 窗函数参数优化
class WindowParameterOptimizer {
public:
    struct OptimizationCriteria {
        double target_mainlobe_width;   // 目标主瓣宽度
        double target_sidelobe_atten;   // 目标旁瓣衰减
        double max_enbw;                // 最大ENBW
        double weight_mainlobe = 1.0;
        double weight_sidelobe = 1.0;
        double weight_enbw = 0.5;
    };
    
    struct OptimizedParameters {
        double beta;    // Kaiser窗参数
        double sigma;   // 高斯窗参数
        double r;       // 图基窗参数
        double cost;    // 代价函数值
    };
    
    // 优化Kaiser窗beta参数
    static OptimizedParameters optimizeKaiser(int window_size,
                                            const OptimizationCriteria& criteria);
    
    // 优化高斯窗sigma参数
    static OptimizedParameters optimizeGaussian(int window_size,
                                              const OptimizationCriteria& criteria);
    
    // 优化图基窗r参数
    static OptimizedParameters optimizeTukey(int window_size,
                                           const OptimizationCriteria& criteria);
    
private:
    static double costFunction(const WindowCharacteristics& chars,
                              const OptimizationCriteria& criteria);
};
```

## 8. 使用示例

```
// 示例代码
#include "WindowFunction.h"
#include "WindowAnalyzer.h"
#include <iostream>

void example_usage() {
    using namespace SignalProcessing;
    
    // 1. 创建窗函数
    auto hann = WindowFactory::create(WindowType::HANN);
    auto kaiser = WindowFactory::create(WindowType::KAISER);
    
    // 2. 生成窗系数
    int N = 1024;
    std::vector<double> hann_window = hann->generate(N);
    std::vector<double> kaiser_window = kaiser->generate(N);
    
    // 3. 应用窗函数
    std::vector<double> signal(N, 1.0);  // 测试信号
    hann->apply(signal);  // 应用汉宁窗
    
    // 4. 分析窗特性
    auto chars = WindowAnalyzer::analyze(*hann, N);
    std::cout << "汉宁窗特性:" << std::endl;
    std::cout << "  相干增益: " << chars.coherent_gain << std::endl;
    std::cout << "  ENBW: " << chars.equivalent_noise_bandwidth << std::endl;
    std::cout << "  旁瓣衰减: " << chars.sidelobe_attenuation << " dB" << std::endl;
    
    // 5. 比较多个窗
    std::vector<WindowType> windows = {
        WindowType::RECTANGULAR,
        WindowType::HANN,
        WindowType::HAMMING,
        WindowType::BLACKMAN_HARRIS
    };
    
    auto comparison = WindowAnalyzer::compareWindows(windows, N);
    WindowAnalyzer::printComparisonTable(comparison);
    
    // 6. 自适应窗
    AdaptiveWindow adaptive(WindowType::KAISER);
    std::vector<double> test_signal(N);
    for (int i = 0; i < N; i++) {
        test_signal[i] = sin(2 * M_PI * 0.1 * i) + 0.1 * sin(2 * M_PI * 0.3 * i);
    }
    
    adaptive.apply(test_signal);
    
    // 7. 推荐窗函数
    auto recommended = WindowAnalyzer::recommendWindow(
        3.0,  // 主瓣宽度要求
        60.0, // 旁瓣衰减要求
        2.0   // ENBW限制
    );
    
    std::cout << "推荐窗函数: " 
              << WindowFactory::getWindowNames()[recommended] 
              << std::endl;
}
```

## 9. 窗函数选择指南

| 窗函数            | 主瓣宽度      | 旁瓣衰减 | 应用场景             |
| ----------------- | ------------- | -------- | -------------------- |
| **矩形窗**        | 窄(1.0 bin)   | 13dB     | 瞬态信号，分辨率重要 |
| **汉宁窗**        | 中(1.5 bin)   | 31dB     | 通用频谱分析         |
| **汉明窗**        | 中(1.4 bin)   | 41dB     | 音频处理             |
| **布莱克曼窗**    | 宽(1.7 bin)   | 58dB     | 高动态范围信号       |
| **凯泽窗(β=8)**   | 中(1.4 bin)   | 70dB     | 可调节旁瓣抑制       |
| **平顶窗**        | 很宽(3.0 bin) | 70dB     | 幅值精度重要         |
| **高斯窗(σ=0.4)** | 中(1.3 bin)   | 55dB     | 时频分析             |

这种设计提供了：

1. **统一的接口**：所有窗函数实现相同接口
2. **工厂模式**：便于创建和管理
3. **策略模式**：灵活的窗函数选择
4. **缓存机制**：提高性能
5. **分析工具**：便于窗函数比较和选择
6. **扩展性**：易于添加新窗函数