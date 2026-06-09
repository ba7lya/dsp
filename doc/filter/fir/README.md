# FIR（有限脉冲响应）滤波器

## 基本原理

FIR 滤波器的输出是输入信号与滤波器系数（抽头权重）的卷积和：

```
y[n] = b₀·x[n] + b₁·x[n-1] + ... + b_{N-1}·x[n-(N-1)]
```

其中：

- `x[n]`是输入信号
- `y[n]`是输出信号
- `b₀...b_{N-1}`是滤波器系数（共 N 个）
- 这是 N 阶 FIR 滤波器，具有 N 个抽头

## C++ 实现示例

下面是一个简单的 C++ FIR 滤波器类的实现：

```
#include <vector>
#include <algorithm>
#include <stdexcept>

class FIRFilter {
private:
    std::vector<double> coefficients;  // 滤波器系数
    std::vector<double> delayLine;    // 延迟线（存储过去的输入）
    size_t currentIndex;              // 延迟线中的当前位置

public:
    // 构造函数：用给定的系数初始化滤波器
    FIRFilter(const std::vector<double>& coeffs) 
        : coefficients(coeffs), delayLine(coeffs.size(), 0.0), currentIndex(0) {
        if (coeffs.empty()) {
            throw std::invalid_argument("滤波器系数不能为空");
        }
    }

    // 处理单个输入样本
    double process(double input) {
        // 将新输入放入延迟线
        delayLine[currentIndex] = input;
        
        double output = 0.0;
        size_t index = currentIndex;
        
        // 计算卷积和
        for (size_t i = 0; i < coefficients.size(); ++i) {
            output += coefficients[i] * delayLine[index];
            
            // 循环延迟线
            if (index == 0) {
                index = coefficients.size();  // 回到末尾
            }
            --index;
        }
        
        // 更新延迟线索引
        currentIndex = (currentIndex + 1) % coefficients.size();
        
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
        std::fill(delayLine.begin(), delayLine.end(), 0.0);
        currentIndex = 0;
    }

    // 获取滤波器阶数
    size_t getOrder() const {
        return coefficients.size() - 1;
    }

    // 获取抽头数量
    size_t getTapCount() const {
        return coefficients.size();
    }
};
```

## 使用示例

```
#include <iostream>
#include <vector>
#include <cmath>

int main() {
    // 示例：创建低通滤波器系数（简单的移动平均滤波器）
    std::vector<double> coeffs = {0.2, 0.2, 0.2, 0.2, 0.2};  // 5抽头移动平均
    
    // 创建 FIR 滤波器
    FIRFilter filter(coeffs);
    
    // 测试信号：正弦波 + 噪声
    std::vector<double> inputSignal;
    for (int i = 0; i < 100; ++i) {
        double signal = sin(2 * M_PI * 0.05 * i);  // 0.05倍归一化频率
        double noise = 0.5 * (rand() / (double)RAND_MAX - 0.5);
        inputSignal.push_back(signal + noise);
    }
    
    // 处理信号
    std::vector<double> outputSignal = filter.process(inputSignal);
    
    // 输出前10个结果
    std::cout << "FIR 滤波器处理结果（前10个样本）:\n";
    for (int i = 0; i < 10 && i < outputSignal.size(); ++i) {
        std::cout << "输入: " << inputSignal[i] 
                  << " -> 输出: " << outputSignal[i] << std::endl;
    }
    
    return 0;
}
```

## 关键特性说明

1. **延迟线实现**：使用循环缓冲区，避免每次处理时移动所有数据
2. **高效卷积**：直接形式实现，时间复杂度 O(N) 每个样本
3. **灵活接口**：支持单样本和批量处理
4. **状态保持**：滤波器状态在连续处理中保持不变

## 进阶优化方向

1. **使用 SIMD 指令**（SSE/AVX）进行并行计算
2. **分块处理**：优化缓存使用
3. **多相实现**：用于采样率转换
4. **使用定点数**：在嵌入式系统中提高效率
5. **频率响应分析**：添加频域分析工具

## 滤波器设计

在实际应用中，你需要先设计合适的滤波器系数，常用的设计方法包括：

- 窗函数法（汉宁窗、汉明窗、凯撒窗等）
- 频率采样法
- 等纹波优化法（雷米兹交换算法）

可以使用 MATLAB、Python（SciPy）或专门的 C++ 库（如 DSPFilters）来设计系数。

这个实现为你提供了一个基础框架，你可以根据具体需求进行扩展和优化。


