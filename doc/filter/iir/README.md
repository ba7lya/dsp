# IIR（无限脉冲响应）滤波器

## 基本原理

IIR 滤波器是递归的，当前输出依赖于当前输入和过去的输入输出：

```
y[n] = b₀·x[n] + b₁·x[n-1] + ... + b_M·x[n-M]
               - a₁·y[n-1] - ... - a_N·y[n-N]
```

其中：

- `x[n]`是输入信号
- `y[n]`是输出信号
- `b₀...b_M`是前向系数（分子系数）
- `a₁...a_N`是反馈系数（分母系数，通常 a₀=1）

## C++ 实现示例

下面是一个直接 II 型（规范型）的 IIR 滤波器类实现：

```
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cmath>

class IIRFilter {
private:
    std::vector<double> b;  // 分子系数 (feedforward)
    std::vector<double> a;  // 分母系数 (feedback, a[0] 通常为 1.0)
    std::vector<double> w;  // 状态变量（延迟线）
    
public:
    // 构造函数：用分子和分母系数初始化滤波器
    IIRFilter(const std::vector<double>& numerator, 
              const std::vector<double>& denominator) 
        : b(numerator), a(denominator) {
        
        if (b.empty()) {
            throw std::invalid_argument("分子系数不能为空");
        }
        if (a.empty() || std::abs(a[0]) < 1e-12) {
            throw std::invalid_argument("分母系数无效，a[0] 不能为 0");
        }
        
        // 确保 a[0] = 1.0（标准化形式）
        if (std::abs(a[0] - 1.0) > 1e-12) {
            double a0 = a[0];
            for (auto& coeff : b) coeff /= a0;
            for (auto& coeff : a) coeff /= a0;
        }
        
        // 状态变量数量 = max(Na, Nb) - 1
        size_t order = std::max(a.size(), b.size()) - 1;
        w.resize(order, 0.0);
    }
    
    // 处理单个输入样本
    double process(double input) {
        if (w.empty()) {
            // 0 阶滤波器（无状态）
            return input * b[0];
        }
        
        // 直接 II 型实现
        double output = b[0] * input + w[0];
        
        // 更新状态变量
        for (size_t i = 0; i < w.size() - 1; ++i) {
            w[i] = b[i+1] * input - a[i+1] * output + w[i+1];
        }
        
        // 最后一个状态变量
        size_t last = w.size() - 1;
        if (last + 1 < b.size() && last + 1 < a.size()) {
            w[last] = b[last+1] * input - a[last+1] * output;
        } else if (last + 1 < b.size()) {
            w[last] = b[last+1] * input;
        } else if (last + 1 < a.size()) {
            w[last] = -a[last+1] * output;
        } else {
            w[last] = 0.0;
        }
        
        return output;
    }
    
    // 批量处理样本
    std::vector<double> process(const std::vector<double>& input) {
        std::vector<double> output;
        output.reserve(input.size());
        
        for (double sample : input) {
            output.push_back(process(sample));
        }
        
        return output;
    }
    
    // 重置滤波器状态
    void reset() {
        std::fill(w.begin(), w.end(), 0.0);
    }
    
    // 获取滤波器阶数
    size_t getOrder() const {
        return std::max(a.size(), b.size()) - 1;
    }
    
    // 获取频率响应
    std::pair<std::vector<double>, std::vector<double>> 
    frequencyResponse(int numPoints = 512, double samplingRate = 1.0) const {
        std::vector<double> magnitude(numPoints);
        std::vector<double> phase(numPoints);
        
        for (int k = 0; k < numPoints; ++k) {
            double omega = 2.0 * M_PI * k / numPoints;
            std::complex<double> H_num(0.0, 0.0);
            std::complex<double> H_den(1.0, 0.0);  // a[0] = 1
            
            // 计算分子
            for (size_t m = 0; m < b.size(); ++m) {
                H_num += b[m] * std::exp(std::complex<double>(0.0, -omega * m));
            }
            
            // 计算分母
            for (size_t n = 1; n < a.size(); ++n) {
                H_den += a[n] * std::exp(std::complex<double>(0.0, -omega * n));
            }
            
            std::complex<double> H = H_num / H_den;
            magnitude[k] = std::abs(H);
            phase[k] = std::arg(H);
        }
        
        return {magnitude, phase};
    }
};
```

## 常用滤波器类型实现

```
// 二阶 IIR 滤波器（双二阶）实现
class BiquadFilter {
private:
    double b0, b1, b2;  // 分子系数
    double a1, a2;      // 分母系数 (a0=1)
    double w1, w2;      // 状态变量
    
public:
    BiquadFilter(double B0, double B1, double B2, 
                 double A1, double A2)
        : b0(B0), b1(B1), b2(B2), a1(A1), a2(A2), w1(0.0), w2(0.0) {}
    
    // 处理单个样本
    double process(double input) {
        double output = b0 * input + w1;
        w1 = b1 * input - a1 * output + w2;
        w2 = b2 * input - a2 * output;
        return output;
    }
    
    void reset() { w1 = w2 = 0.0; }
};

// 低通滤波器设计工具
class FilterDesign {
public:
    // 设计低通滤波器（双线性变换法）
    static IIRFilter designLowpass(double cutoffFreq, double sampleRate, 
                                   size_t order = 2) {
        // 简单的二阶低通滤波器设计示例
        double omega_c = 2.0 * M_PI * cutoffFreq / sampleRate;
        double Q = 1.0 / sqrt(2.0);  // 巴特沃斯响应
        
        double alpha = sin(omega_c) / (2.0 * Q);
        double cos_wc = cos(omega_c);
        
        // 双二阶系数
        double b0 = (1.0 - cos_wc) / 2.0;
        double b1 = 1.0 - cos_wc;
        double b2 = b0;
        double a0 = 1.0 + alpha;
        double a1 = -2.0 * cos_wc;
        double a2 = 1.0 - alpha;
        
        // 标准化
        b0 /= a0; b1 /= a0; b2 /= a0;
        a1 /= a0; a2 /= a0;
        
        std::vector<double> numerator = {b0, b1, b2};
        std::vector<double> denominator = {1.0, a1, a2};
        
        return IIRFilter(numerator, denominator);
    }
};
```

## 使用示例

```
#include <iostream>
#include <vector>
#include <cmath>

int main() {
    // 示例 1：创建二阶低通滤波器
    double sampleRate = 1000.0;  // 1 kHz
    double cutoffFreq = 100.0;   // 100 Hz
    
    // 设计一个 100Hz 截止频率的低通滤波器
    IIRFilter lowpass = FilterDesign::designLowpass(cutoffFreq, sampleRate, 2);
    
    // 测试信号：低频正弦波 + 高频噪声
    std::vector<double> inputSignal;
    for (int i = 0; i < 200; ++i) {
        double t = i / sampleRate;
        double signal = sin(2 * M_PI * 50 * t);   // 50Hz 信号
        double noise = 0.3 * sin(2 * M_PI * 300 * t);  // 300Hz 噪声
        inputSignal.push_back(signal + noise);
    }
    
    // 处理信号
    std::vector<double> outputSignal = lowpass.process(inputSignal);
    
    // 输出结果
    std::cout << "IIR 低通滤波器处理结果:\n";
    std::cout << "滤波前 RMS: ";
    double rms_input = 0.0;
    for (double val : inputSignal) rms_input += val * val;
    rms_input = sqrt(rms_input / inputSignal.size());
    std::cout << rms_input << std::endl;
    
    std::cout << "滤波后 RMS: ";
    double rms_output = 0.0;
    for (double val : outputSignal) rms_output += val * val;
    rms_output = sqrt(rms_output / outputSignal.size());
    std::cout << rms_output << std::endl;
    
    // 示例 2：使用双二阶滤波器
    // 设计一个峰值滤波器
    double centerFreq = 1000.0;
    double Q = 2.0;
    double gainDB = 6.0;
    
    // 这里可以添加峰值滤波器设计代码
    // 由于系数计算较复杂，省略具体实现
    
    return 0;
}
```

## 关键特性

1. **优点**： 用较低的阶数实现陡峭的频率响应 计算效率高（相比同等性能的 FIR） 内存占用小
2. **缺点**： 可能不稳定（极点必须在单位圆内） 非线性相位响应 对系数量化更敏感
3. **稳定性检查**：

```c++
bool is_stable() const {
    // 检查极点是否在单位圆内
    // 计算特征多项式 a(z) 的根
    // 如果所有根的模都小于 1，则稳定
    // 实现需要多项式求根算法
    return true;  // 简化实现
}
```

## 常见类型

1. **巴特沃斯滤波器**：最大平坦幅度响应
2. **切比雪夫滤波器**：更陡峭的滚降，但有纹波
3. **椭圆滤波器**：最陡峭的滚降，通带和阻带都有纹波
4. **贝塞尔滤波器**：线性相位，但滚降较缓

## 注意事项

1. **稳定性**：始终检查滤波器是否稳定
2. **系数量化**：在定点实现中要特别小心
3. **溢出**：IIR 滤波器可能因反馈而溢出
4. **初始状态**：合理的初始条件避免瞬态响应
5. **计算顺序**：直接 II 型可最小化计算量

这个实现提供了 IIR 滤波器的基础框架，你可以根据具体应用（音频处理、生物信号处理、控制系统等）进行扩展和优化。