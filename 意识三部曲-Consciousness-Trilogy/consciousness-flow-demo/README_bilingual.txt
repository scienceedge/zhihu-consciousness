意识数据流示意演示模型说明（2026-12-27 网页与控制台修订版）
Consciousness Data Stream Demonstration Model README (2026-12-27 Web and Console Revision)

2026-12-31 网页版先更新到 v0.6：第 05 篇改用最新完整标题，输入“发散”等标题词可以在“索引与记录”页命中；耦合页按第 05 篇 2026-12-30 修订补充“本体是无衰减的真空数据信息流、φ∝1/r 只是 m=0 端类比”的说明。同日继续更新到 v0.7：新增“7 发散问题”标签，按第十二节原文区分块宇宙、流形场论和 4D 快照，用短距离、长距离、递归自指、度量漂移四类对照和定性适用域条带呈现“逐层截断”；边界页同步注明它不是定量计算。

On 2026-12-31 the web page was first updated to v0.6: the fifth entry now uses its latest full title, title keywords such as “divergence” can be found on the “Index and Records” tab, and the coupling page adds the 2026-12-30 clarification that the ontological basis is a lossless vacuum data stream and φ∝1/r is only an m=0 analogy. It was then updated to v0.7 the same day: a new “7 Divergence” tab follows section 12, distinguishing the block universe, manifold field theory, and 4D snapshot, with four comparisons (UV, IR, recursive self-reference, metric drift) and a qualitative scope bar showing layer-by-layer cutoff; the Boundaries page notes that this is not a quantitative calculation.

本程序依据“意识系列”四篇文章制作，只做经典信息结构的可视化示意。
This program is a classical information-structure demonstration based on the four consciousness-series articles.

它不是量子场模拟，也不是微针阵列硬件的实测结果。
It is neither a quantum-field simulation nor a measured result from a microneedle-array device.

程序不会证明文章中的物理猜想，只会把其中几个可编程的结构做成可运行的类比。
The program does not prove the physical hypotheses in the articles; it turns several programmable structures into runnable analogies.

2026-12-27 网页修订版把“上帝海洋”加为第一个标签，用二维涨落场和低通观测结果对应滤波前的原始数据流；网页标签顺序为上帝海洋、两个核心机制、顺序与哈希、感知滤波、索引与记录、采集包与拓扑、发散问题、边界；“发散问题”是 2026-12-31 v0.7 按第 05 篇第十二节新增的。

The 2026-12-27 web revision adds “God’s Ocean” as the first tab, using a two-dimensional fluctuation field and its low-pass observation to represent the raw data flow before filtering. The web tabs are God’s Ocean, Core Mechanisms, Order and Hash, Perceptual Filtering, Index and Records, Packets and Topology, Divergence, and Boundaries; Divergence was added in v0.7 on 2026-12-31 according to section 12 of the fifth article.

2026-12-27 控制台修订版从会话记录恢复的 v0.4 计算源码重新编译，保留模拟采集包检查和滤波残差说明；控制台仍是线性文本输出，不包含网页里的二维海洋动画。
The 2026-12-27 console revision was rebuilt from the recovered v0.4 calculation source. It retains the simulated acquisition-packet checker and filter-residual wording, but remains linear text output and does not include the web page’s two-dimensional ocean animation.

v0.4 按第 03 篇结语加入最小模拟采集包检查器，并说明固定图指标不是从采集包计算出的持久同调。
Version 0.4 added a minimal simulated acquisition-packet checker according to the closing section of the third article and clarified that the fixed graph metrics are not persistent homology computed from acquisition packets.

v0.3 按第 05 篇原文修正质量公式，并在“两个核心机制”标签标出“波先于汤川”的逻辑先后、定性耦合层级，以及事件记录与投影缓存的区别。
Version 0.3 corrected the mass formula according to the fifth article and marked the logical priority of the wave over the Yukawa form, qualitative coupling levels, and the distinction between event records and projection cache in the “Core Mechanisms” tab.

其余模块保留为边界明确的类比，不再把不同数学性质混称为同一个证明。
The remaining modules are retained as clearly bounded analogies rather than being presented as proofs of the same mathematical property.

文件列表如下。
The file list is as follows.

consciousness_model.html 是 2026-12-27 网页修订版单文件交互页面，双击后会用浏览器打开。
consciousness_model.html is the 2026-12-27 revised single-file interactive web page and opens in a browser by double-clicking.

consciousness_demo.exe 是 2026-12-27 重新编译的 32 位 Windows 控制台演示程序，已静态链接运行库。
consciousness_demo.exe is the 32-bit Windows console demonstration program rebuilt on 2026-12-27 with statically linked runtime libraries.

本交付不包含 C++ 源文件，也不提供重新编译步骤。
This delivery does not include the C++ source file or rebuild instructions.

README_bilingual.txt 是本中英双语说明。
README_bilingual.txt is this bilingual Chinese-English README.

如果系统询问打开方式，请直接运行 exe，或用浏览器打开 HTML 页面。
If Windows asks how to open a file, run the exe directly or open the HTML page in a browser.

exe 运行到“按回车键关闭窗口”时，在本机测得专用内存约 1.95 MB、工作集约 7.80 MB、6 个线程和 116 个句柄。
When the exe was waiting at “press Enter to close” on this computer, it used about 1.95 MB of private memory, 7.80 MB of working set, 6 threads, and 116 handles.

exe 文件大小为 1,103,360 字节，约 1.05 MiB。
The exe file size is 1,103,360 bytes, approximately 1.05 MiB.

网页修订版包含四个画布和两个内联 SVG，没有外部网络资源；JavaScript 堆和 DOM 节点数会随浏览器与动画状态变化，不沿用旧版测量值。
The revised web page contains four canvases and two inline SVGs, with no external network resources. JavaScript heap and DOM-node counts vary with the browser and animation state, so older measurements are not reused.

这些数值会随操作系统、浏览器版本和窗口状态变化，不是最低配置保证。
These values vary with the operating system, browser version, and window state, and are not minimum-system requirements.

exe 启动时会把 Windows 控制台代码页切换为 UTF-8。
The exe switches the Windows console code page to UTF-8 at startup.

如果旧版控制台仍显示乱码，请使用 Windows Terminal，或手动执行 chcp 65001 后再运行。
If an older console still shows garbled text, use Windows Terminal, or run chcp 65001 before starting the program.

“两个核心机制”标签的耦合模块按第 05 篇原文使用 m = yv/√2，并取归一化真空期望值 v = √2，因此数值上 m = y。
The coupling module in the “Core Mechanisms” tab follows the fifth article with m = yv/√2 and uses the normalized vacuum expectation value v = √2, so numerically m = y.

y=0 时 m=0，静态解回到 φ∝1/r；y 非零后才出现 exp(-mr)/r 衰减项。
When y=0, m=0 and the static solution returns to φ∝1/r; the exp(-mr)/r attenuation term appears only for nonzero coupling.

页面用这个顺序表示“波先于汤川”的逻辑先后，不表示物理时间上的先后。
This order represents the logical priority of the wave over the Yukawa form, not a temporal sequence in physical time.

按第 05 篇 2026-12-30 修订，意识本体是无衰减的真空数据信息流，不与希格斯场耦合；φ∝1/r 是借用波动方程 m=0 端对“不衰减”的数学类比，类比不是等同，本体是流不是波。
According to the 2026-12-30 revision of the fifth article, the ontological basis of consciousness is a lossless vacuum data stream that does not couple to the Higgs field; φ∝1/r borrows the m=0 end of the wave equation as a mathematical analogy for “no attenuation.” The analogy is not an identity: the basis is a stream, not a wave.

力程显示为无量纲演示量 λ = 1/m；这里没有代入 ħ、c、fm 或真实粒子质量。
The displayed range is the dimensionless demonstration quantity λ = 1/m; ħ, c, femtometres, and real particle masses are not substituted here.

原文把层级叙述为长程基底、弱耦合投影界面和强耦合局部绑定，但没有给出 yₙ 的递推公式。
The article describes levels as a long-range base, weak-coupling projection interface, and strong-coupling local binding, but it does not provide a recurrence formula for yₙ.

因此网页档位和控制台采样值只是定性展示，不是离散耦合方程、实验阈值或粒子质量拟合。
Therefore, the web level bins and console sample values are qualitative displays, not a discrete coupling recurrence, experimental thresholds, or fitted particle masses.

“两个核心机制”标签的重建模块只清空当前投影缓存，不删除逻辑事件序列。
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

“上帝海洋”标签用二维场表示滤波前的涨落。左侧画布叠加缓慢波形、快速随机扰动和少量预设低频极点；右侧画布先做空间邻域平均，再做时间低通，用来显示快速扰动被压低后留下的结构。

The “God’s Ocean” tab uses a two-dimensional field to represent fluctuations before filtering. The left canvas combines slow waves, fast random perturbations, and a few preset low-frequency poles; the right canvas applies spatial neighborhood averaging followed by temporal low-pass filtering to show structures remaining after fast perturbations are suppressed.

涨落强度和时间低通系数都只是演示参数。金色区域来自程序预设并持续平滑的极点，不是从量子真空、脑电信号或真实传感器计算出的物理量。

The fluctuation strength and temporal low-pass coefficient are demonstration parameters only. Gold regions come from preset and continuously smoothed poles, not from quantum vacuum, EEG, or real sensor calculations.

这个标签和“感知滤波”标签使用相似的低通思想，但一个是二维空间场，一个是一维时间信号；两者的参数、方差和相关系数不能互相代入。

This tab and the “Perceptual Filtering” tab use a similar low-pass idea, but one is a two-dimensional spatial field and the other is a one-dimensional temporal signal; their parameters, variances, and correlations cannot be substituted for one another.

滤波模块对应第二篇文章中的观测过滤比喻，用一阶低通滤波分离慢趋势和快速波动。
The filter module corresponds to the observational-filtering analogy in the second article and uses a first-order low-pass filter to separate a slow trend from fast fluctuations.

原始信号减去低通输出得到的是滤波残差；它主要包含被压低的快速波动，也包含因果滤波的相位滞后误差，不能严格等同于高频功率。
The original signal minus the low-pass output is the filter residual; it mainly contains attenuated fast fluctuations but also includes phase-lag error from causal filtering, so it is not strictly equal to high-frequency power.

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

索引范围只有内置的四条文章标题，不是文章全文；2026-12-31 起第 05 篇使用最新全名，输入“发散”“汤川”等标题词可以命中该条。
The index covers only the four built-in article titles, not the full article text. Since 2026-12-31 the fifth entry uses its latest full title, so title keywords such as “divergence” or “Yukawa” match that entry.

第 05 篇把回忆写成信息熵抓取、旧连结重新对接和吸引子重构；本程序没有实现这套动力学。
The fifth article describes recall as information-entropy retrieval, reconnection of old links, and attractor reconstruction; this program does not implement that dynamics.

第 05 篇第十二节讨论的 4D 时空发散、递归发散和“快照不在发散清单上”已在“7 发散问题”标签按原文做成四类对照和定性适用域条带；网页不做重整化、圈图耦合跑动、玻尔兹曼大脑概率或真实力程数值计算，尺度条带不设刻度，“唯一的窗”是文章的公理设定而不是程序证明。
The section-12 arguments of the fifth article on 4D spacetime divergence, recursive divergence, and “snapshots are not on the divergence list” are organized in the “7 Divergence” tab as four comparisons and a qualitative scope bar. The page does not perform renormalization, running-coupling loop calculations, Boltzmann-brain probabilities, or real range calculations; the scale bar has no numeric ticks, and the “unique window” is an axiomatic premise of the article rather than a program proof.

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

参与率 PR 使用公式 (Σw)^2 / Σ(w^2)，计算对象是固定演示权重 (0.90, 0.65, 0.40, 0.30, 0.20)。
The participation ratio PR uses the formula (Σw)^2 / Σ(w^2) on the fixed demonstration weights (0.90, 0.65, 0.40, 0.30, 0.20).

它表示这组权重的有效覆盖数量，和六节点示意图没有数据派生关系。
It indicates the effective coverage count of this weight vector and is not derived from the six-node illustrative graph.

权重归一化为概率后，该公式与 1 / Σp_i^2 等价。
After the weights are normalized as probabilities, this formula is equivalent to 1 / Σp_i^2.

PR 不是意识耦合常数 C，也不是耦合强度 y。
PR is neither the consciousness coupling constant C nor the coupling strength y.

模拟采集包使用自拟字段：seq、rel_ms、dx_mm、dy_mm、z_kohm、emg_uv、temp_c、detached、phi_rad。
The simulated packets use the self-defined fields seq, rel_ms, dx_mm, dy_mm, z_kohm, emg_uv, temp_c, detached, and phi_rad.

这些字段只对应第 03 篇点名的采样序号、微位移、电极阻抗、肌电协变量、温度、脱落状态和相位线索。
These fields only correspond to the sample index, micro-displacement, electrode impedance, EMG covariate, temperature, detachment state, and phase clues named in the third article.

肌电单位 μV 和温度单位 °C 是常规工程标注；原文没有给出这两个字段的具体单位。
The EMG unit μV and temperature unit °C are conventional engineering labels; the article does not specify units for those two fields.

rel_ms 按演示采样率 8 kHz 换算；8 kHz 来自原文提到的可选过采样率，不代表本程序进行了真实硬件采集。
rel_ms is converted using the demonstration sampling rate of 8 kHz; this rate comes from an optional oversampling rate mentioned in the article and does not represent real hardware acquisition by this program.

具体 USB HID report ID、report bytes、usage page、DPI 标定、A/B 解码时序和芯片寄存器都依赖具体设备，原文没有定义，程序也没有模拟。
Device-specific USB HID report IDs, report bytes, usage pages, DPI calibration, A/B decoding timing, and chip registers are not defined in the article and are not simulated.

检查器计算位移 RMS、平均阻抗、相位锁定值 PLV 和位移 lag-1 自相关。
The checker computes displacement RMS, mean impedance, phase-locking value (PLV), and lag-1 autocorrelation of displacement.

这些结果由固定公式生成的模拟序列算出，只能称为“由模拟输入计算的代理指标”。
These results are calculated from a deterministic synthetic sequence and can only be called proxy metrics computed from simulated input.

PLV 和自相关不是意识耦合常数 C、时间纠缠熵 S_E(t)、灵魂信息质量 M_soul 或拓扑相变判据。
PLV and autocorrelation are not the consciousness coupling constant C, temporal entanglement entropy S_E(t), soul information mass M_soul, or a topological-transition criterion.

衰减函数在质量为零时使用 1/r，在质量大于零时使用 exp(-mr)/r。
The attenuation function uses 1/r at zero mass and exp(-mr)/r at positive mass.

这些数值都是无量纲演示数据，不是核力力程、粒子质量或生物信号测量值。
These values are dimensionless demonstration data, not nuclear-force ranges, particle masses, or biological signal measurements.

程序没有连接微针阵列、位移传感器、脑电设备或任何真实采集硬件，也没有解析真实 HID 数据包。
The program does not connect to a microneedle array, displacement sensor, EEG device, or any real acquisition hardware, and it does not parse real HID packets.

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

05 阿贝尔群的单一性及其在我微观意识量子模型的成立性分析与时空模型的发散问题全解
05 On the Singularity of Abelian Groups, Their Applicability to the Microscopic Consciousness Quantum Model, and the Divergence Problem in the Spacetime Model
https://zhuanlan.zhihu.com/p/2119174090154042555
