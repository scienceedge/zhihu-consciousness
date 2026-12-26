意识数据流示意演示模型说明 v0.3
Consciousness Data Stream Demonstration Model README v0.3

本程序依据“意识系列”四篇文章制作，只做经典信息结构的可视化示意。
This program is a classical information-structure demonstration based on the four consciousness-series articles.

它不是量子场模拟，也不是微针阵列硬件的实测结果。
It is neither a quantum-field simulation nor a measured result from a microneedle-array device.

程序不会证明文章中的物理猜想，只会把其中几个可编程的结构做成可运行的类比。
The program does not prove the physical hypotheses in the articles; it turns several programmable structures into runnable analogies.

v0.3 按第 05 篇原文修正质量公式，并在第一页标出“波先于汤川”的逻辑先后、定性耦合层级，以及事件记录与投影缓存的区别。
Version 0.3 corrects the mass formula according to the fifth article and marks the logical priority of the wave over the Yukawa form, qualitative coupling levels, and the distinction between event records and projection cache on the first page.

其余模块保留为边界明确的类比，不再把不同数学性质混称为同一个证明。
The remaining modules are retained as clearly bounded analogies rather than being presented as proofs of the same mathematical property.

文件列表如下。
The file list is as follows.

consciousness_model.html 是无需编译的单文件交互网页，双击后会用浏览器打开。
consciousness_model.html is a single-file interactive web page that opens in a browser by double-clicking and does not require compilation.

consciousness_demo.cpp 是 C++11 控制台源码。
consciousness_demo.cpp is the C++11 console source code.

consciousness_demo.exe 是用 Dev-C++ 自带的 32 位 MinGW g++ 9.2.0 静态编译的可执行文件。
consciousness_demo.exe is a static 32-bit executable built with MinGW g++ 9.2.0 bundled with Dev-C++.

README_bilingual.txt 是本中英双语说明。
README_bilingual.txt is this bilingual Chinese-English README.

如果双击 .cpp 后看到的是源码，请改为打开 HTML 页面或 exe。
If double-clicking the .cpp shows source code, open the HTML page or the exe instead.

exe 运行到“按回车键关闭窗口”时，在本机测得专用内存约 2.03 MB、工作集约 7.86 MB、7 个线程和 108 个句柄。
When the exe was waiting at “press Enter to close” on this computer, it used about 2.03 MB of private memory, 7.86 MB of working set, 7 threads, and 108 handles.

exe 文件大小为 1,099,264 字节，约 1.05 MiB。
The exe file size is 1,099,264 bytes, approximately 1.05 MiB.

同一版网页在 Chromium 内核浏览器中测得 JavaScript 堆约 9.54 MB、251 个 DOM 节点、2 个画布，并且没有外部网络资源。
In a Chromium-based browser, the same web version used about 9.54 MB of JavaScript heap, 251 DOM nodes, and 2 canvases, with no external network resources.

这些数值会随操作系统、浏览器版本和窗口状态变化，不是最低配置保证。
These values vary with the operating system, browser version, and window state, and are not minimum-system requirements.

如果需要重新编译 exe，可以使用下面这条命令。
Use the command below to rebuild the exe.

g++ -std=c++11 -Os -s -static -static-libgcc -static-libstdc++ consciousness_demo.cpp -o consciousness_demo.exe

在 Dev-C++ 中运行时，先打开 consciousness_demo.cpp，再选择“编译并运行”。
To run it inside Dev-C++, open consciousness_demo.cpp first and then choose “Compile & Run”.

源码保存为带 BOM 的 UTF-8，程序启动时会把 Windows 控制台代码页切换为 UTF-8。
The source is saved as UTF-8 with BOM, and the program switches the Windows console code page to UTF-8 at startup.

如果旧版控制台仍显示乱码，请使用 Windows Terminal，或手动执行 chcp 65001 后再运行。
If an older console still shows garbled text, use Windows Terminal, or run chcp 65001 before starting the program.

第一页的耦合模块按第 05 篇原文使用 m = yv/√2，并取归一化真空期望值 v = √2，因此数值上 m = y。
The coupling module on the first page follows the fifth article with m = yv/√2 and uses the normalized vacuum expectation value v = √2, so numerically m = y.

y=0 时 m=0，静态解回到 φ∝1/r；y 非零后才出现 exp(-mr)/r 衰减项。
When y=0, m=0 and the static solution returns to φ∝1/r; the exp(-mr)/r attenuation term appears only for nonzero coupling.

页面用这个顺序表示“波先于汤川”的逻辑先后，不表示物理时间上的先后。
This order represents the logical priority of the wave over the Yukawa form, not a temporal sequence in physical time.

力程显示为无量纲演示量 λ = 1/m；这里没有代入 ħ、c、fm 或真实粒子质量。
The displayed range is the dimensionless demonstration quantity λ = 1/m; ħ, c, femtometres, and real particle masses are not substituted here.

原文把层级叙述为长程基底、弱耦合投影界面和强耦合局部绑定，但没有给出 yₙ 的递推公式。
The article describes levels as a long-range base, weak-coupling projection interface, and strong-coupling local binding, but it does not provide a recurrence formula for yₙ.

因此网页档位和控制台采样值只是定性展示，不是离散耦合方程、实验阈值或粒子质量拟合。
Therefore, the web level bins and console sample values are qualitative displays, not a discrete coupling recurrence, experimental thresholds, or fitted particle masses.

第一页的重建模块只清空当前投影缓存，不删除逻辑事件序列。
The reconstruction module clears only the current projection cache and does not delete the logical event sequence.

程序按序号重放事件，重新计算状态值和哈希链；重建结果与当前流一致时才显示匹配。
The program replays events by sequence number and recomputes the state value and hash chain; it reports a match only when reconstruction agrees with the current stream.

这里的序号表示逻辑先后，不表示物理时钟时间。
The sequence numbers represent logical order, not physical clock time.

如果连事件序列也被删除，程序演示的就是记录删除，不再是“取回路径中断”的失忆类比。
If the event sequence itself is deleted, the program demonstrates record loss rather than the amnesia analogy of an interrupted retrieval path.

程序能重放的是编码后的事件记录和哈希链；第 05 篇所说“水库干了、河没断”的本体守恒仍是物理和哲学主张。
The program can replay encoded event records and the hash chain; the ontological conservation expressed in the fifth article as an empty reservoir but an unbroken river remains a physical and philosophical claim.

因此重建成功不能被说成已经证明意识本体、全局纠缠或量子信息守恒。
Therefore, successful reconstruction must not be presented as proof of an ontological self, global entanglement, or quantum-information conservation.

顺序模块中的 AB 与 BA 只说明算子作用顺序会改变经典矩阵结果。
AB and BA in the order module only show that operator order can change a classical matrix result.

它不是弯曲空间中的和乐、联络曲率或环路路径依赖计算。
It is not a calculation of holonomy, connection curvature, or loop path dependence in curved space.

哈希链把序号、事件名、状态值和上一哈希绑定，主要演示顺序绑定、单向校验和防篡改。
The hash chain binds the sequence number, event name, state value, and previous hash, mainly demonstrating order binding, one-way verification, and tamper evidence.

哈希链不是不可交换算子，也不是量子不可克隆定理的数学证明。
The hash chain is neither a non-commutative operator nor a mathematical proof of the quantum no-cloning theorem.

滤波模块对应第二篇文章中的观测过滤比喻，用一阶低通滤波分离慢趋势和高频波动。
The filter module corresponds to the observational-filtering analogy in the second article and uses a first-order low-pass filter to separate a slow trend from high-frequency fluctuations.

它处理的是信号随样本序号变化的频率成分，和空间耦合力程不是同一个方程。
It processes frequency components of a signal ordered by sample index and is not the same equation as the spatial coupling range.

因此不能用低通时间常数直接推导汤川质量或空间衰减常数。
Therefore, the low-pass time constant cannot directly derive the Yukawa mass or spatial attenuation constant.

滤波系数 0.18 只是演示参数，不是“黄金绝对率”的实测值或推导值。
The filter coefficient 0.18 is only a demonstration parameter, not a measured or derived value of the “Golden Absolute Rate”.

“黄金绝对率”是文章作者自定义的概念，目前没有给出可直接代入本程序的计算公式。
The “Golden Absolute Rate” is an author-coined concept, and the articles do not provide a formula that can be directly implemented in this program.

索引模块用关键词匹配表示文本检索，不把它等同于神经回忆或投影重建机制。
The index module uses keyword matching for text retrieval and does not equate it with neural recall or projection reconstruction.

第 05 篇把回忆写成信息熵抓取、旧连结重新对接和吸引子重构；本程序没有实现这套动力学。
The fifth article describes recall as information-entropy retrieval, reconnection of old links, and attractor reconstruction; this program does not implement that dynamics.

检索是只读操作，成功或失败都不会改变演示哈希链。
Retrieval is read-only and does not change the demonstration hash chain, whether it succeeds or fails.

“追加观测记录”只模拟写入留痕，不模拟量子叠加态坍缩或测量对量子态的物理改变。
“Append observation record” only simulates a written trace; it does not simulate quantum superposition collapse or the physical change of a quantum state by measurement.

拓扑模块中的 β0 是当前图的连通分量数量，单独一个 β0 不能代表完整拓扑复杂度。
In the topology module, β0 is the number of connected components in the current graph; β0 alone does not represent full topological complexity.

图圈秩按 E - V + C 计算，只在把图当作一维复形时充当第一贝蒂数的代理量。
The graph cycle rank is calculated as E - V + C and serves as a proxy for the first Betti number only when the graph is treated as a one-dimensional complex.

它不能替代高维单纯复形、持续同调或贝蒂数条形码分析。
It cannot replace higher-dimensional simplicial complexes, persistent homology, or Betti-number barcode analysis.

参与率 PR 使用公式 (Σw)^2 / Σ(w^2)，表示权重分布的有效覆盖数量。
The participation ratio PR uses the formula (Σw)^2 / Σ(w^2) and indicates the effective coverage count of the weight distribution.

权重归一化为概率后，该公式与 1 / Σp_i^2 等价。
After the weights are normalized as probabilities, this formula is equivalent to 1 / Σp_i^2.

PR 不是意识耦合常数 C，也不是耦合强度 y。
PR is neither the consciousness coupling constant C nor the coupling strength y.

衰减函数在质量为零时使用 1/r，在质量大于零时使用 exp(-mr)/r。
The attenuation function uses 1/r at zero mass and exp(-mr)/r at positive mass.

这些数值都是无量纲演示数据，不是核力力程、粒子质量或生物信号测量值。
These values are dimensionless demonstration data, not nuclear-force ranges, particle masses, or biological signal measurements.

程序没有连接微针阵列、位移传感器、脑电设备或任何真实采集硬件。
The program does not connect to a microneedle array, displacement sensor, EEG device, or any real acquisition hardware.

如果以后接入真实数据，需要另行实现数据导入、采样率记录、电极阻抗检查、运动伪迹回归、零模型和跨被试验证。
Real-data integration would require separate implementations for data import, sampling-rate recording, electrode-impedance checks, motion-artifact regression, null models, and cross-subject validation.

四篇文章的来源链接如下。
The source links of the four articles are listed below.

01 意识数据流之意识的不可复制绝对定理
01 The Absolute Non-Replicability Theorem of Consciousness Data Streams
https://zhuanlan.zhihu.com/p/2061210519793579162

02 我即看见世界的一扇窗口
02 I Am a Window Through Which the World Is Seen
https://zhuanlan.zhihu.com/p/2116308287436203265

03 基于微针阵列与无坍缩量子旁路的微观震颤拓扑流形解析与映射系统
03 A Topological-Manifold Analysis and Mapping System for Micro-Tremors Based on a Microneedle Array and Collapse-Free Quantum Bypass
https://zhuanlan.zhihu.com/p/2116663900078981965

05 阿贝尔群的单一性及其在我微观意识量子模型的成立性分析与时空模型的分散问题全解
05 On the Singularity of Abelian Groups, Their Applicability to the Microscopic Consciousness Quantum Model, and the Dispersion Problem in the Spacetime Model
https://zhuanlan.zhihu.com/p/2119174090154042555
