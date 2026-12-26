量子颜色分类器说明文档
Quantum Color Classifier README

本项目是原创代码，没有复制任何量子计算仓库或颜色识别项目。
This project contains original code and does not copy any quantum-computing or color-recognition repository.

这里的“量子”指真实写出的量子状态模拟逻辑，不是宣传词。
The word “quantum” here refers to real quantum-state simulation logic, not a marketing label.

程序用长度为 8 的复数向量表示三个量子比特的状态。
The program represents a three-qubit state with a complex vector of length 8.

每个 RGB 通道先归一化到 0 到 1，再映射成 Ry 旋转角度。
Each RGB channel is normalized to 0–1 and mapped to an Ry rotation angle.

Rz 门给通道加入相位，三个 CNOT 门形成量子位之间的关联。
Rz gates add channel phases, and three CNOT gates create correlations among the qubits.

分类时计算输入颜色状态和颜色原型状态之间的保真度。
For classification, the program computes fidelity between the input color state and each prototype state.

保真度平方作为量子核分数，再通过 softmax 转成百分比支持度。
Squared fidelity is used as a quantum-kernel score and converted into percentage support with softmax.

程序同时保留一条经典颜色距离路径。
The program also keeps a classical color-distance path.

经典路径使用带 RGB 通道权重的距离，并输出独立百分比。
The classical path uses a weighted RGB distance and produces its own percentage.

双向校验的第一层，是比较量子路径和经典路径的第一名是否一致。
The first layer of bidirectional verification checks whether the quantum and classical paths choose the same leading label.

如果两条路径不一致，最终置信度会被降权，并把校验状态标成 review。
If the two paths disagree, the final confidence is penalized and the check status is marked “review”.

双向校验的第二层，是把旋转编码后的测量概率反解回 RGB。
The second layer decodes measurement probabilities from the rotation encoder back into RGB.

反解颜色和原始颜色的平均绝对误差用于检查编码实现。
The mean absolute error between decoded and original RGB checks the encoding implementation.

未知颜色不会被强行说成某个确定类别。
An uncertain color is not forced into a confident category.

当融合置信度、类别间距或熵达到拒识条件时，结果会标记为“未知颜色”。
When fused confidence, class margin, or entropy meets rejection rules, the result is marked as “unknown”.

JSON 中同时给出 top_confidence_percent 和 unknown_percent。
The JSON output includes both top_confidence_percent and unknown_percent.

unknown_percent 是由熵、置信度缺口和路径分歧组成的拒识分数。
unknown_percent is a rejection score formed from entropy, confidence gap, and path disagreement.

它不是经过大规模标注数据集校准的真实概率，文档不把它包装成概率保证。
It is not a calibrated probability from a large labeled dataset, and this document does not present it as a probability guarantee.

图像模式会先把图片转成 RGB，再计算平均色和量化主色。
Image mode converts an image to RGB and computes both its average color and quantized dominant color.

命令行结果会直接显示平均色和量化主色，JSON 中也保留这两个字段。
The command-line output shows both colors, and the JSON output keeps the same fields.

程序同时支持 8 位和 16 位整数 RGB 通道。
The program supports both 8-bit and 16-bit integer RGB channels.

8 位模式每通道有 256 级，可表示的 RGB 总数是 256³，也就是 16,777,216 种。
In 8-bit mode, each channel has 256 levels, giving 256³, or 16,777,216, possible RGB values.

16 位模式每通道有 65,536 级，可表示的 RGB 总数是 65,536³，也就是 281,474,976,710,656 种。
In 16-bit mode, each channel has 65,536 levels, giving 65,536³, or 281,474,976,710,656, possible RGB values.

当 RGB 输入中出现大于 255 的通道值，或 HEX 使用每通道四个十六进制字符时，程序会自动按 16 位解析。
The program automatically uses 16-bit parsing when an RGB channel exceeds 255 or when HEX uses four hexadecimal characters per channel.

也可以用 --bits 8 或 --bits 16 明确指定输入位深。
The input depth can also be forced with --bits 8 or --bits 16.

普通图片模式仍会通过 Pillow 转成 8 位 RGB，不能从现有的普通 JPG 或 PNG 中自动得到真正的 16 位颜色。
Ordinary image mode still converts images to 8-bit RGB through Pillow and cannot automatically recover true 16-bit color from ordinary JPG or PNG files.

16 位能力主要面向高位深数值、16 位 HEX，以及后续接入的高位深图像数据源。
The 16-bit capability is mainly for high-depth numeric input, 16-bit HEX, and future high-depth image sources.

置信度是类别支持率，不是可表示颜色总数；提高位深不会直接提高分类置信度。
Confidence is category support, not the total number of representable colors; increasing bit depth does not directly increase classification confidence.

把命名颜色从 11 类扩展到 40 类，增加的是输出标签，不会改变固定位深下的颜色空间总数。
Expanding the named labels from 11 to 40 adds output categories but does not change the total color space at a fixed bit depth.

40 是最终命名类别数；“未知颜色”是置信度不足时的拒识结果，不是第 41 个具体颜色。
Forty is the number of named output categories; “unknown” is a rejection result for low confidence, not a forty-first concrete color.

JSON 中的 measurable_rgb_colors 会按当前输入位深报告 16,777,216 或 281,474,976,710,656，named_label_count 固定报告 40。
The JSON field measurable_rgb_colors reports 16,777,216 or 281,474,976,710,656 according to the input depth, while named_label_count always reports 40.

本项目的核心不是环境光检测，也不是简单的 RGB 对波长映射。
The core of this project is not ambient-light detection or a simple RGB-to-wavelength mapping.

环境光指照明条件；波长、频率和光谱描述光的物理组成，RGB 是三通道颜色编码，未绑定 sRGB 等色彩空间时，同一组数值的显示效果会依赖设备，它不是波长单位。
Ambient light refers to illumination; wavelength, frequency, and spectrum describe the physical composition of light, while RGB is a three-channel color encoding whose appearance depends on the device unless a color space such as sRGB is specified; it is not a wavelength unit.

程序实际处理的是 RGB 数值到三量子比特状态向量的编码、量子态保真度比较、经典距离校验和旋转编码回读。
The program actually performs RGB-to-three-qubit-state-vector encoding, quantum-state fidelity comparison, classical-distance verification, and rotation-codec readback.

在离散位深与双精度浮点范围内，这套编码可以做到可复现的超精确回读；“超精确”仅指模拟器内的数值一致性，不指环境光测量精度，也不指真实量子硬件的测量精度。
Within the discrete bit depth and double-precision floating-point range, this encoding provides reproducible ultra-precise readback; “ultra-precise” only means numerical consistency inside the simulator, not ambient-light measurement accuracy or real quantum-hardware measurement precision.

图像识别需要可选依赖 Pillow；只识别十六进制或 RGB 时不需要第三方库。
Image recognition requires the optional Pillow dependency; hexadecimal and RGB input need no third-party package.

运行自测：python quantum_color_classifier.py --self-test
Run the self-test with: python quantum_color_classifier.py --self-test

识别十六进制颜色：python quantum_color_classifier.py --hex D62728
Classify a hexadecimal color: python quantum_color_classifier.py --hex D62728

识别 RGB 颜色：python quantum_color_classifier.py --rgb 214,39,40
Classify an RGB color: python quantum_color_classifier.py --rgb 214,39,40

识别 16 位 RGB 颜色：python quantum_color_classifier.py --rgb 54998,44975,14135 --bits 16
Classify a 16-bit RGB color: python quantum_color_classifier.py --rgb 54998,44975,14135 --bits 16

识别 16 位 HEX 颜色：python quantum_color_classifier.py --hex D6D6AFAF3737
Classify a 16-bit HEX color: python quantum_color_classifier.py --hex D6D6AFAF3737

识别图片主色：python quantum_color_classifier.py --image test.jpg
Classify the dominant color of an image: python quantum_color_classifier.py --image test.jpg

输出机器可读 JSON：在命令末尾加 --json
Append --json for machine-readable JSON output.

当前版本内置 40 个常用命名颜色：红、橙、黄、绿、青、蓝、紫、粉、黑、白、灰、深红、酒红、砖红、珊瑚橙、橙红、琥珀、金色、米色、棕色、咖啡、卡其、橄榄绿、青柠绿、墨绿、青绿、天蓝、浅蓝、藏青、靛蓝、蓝紫、深紫、洋红、玫瑰红、桃粉、浅粉、银色、炭灰、象牙白和薄荷绿。
The current version includes 40 common named colors: red, orange, yellow, green, cyan, blue, purple, pink, black, white, gray, dark red, wine red, brick red, coral, orange red, amber, gold, beige, brown, coffee brown, khaki, olive green, lime green, dark green, teal, sky blue, light blue, navy blue, indigo, violet, dark purple, magenta, rose red, peach pink, light pink, silver, charcoal, ivory, and mint green.

这是一台经典计算机上的量子线路模拟器，没有连接真实量子处理器。
This is a quantum-circuit simulator on a classical computer; it is not connected to real quantum hardware.

它的价值是过程可检查、公式可运行、结果可复现，而不是声称已经获得量子优势。
Its value is an inspectable process, runnable formulas, and reproducible results—not a claim of quantum advantage.

后续这个项目的新文件都放在 quantum-color-classifier 文件夹中，除非另有说明。
Future files for this project should be placed in the quantum-color-classifier folder unless otherwise requested.

不支持索尼电视四色补色DLC。
