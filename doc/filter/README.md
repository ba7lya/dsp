# Filter


# Low-pass filter

A low-pass filter is a filter that passes signals with a frequency lower than a selected cutoff frequency and attenuates signals with frequencies higher than the cutoff frequency. The exact frequency response of the filter depends on the filter design. The filter is sometimes called a high-cut filter, or treble-cut filter in audio applications. A low-pass filter is the complement of a high-pass filter.

低通滤波器是一种滤波器，它能让低于选定截止频率的信号通过，并衰减高于截止频率的信号。

滤波器的确切频率响应取决于其设计。

在音频应用中，该滤波器有时被称为高切滤波器或高音衰减滤波器。

低通滤波器是高通滤波器的补集。

In optics, high-pass and low-pass may have different meanings, depending on whether referring to the frequency or wavelength of light, since these variables are inversely related. High-pass frequency filters would act as low-pass wavelength filters, and vice versa. For this reason, it is a good practice to refer to wavelength filters as short-pass and long-pass to avoid confusion, which would correspond to high-pass and low-pass frequencies.

在光学领域，高通和低通可能具有不同的含义，这取决于所指的光的频率还是波长，因为这两个变量是成反比的。

高通频率滤波器会起到低通波长滤波器的作用，反之亦然。

因此，为了避免混淆，最好将波长滤波器称为短通和长通，这分别对应于频率的高通和低通。

Low-pass filters exist in many different forms, including electronic circuits such as a hiss filter used in audio, anti-aliasing filters for conditioning signals before analog-to-digital conversion, digital filters for smoothing sets of data, acoustic barriers, blurring of images, and so on. The moving average operation used in fields such as finance is a particular kind of low-pass filter and can be analyzed with the same signal processing techniques as are used for other low-pass filters. Low-pass filters provide a smoother form of a signal, removing the short-term fluctuations and leaving the longer-term trend.

低通滤波器有多种不同的形式，包括电子电路，如：

- 音频中的嘶嘶声滤波器、
- 模数转换前用于信号调理的抗混叠滤波器、
- 用于平滑数据集的数字滤波器、
- 声学屏障、
- 图像模糊处理等等。

在金融等领域中使用的移动平均操作是一种特殊的低通滤波器，可以用与分析其他低通滤波器相同的信号处理技术对其进行分析。

低通滤波器能提供信号的更平滑形式，去除短期波动，留下长期趋势。

Filter designers will often use the low-pass form as a prototype filter. That is a filter with unity bandwidth and impedance. The desired filter is obtained from the prototype by scaling for the desired bandwidth and impedance and transforming into the desired bandform (that is, low-pass, high-pass, band-pass or band-stop).

滤波器设计人员通常会将低通形式作为原型滤波器。这是一种带宽和阻抗均为 1 的滤波器。

通过按所需的带宽和阻抗进行缩放，并转换为所需的带通形式（即低通、高通、带通或带阻），即可获得所需的滤波器。

## Examples

Examples of low-pass filters occur in acoustics, optics and electronics.

A stiff physical barrier tends to reflect higher sound frequencies, acting as an acoustic low-pass filter for transmitting sound. When music is playing in another room, the low notes are easily heard, while the high notes are attenuated.

An optical filter with the same function can correctly be called a low-pass filter, but conventionally is called a long-pass filter (low frequency is long wavelength), to avoid confusion.

In an electronic low-pass RC filter for voltage signals, high frequencies in the input signal are attenuated, but the filter has little attenuation below the cutoff frequency determined by its RC time constant. For current signals, a similar circuit, using a resistor and capacitor in parallel, works in a similar manner. (See current divider discussed in more detail below.)

Electronic low-pass filters are used on inputs to subwoofers and other types of loudspeakers, to block high pitches that they cannot efficiently reproduce. Radio transmitters use low-pass filters to block harmonic emissions that might interfere with other communications. The tone knob on many electric guitars is a low-pass filter used to reduce the amount of treble in the sound. An integrator is another time constant low-pass filter.

Telephone lines fitted with DSL splitters use low-pass filters to separate DSL from POTS signals (and high-pass vice versa), which share the same pair of wires (transmission channel).

Low-pass filters also play a significant role in the sculpting of sound created by analogue and virtual analogue synthesisers. See subtractive synthesis.

A low-pass filter is used as an anti-aliasing filter before sampling and for reconstruction in digital-to-analog conversion.

## Ideal and real filters

The sinc function, the time-domain impulse response of an ideal low-pass filter. The ripples of a true sinc extend infinitely to the left and right while getting smaller and smaller, but this particular graph is truncated.

An ideal low-pass filter completely eliminates all frequencies above the cutoff frequency while passing those below unchanged; its frequency response is a rectangular function and is a brick-wall filter. The transition region present in practical filters does not exist in an ideal filter. An ideal low-pass filter can be realized mathematically (theoretically) by multiplying a signal by the rectangular function in the frequency domain or, equivalently, convolution with its impulse response, a sinc function, in the time domain.

However, the ideal filter is impossible to realize without also having signals of infinite extent in time, and so generally needs to be approximated for real ongoing signals, because the sinc function's support region extends to all past and future times. The filter would therefore need to have infinite delay, or knowledge of the infinite future and past, to perform the convolution. It is effectively realizable for pre-recorded digital signals by assuming extensions of zero into the past and future, or, more typically, by making the signal repetitive and using Fourier analysis.

Real filters for real-time applications approximate the ideal filter by truncating and windowing the infinite impulse response to make a finite impulse response; applying that filter requires delaying the signal for a moderate period of time, allowing the computation to "see" a little bit into the future. This delay is manifested as phase shift. Greater accuracy in approximation requires a longer delay.

Truncating an ideal low-pass filter result in ringing artifacts via the Gibbs phenomenon, which can be reduced or worsened by the choice of windowing function. Design and choice of real filters involves understanding and minimizing these artifacts. For example, simple truncation of the sinc function will create severe ringing artifacts, which can be reduced using window functions that drop off more smoothly at the edges.

The Whittaker–Shannon interpolation formula describes how to use a perfect low-pass filter to reconstruct a continuous signal from a sampled digital signal. Real digital-to-analog converters uses real filter approximations.

# Time response

The time response of a low-pass filter is found by solving the response to the simple low-pass RC filter.

Using Kirchhoff's Laws we arrive at the differential equation
$$
{\displaystyle v_{\text{out}}(t)=v_{\text{in}}(t)-RC{\frac {\operatorname {d} v_{\text{out}}}{\operatorname {d} t}}}
$$

## Step input response example

If we let ${\displaystyle v_{\text{in}}(t)}$ be a step function of magnitude ${\displaystyle V_{i}}$ then the differential equation has the solution,

$$
{\displaystyle v_{\text{out}}(t)=V_{i}(1-e^{-\omega _{0}t}),}
$$
where ${\displaystyle \omega _{0}={1 \over RC}}$ is the cutoff frequency of the filter.

# Frequency response

The most common way to characterize the frequency response of a circuit is to find its Laplace transform transfer function, ${\displaystyle H(s)={V_{\rm {out}}(s) \over V_{\rm {in}}(s)}}$.

Taking the Laplace transform of our differential equation and solving for ${\displaystyle H(s)}$, we get ${\displaystyle H(s)={V_{\rm {out}}(s) \over V_{\rm {in}}(s)}={\omega _{0} \over s+\omega _{0}}}$





# References

[Low-pass filter](https://en.wikipedia.org/wiki/Low-pass_filter)
