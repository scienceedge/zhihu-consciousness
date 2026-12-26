意识数据流示意演示模型说明
Consciousness Data Stream Demonstration Model README

本程序依据“意识系列”四篇文章制作，只做经典信息结构的可视化示意。
This program is a classical information-structure demonstration based on the four consciousness-series articles.

它不是量子场模拟，也不是微针阵列硬件的实测结果。
It is neither a quantum-field simulation nor a measured result from a microneedle-array device.

程序不会证明文章中的物理猜想，只会把其中几个可编程的结构做成可运行的类比。
The program does not prove the physical hypotheses in the articles; it turns several programmable structures into runnable analogies.

对应源码文件是 consciousness_demo.cpp。
The corresponding source file is consciousness_demo.cpp.

consciousness_demo.exe 是用 Dev-C++ 自带的 32 位 MinGW g++ 9.2.0 静态编译的可执行文件。
consciousness_demo.exe is a static 32-bit executable built with MinGW g++ 9.2.0 bundled with Dev-C++.

consciousness_model.html 是无需编译的交互演示页，双击后会用浏览器打开。
consciousness_model.html is an interactive demo page that opens in a browser by double-clicking and does not require compilation.

如果双击 .cpp 后看到的是源码，请改为打开 HTML 页面或 exe。
If double-clicking the .cpp shows source code, open the HTML page or the exe instead.

在本机等待退出时，exe 的专用内存约为 2.0 MB，工作集约为 7.9 MB。
On this computer, the exe used about 2.0 MB of private memory and 7.9 MB of working set while waiting to exit.

使用 -Os 和 -s 重新编译后，exe 约为 1.05 MB。
After rebuilding with -Os and -s, the exe is about 1.05 MB.

如果需要重新编译，可以使用下面这条命令。
Use the command below to rebuild the program.

g++ -std=c++11 -Os -s -static -static-libgcc -static-libstdc++ consciousness_demo.cpp -o consciousness_demo.exe

在 Dev-C++ 中运行时，先打开 consciousness_demo.cpp。
To run it inside Dev-C++, first open consciousness_demo.cpp.

然后选择“编译并运行”，或使用 Dev-C++ 对应的编译运行快捷键。
Then choose “Compile & Run”, or use the corresponding compile-and-run shortcut in your Dev-C++ version.

源码保存为带 BOM 的 UTF-8，程序启动时会把 Windows 控制台代码页切换为 UTF-8。
The source is saved as UTF-8 with BOM, and the program switches the Windows console code page to UTF-8 at startup.

如果旧版控制台仍显示乱码，请使用 Windows Terminal，或手动执行 chcp 65001 后再运行。
If an older console still shows garbled text, use Windows Terminal, or run chcp 65001 before starting the program.

第一部分用两个矩阵演示动作顺序会改变结果。
The first part uses two matrices to show that the order of operations can change the result.

事件哈希链同时记录事件顺序，交换两个事件后会得到不同的链根哈希。
The event hash chain also records order, and swapping two events produces a different root hash.

这里的哈希链是历史连续性的经典类比，不是量子不可克隆定理的数学证明。
The hash chain is a classical analogy for historical continuity, not a mathematical proof of the quantum no-cloning theorem.

第二部分把状态快照和持续演化的事件流分开。
The second part distinguishes a state snapshot from the continuously evolving event stream.

快照保存某一时刻的序号、能量值和链根哈希，之后原事件流仍会继续变化。
A snapshot stores the sequence number, energy value, and root hash at one moment, while the original event stream continues to change afterward.

第三部分用一阶低通滤波器分离慢趋势和高频波动。
The third part uses a first-order low-pass filter to separate a slow trend from high-frequency fluctuations.

滤波系数 0.18 只是演示参数，不是从文章中测得或推导出的物理常数。
The filter coefficient 0.18 is only a demonstration parameter, not a measured or derived physical constant from the articles.

“黄金绝对率”是文章作者自定义的概念，目前没有给出可直接代入本程序的计算公式。
The “Golden Absolute Rate” is an author-coined concept, and the articles do not provide a formula that can be directly implemented in this program.

因此程序不会把某个黄金比例或滤波系数冒充成“黄金绝对率”的数值解。
Therefore, the program does not pretend that a golden ratio or filter coefficient is the numerical solution of the Golden Absolute Rate.

第四部分区分线索检索、只读回忆和写入式测量。
The fourth part distinguishes cue-based retrieval, read-only recall, and measurement that writes a new record.

无效线索不会命中归档内容，有效线索可以重新找到对应条目。
An irrelevant cue returns no archive match, while a valid cue can retrieve the corresponding entry.

检索成功或失败都不会改变事件链哈希，因为程序把回忆建模为局部读取。
Neither successful nor failed retrieval changes the event-chain hash, because recall is modeled as a local read operation.

加入一次测量记录后，程序会追加新事件并改变链根哈希。
When a measurement record is added, the program appends a new event and changes the root hash.

这只是信息读写层面的区分，不是对量子坍缩过程的数值求解。
This is only a read/write distinction at the information-operation level, not a numerical simulation of quantum collapse.

第五部分输出图的连通分量数、圈秩、参与率和衰减曲线。
The fifth part outputs the number of connected components, graph cycle rank, participation ratio, and attenuation curves.

β0 对应连通分量数量，本程序的 β1 是图的圈秩 E-V+C。
β0 corresponds to the number of connected components, and β1 in this program is the graph cycle rank E-V+C.

图的圈秩不能替代完整的持续同调计算，也不能替代高维单纯复形的贝蒂数分析。
Graph cycle rank cannot replace full persistent homology or Betti-number analysis of higher-dimensional simplicial complexes.

参与率 PR 用公式 (Σw)^2 / Σ(w^2) 计算，表示权重分布覆盖的有效通道数量。
The participation ratio PR is calculated as (Σw)^2 / Σ(w^2), indicating the effective number of channels covered by the weight distribution.

衰减部分在质量参数为零时使用 1/r，在质量参数大于零时使用 exp(-mr)/r。
For attenuation, the program uses 1/r when the mass parameter is zero and exp(-mr)/r when the mass parameter is positive.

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

当前文件列表如下。
The current file list is as follows.

consciousness_demo.cpp：C++11 源码。
consciousness_demo.cpp: C++11 source code.

consciousness_demo.exe：Windows 静态可执行文件。
consciousness_demo.exe: static Windows executable.

consciousness_model.html：可直接双击打开的交互网页。
consciousness_model.html: interactive web page that can be opened by double-clicking.

README_bilingual.txt：本中英双语说明。
README_bilingual.txt: this bilingual Chinese-English README.
