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

一张压缩图片可能包含数万个精确 RGB 值；这和程序内置的命名颜色类别数不是同一个概念。
A compressed image can contain tens of thousands of exact RGB values; this is different from the number of named categories built into the program.

图像识别需要可选依赖 Pillow；只识别十六进制或 RGB 时不需要第三方库。
Image recognition requires the optional Pillow dependency; hexadecimal and RGB input need no third-party package.

运行自测：python quantum_color_classifier.py --self-test
Run the self-test with: python quantum_color_classifier.py --self-test

识别十六进制颜色：python quantum_color_classifier.py --hex D62728
Classify a hexadecimal color: python quantum_color_classifier.py --hex D62728

识别 RGB 颜色：python quantum_color_classifier.py --rgb 214,39,40
Classify an RGB color: python quantum_color_classifier.py --rgb 214,39,40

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
