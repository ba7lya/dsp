# 多相重采样器与有理数重采样器的关系

## 核心关系

多相重采样器是有理数重采样器的一种高效实现方法。

两者本质上是**同一概念的不同实现策略**：

- **有理数重采样**：描述**做什么**（任意有理数倍率的采样率转换）
- **多相实现**：描述**如何高效地做**（通过结构优化降低计算量）

## 详细对比

### 1. 有理数重采样器（Rational Resampler）

#### 定义

实现采样率按**有理数比例 R = L/M** 转换的系统，其中：

- **L**：上采样因子（整数）
- **M**：下采样因子（整数）
- **R = L/M**：目标转换比

#### 传统实现（直接方法）

```
输入信号 x[n] (采样率 Fs)
    ↓
[上采样 L 倍] → 插入 L-1 个零
    ↓
[抗镜像滤波器] H₁(z) → 截止频率 Fs/2
    ↓
中间信号 (采样率 L·Fs)
    ↓
[抗混叠滤波器] H₂(z) → 截止频率 Fs·L/(2M)
    ↓
[下采样 M 倍] → 每 M 个样本取 1 个
    ↓
输出信号 y[m] (采样率 Fs·L/M)
```

**问题**：效率低下

- 抗镜像滤波器工作在最高采样率 L·Fs
- 插入的零值参与大量无效计算
- 计算复杂度：O(L·M·N)，其中 N 是滤波器长度

### 2. 多相重采样器（Polyphase Resampler）

#### 核心思想

利用**多相分解**将高采样率下的滤波计算**分配到低采样率路径**，避免无效的零值计算。

#### 多相分解原理

将原型滤波器 H(z) 分解为 M 个多相分量：

$$
H(z) = Σ_{k=0}^{M-1} z^{-k} E_k(z^M)
$$
其中
$$
E_k(z) = Σ_{n} h[nM + k] z^{-n}
$$

- **E_k(z)**：第 k 个多相分量
- **h[n]**：原型滤波器系数
- **M**：下采样因子

#### 多相实现结构

```
输入 x[n] → 串并转换 (分解为M路) → 多相滤波器组 → 输出组合 → y[m]
```

**具体实现**：

1. **多相滤波器组**：有 L 个多相滤波器
2. **输入分解**：将输入分配到不同相位路径
3. **并行处理**：每条路径在低采样率下工作
4. **输出合成**：合并各路径结果

## 两者关系详解

### 1. 数学等价性

传统实现:
$$
y[m]=Σkh[k]⋅x[⌊mM/L⌋L−k]
$$
多相实现:
$$
y[m]=Σp=0L−1Σnh[nL+((mM)modL)]⋅x[⌊mM/L⌋−n]
$$
两种表达式数学上完全等价，只是计算顺序不同。

### 2. 实现上的演进关系

```
有理数重采样（概念）
    ↓
多相实现（优化方法）
    ↓
高效多相结构（实际实现）
```

### 3. 计算复杂度对比

| 实现方式 | 每个输出样本计算量 | 内存访问 | 适用场景           |
| -------- | ------------------ | -------- | ------------------ |
| 传统级联 | O(L·N)             | 高       | 简单实现，教学用途 |
| 多相实现 | O(N)               | 中       | 通用高效实现       |
| 高效多相 | O(N/L) 或 O(N/M)   | 低       | 高性能实时系统     |

**示例**：L=3, M=2, N=60

- 传统：每个输出样本需要 3×60=180 次乘加
- 多相：每个输出样本需要 60 次乘加
- 加速比：约 3 倍

## 多相重采样器的具体实现

### 1. 多相分解方法

```
// 生成多相滤波器组
std::vector<std::vector<double>> createPolyphaseFilters(
    const std::vector<double>& prototype, int L, int M) {
    
    int filterLength = prototype.size();
    std::vector<std::vector<double>> polyphaseFilters(L);
    
    for (int phase = 0; phase < L; ++phase) {
        // 抽取原型滤波器的相位分量
        for (int n = 0; n * L + phase < filterLength; ++n) {
            polyphaseFilters[phase].push_back(prototype[n * L + phase]);
        }
    }
    
    return polyphaseFilters;
}
```

### 2. 高效多相重采样器实现

```
class PolyphaseResampler {
private:
    std::vector<std::vector<double>> polyFilters;  // 多相滤波器组
    std::vector<std::vector<double>> delayLines;    // 各相位延迟线
    int L;  // 上采样因子
    int M;  // 下采样因子
    int currentPhase;  // 当前相位
    
public:
    PolyphaseResampler(int upFactor, int downFactor, 
                      const std::vector<double>& prototypeFilter)
        : L(upFactor), M(downFactor), currentPhase(0) {
        
        // 创建多相滤波器组
        polyFilters = createPolyphaseFilters(prototypeFilter, L, M);
        
        // 初始化延迟线
        delayLines.resize(L);
        for (int i = 0; i < L; ++i) {
            delayLines[i].resize(polyFilters[i].size(), 0.0);
        }
    }
    
    double processSample(double input) {
        double output = 0.0;
        
        // 更新所有延迟线
        for (int phase = 0; phase < L; ++phase) {
            // 将输入推入延迟线
            std::vector<double>& delayLine = delayLines[phase];
            delayLine.insert(delayLine.begin(), input);
            if (delayLine.size() > polyFilters[phase].size()) {
                delayLine.pop_back();
            }
        }
        
        // 计算当前相位的输出
        if (currentPhase < L) {
            const std::vector<double>& filter = polyFilters[currentPhase];
            const std::vector<double>& delayLine = delayLines[currentPhase];
            
            for (size_t i = 0; i < filter.size() && i < delayLine.size(); ++i) {
                output += filter[i] * delayLine[i];
            }
        }
        
        // 更新相位
        currentPhase += M;
        while (currentPhase >= L) {
            currentPhase -= L;
        }
        
        return output;
    }
    
    std::vector<double> process(const std::vector<double>& input) {
        std::vector<double> output;
        output.reserve(static_cast<size_t>(input.size() * L / M));
        
        for (double sample : input) {
            output.push_back(processSample(sample));
        }
        
        return output;
    }
};
```

## 实际应用中的关系

### 场景1：音频重采样（44.1kHz → 48kHz）

```
// 转换比 R = 48000/44100 = 160/147
int L = 160;  // 上采样因子
int M = 147;  // 下采样因子

// 传统有理数重采样：需要工作在 160×44.1kHz = 7.056MHz
// 多相实现：每条路径工作在 44.1kHz
// 计算量降低约 160 倍
```

### 场景2：符号率转换（数字通信）

```
// 从 1Msps 转换到 1.25Msps
// R = 5/4
int L = 5;
int M = 4;

// 多相实现允许并行处理，适合硬件实现
// 4个多相滤波器并行工作
```

## 关键优化技术

### 1. 多相滤波器组的对称性利用

如果原型滤波器是对称的（线性相位FIR）：

```
// 对称滤波器可以减少一半计算量
// h[n] = h[N-1-n]
// 多相分量也有对称性
```

### 2. 半带滤波器优化

当 L=2 或 M=2 时：

```
// 半带滤波器：每隔一个系数为零
// 计算量减少约 50%
// 常用于2倍上/下采样
```

### 3. 时变多相结构

```
// 适用于非整数倍重采样
// 滤波器系数随时间变化
// 需要插值计算系数
```

## 选择建议

| 场景                      | 推荐实现   | 理由             |
| ------------------------- | ---------- | ---------------- |
| L/M 比值简单（如2, 4, 8） | 直接多相   | 结构简单高效     |
| 高转换比                  | 多级实现   | 降低滤波器阶数   |
| 实时处理                  | 多相+并行  | 低延迟，可流水线 |
| 软件实现                  | 高效多相   | CPU缓存友好      |
| 硬件实现                  | 全多相     | 可高度并行化     |
| 任意比例                  | Farrow结构 | 连续可调         |

## 总结关系

1. **包含关系**： 多相重采样器 ⊆ 有理数重采样器 所有多相实现都是有理数重采样，但并非所有有理数重采样都用多相实现
2. **优化关系**： 多相实现是有理数重采样的**计算优化** 将高采样率运算转移到低采样率域
3. **实现-概念关系**： 有理数重采样是**理论概念** 多相实现是**工程方法**
4. **效率提升**： 计算量：从 O(L·N) 降低到 O(N) 内存访问：更规则，缓存友好 并行性：天然适合并行/流水线处理

在实际工程中，**"有理数重采样器"通常就是指"多相重采样器"**，因为多相实现是事实上的标准方法。学术文献中可能区分两者，但工程实现几乎总是采用多相结构。