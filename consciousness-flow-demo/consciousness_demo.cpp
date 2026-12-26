/*
 * 意识数据流示意演示模型 v0.3
 * 对应文章：
 *   01 意识的不可复制绝对定理
 *   02 我即看见世界的一扇窗口
 *   03 微针阵列与无坍缩量子旁路映射系统
 *   05 阿贝尔群单一性与微观意识模型
 *
 * 说明：这是运行在普通计算机上的经典信息流程模型。
 * 它用矩阵、哈希链、低通滤波、图论指标和衰减函数做结构类比，
 * 不是量子场模拟，不是硬件实测，也不能证明意识理论本身成立。
 * 编译环境：Dev-C++ / Red Panda C++，C++11。
 */

#if defined(_WIN32)
#include <windows.h>
#endif

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

static const double PI = acos(-1.0);

static void setupConsole() {
#if defined(_WIN32)
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
}

static void printTitle(const string& text) {
    cout << "\n";
    cout << "------------------------------------------------------------\n";
    cout << text << "\n";
    cout << "------------------------------------------------------------\n";
}

static uint64_t hash64(const string& text) {
    uint64_t h = 1469598103934665603ULL;
    for (size_t i = 0; i < text.size(); ++i) {
        h ^= static_cast<unsigned char>(text[i]);
        h *= 1099511628211ULL;
    }
    return h;
}

static string hex64(uint64_t value) {
    ostringstream out;
    out << hex << setw(16) << setfill('0') << value;
    return out.str();
}

static double eventDelta(const string& name) {
    if (name == "看见") return 0.30;
    if (name == "理解") return 0.50;
    if (name == "回忆") return 0.10;
    if (name == "观测记录") return -0.20;
    if (name == "遗忘") return -0.40;
    return 0.05;
}

/* ---------------- 1. 算子顺序敏感性 ---------------- */

typedef array<array<double, 2>, 2> Matrix2;

static Matrix2 multiply2(const Matrix2& a, const Matrix2& b) {
    Matrix2 r;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            r[i][j] = 0.0;
            for (int k = 0; k < 2; ++k) {
                r[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return r;
}

static void printMatrix(const Matrix2& m) {
    cout << fixed << setprecision(3);
    cout << "[" << setw(7) << m[0][0] << setw(7) << m[0][1] << " ]\n";
    cout << "[" << setw(7) << m[1][0] << setw(7) << m[1][1] << " ]\n";
}

static bool sameMatrix(const Matrix2& a, const Matrix2& b) {
    const double eps = 1e-9;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (fabs(a[i][j] - b[i][j]) > eps) return false;
        }
    }
    return true;
}

/* ---------------- 2. 逻辑事件流、快照和重建 ---------------- */

struct FlowEvent {
    int seq;
    string name;
    double energy;
    uint64_t previousHash;
    uint64_t selfHash;
};

class FlowStream {
private:
    int seq_;
    double energy_;
    uint64_t rootHash_;
    vector<FlowEvent> events_;

    static uint64_t calculateHash(int seq,
                                  const string& name,
                                  double energy,
                                  uint64_t previousHash) {
        ostringstream payload;
        payload << seq << "|" << name << "|"
                << fixed << setprecision(6) << energy << "|"
                << hex64(previousHash);
        return hash64(payload.str());
    }

public:
    FlowStream() : seq_(0), energy_(0.0), rootHash_(0) {}

    uint64_t apply(const string& name) {
        ++seq_;
        energy_ += eventDelta(name);
        uint64_t selfHash = calculateHash(seq_, name, energy_, rootHash_);
        FlowEvent e;
        e.seq = seq_;
        e.name = name;
        e.energy = energy_;
        e.previousHash = rootHash_;
        e.selfHash = selfHash;
        events_.push_back(e);
        rootHash_ = selfHash;
        return rootHash_;
    }

    int sequence() const { return seq_; }
    double energy() const { return energy_; }
    uint64_t root() const { return rootHash_; }
    size_t eventCount() const { return events_.size(); }

    bool verifyChain() const {
        uint64_t previous = 0;
        for (size_t i = 0; i < events_.size(); ++i) {
            const FlowEvent& e = events_[i];
            if (e.previousHash != previous) return false;
            uint64_t expected = calculateHash(e.seq, e.name, e.energy, e.previousHash);
            if (e.selfHash != expected) return false;
            previous = e.selfHash;
        }
        return previous == rootHash_;
    }

    double replayedEnergy() const {
        double total = 0.0;
        for (size_t i = 0; i < events_.size(); ++i) {
            total += eventDelta(events_[i].name);
        }
        return total;
    }

    uint64_t replayedRoot() const {
        int seq = 0;
        double energy = 0.0;
        uint64_t previous = 0;
        for (size_t i = 0; i < events_.size(); ++i) {
            const FlowEvent& e = events_[i];
            ++seq;
            energy += eventDelta(e.name);
            previous = calculateHash(seq, e.name, energy, previous);
        }
        return previous;
    }
};

struct Snapshot {
    int seq;
    double energy;
    uint64_t rootHash;
    string tag;
};

static Snapshot takeSnapshot(const FlowStream& flow, const string& tag) {
    Snapshot s;
    s.seq = flow.sequence();
    s.energy = flow.energy();
    s.rootHash = flow.root();
    s.tag = tag;
    return s;
}

/* ---------------- 3. 感知滤波比喻 ---------------- */

struct FilterReport {
    double rawVariance;
    double filteredVariance;
    double residualEnergy;
    double slowCorrelation;
};

static FilterReport runLowPassFilter(double alpha) {
    const int n = 72;
    vector<double> slow(n), raw(n), filtered(n);

    for (int i = 0; i < n; ++i) {
        slow[i] = 0.80 * sin(2.0 * PI * i / 24.0);
        double fastWave = 0.35 * sin(2.0 * PI * i / 3.0);
        double deterministicNoise = 0.12 * sin(i * 12.9898);
        raw[i] = slow[i] + fastWave + deterministicNoise;
    }

    filtered[0] = raw[0];
    for (int i = 1; i < n; ++i) {
        filtered[i] = alpha * raw[i] + (1.0 - alpha) * filtered[i - 1];
    }

    double meanRaw = accumulate(raw.begin(), raw.end(), 0.0) / n;
    double meanFiltered = accumulate(filtered.begin(), filtered.end(), 0.0) / n;
    double meanSlow = accumulate(slow.begin(), slow.end(), 0.0) / n;

    double varRaw = 0.0, varFiltered = 0.0, residual = 0.0;
    double cov = 0.0, varY = 0.0, varS = 0.0;

    for (int i = 0; i < n; ++i) {
        varRaw += (raw[i] - meanRaw) * (raw[i] - meanRaw);
        varFiltered += (filtered[i] - meanFiltered) * (filtered[i] - meanFiltered);
        double diff = raw[i] - filtered[i];
        residual += diff * diff;

        double dy = filtered[i] - meanFiltered;
        double ds = slow[i] - meanSlow;
        cov += dy * ds;
        varY += dy * dy;
        varS += ds * ds;
    }

    FilterReport r;
    r.rawVariance = varRaw / n;
    r.filteredVariance = varFiltered / n;
    r.residualEnergy = residual / n;
    r.slowCorrelation = cov / sqrt(varY * varS);
    return r;
}

/* ---------------- 4. 图代理指标 ---------------- */

class DSU {
private:
    vector<int> parent_;
    vector<int> size_;

public:
    explicit DSU(int n) : parent_(n), size_(n, 1) {
        iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        if (parent_[x] == x) return x;
        parent_[x] = find(parent_[x]);
        return parent_[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        return true;
    }

    int components() {
        int count = 0;
        for (size_t i = 0; i < parent_.size(); ++i) {
            if (find(static_cast<int>(i)) == static_cast<int>(i)) ++count;
        }
        return count;
    }
};

struct GraphEdge {
    int u;
    int v;
    double distance;
};

static int cycleRank(int vertexCount, int edgeCount, int componentCount) {
    return edgeCount - vertexCount + componentCount;
}

static double participationRatio(const vector<double>& weights) {
    double sum = 0.0;
    double squareSum = 0.0;
    for (size_t i = 0; i < weights.size(); ++i) {
        sum += weights[i];
        squareSum += weights[i] * weights[i];
    }
    if (squareSum <= 1e-12) return 0.0;
    return sum * sum / squareSum;
}

/* ---------------- 5. 耦合层级衰减 ---------------- */

static double massFromCoupling(double y, double vev) {
    return y * vev / sqrt(2.0);
}

static double couplingStrength(double distance, double mass) {
    if (distance <= 1e-9) return 0.0;
    if (mass <= 1e-9) return 1.0 / distance;
    return exp(-mass * distance) / distance;
}

/* ---------------- 演示章节 ---------------- */

static void demoOperatorOrder() {
    printTitle("一、算子顺序敏感性：AB 不等于 BA");

    Matrix2 shearX;
    shearX[0][0] = 1; shearX[0][1] = 1;
    shearX[1][0] = 0; shearX[1][1] = 1;

    Matrix2 shearY;
    shearY[0][0] = 1; shearY[0][1] = 0;
    shearY[1][0] = 1; shearY[1][1] = 1;

    Matrix2 xy = multiply2(shearX, shearY);
    Matrix2 yx = multiply2(shearY, shearX);

    cout << "先 X 后 Y 的变换结果 XY：\n";
    printMatrix(xy);
    cout << "先 Y 后 X 的变换结果 YX：\n";
    printMatrix(yx);
    cout << "矩阵是否相同：" << (sameMatrix(xy, yx) ? "相同" : "不同") << "\n";
    cout << "边界：这是算子不可交换性，不是弯曲空间中的和乐或环路路径依赖计算。\n";
}

static void demoSnapshotRebuild() {
    printTitle("二、投影取不到时，从逻辑事件序列重建");

    FlowStream flow;
    flow.apply("看见");
    flow.apply("理解");

    Snapshot saved = takeSnapshot(flow, "理解后的第二帧");
    uint64_t savedRoot = saved.rootHash;

    flow.apply("回忆");
    flow.apply("遗忘");

    bool projectionAvailable = true;
    projectionAvailable = false;

    double rebuiltEnergy = flow.replayedEnergy();
    uint64_t rebuiltRoot = flow.replayedRoot();
    bool energyMatches = fabs(rebuiltEnergy - flow.energy()) < 1e-9;
    bool rootMatches = rebuiltRoot == flow.root();

    cout << fixed << setprecision(2);
    cout << "旧快照[" << saved.tag << "] 序号=" << saved.seq
         << "，状态值=" << saved.energy
         << "，哈希=" << hex64(saved.rootHash) << "\n";
    cout << "当前事件流 序号=" << flow.sequence()
         << "，状态值=" << flow.energy()
         << "，哈希=" << hex64(flow.root()) << "\n";
    cout << "模拟取回中断后，当前投影缓存是否可用："
         << (projectionAvailable ? "可用" : "不可用") << "\n";
    cout << "程序内事件记录：保留；当前投影缓存：中断后等待重建。\n";
    cout << "但事件数量仍为：" << flow.eventCount() << "，事件链校验："
         << (flow.verifyChain() ? "通过" : "失败") << "\n";
    cout << "边界：事件链可重放只说明这个经典记录模型可恢复状态；\n";
    cout << "它不能证明文章所说的无衰减本体或全局纠缠真实守恒。\n";
    cout << "按逻辑顺序重放后状态值=" << rebuiltEnergy
         << "，哈希=" << hex64(rebuiltRoot) << "\n";
    cout << "重建是否匹配当前流："
         << ((energyMatches && rootMatches) ? "匹配" : "不匹配") << "\n";
    cout << "这里的序号是逻辑先后，不是物理时间戳。若事件序列也被删除，\n";
    cout << "程序演示的就是记录删除，不再是“取回路径中断”的失忆类比。\n";

    FlowStream orderA;
    orderA.apply("看见");
    orderA.apply("理解");
    FlowStream orderB;
    orderB.apply("理解");
    orderB.apply("看见");
    cout << "顺序留痕哈希，看见→理解：" << hex64(orderA.root()) << "\n";
    cout << "顺序留痕哈希，理解→看见：" << hex64(orderB.root()) << "\n";
    cout << "哈希链演示的是顺序绑定、单向校验和防篡改；它不是不可交换算子。\n";
}

static void demoObserverFilter() {
    printTitle("三、感知滤波比喻：保留慢趋势，降低高频波动");

    FilterReport report = runLowPassFilter(0.18);

    cout << fixed << setprecision(3);
    cout << "原始信号方差：" << report.rawVariance << "\n";
    cout << "滤波后方差：" << report.filteredVariance << "\n";
    cout << "高频残差能量：" << report.residualEnergy << "\n";
    cout << "滤波结果与慢趋势相关系数：" << report.slowCorrelation << "\n";
    cout << "边界：低通处理的是信号随样本序号变化的频率成分，\n";
    cout << "不能用它的时间常数直接推导第五部分的空间耦合力程。\n";
    cout << "滤波系数 0.18 只是演示参数，不是“黄金绝对率”的数值解。\n";
}

static void demoIndexAndRecord() {
    printTitle("四、文本索引、只读检索和观测记录");

    FlowStream memory;
    memory.apply("看见");
    memory.apply("理解");
    memory.apply("归档到识海");

    uint64_t beforeRecall = memory.root();
    vector<string> archive;
    archive.push_back("01 不可复制绝对定理");
    archive.push_back("02 我即看见世界的一扇窗口");
    archive.push_back("03 微针阵列映射系统");
    archive.push_back("05 阿贝尔群与耦合层级");

    auto searchArchive = [&](const string& cue) {
        vector<string> hits;
        if (cue.empty()) return hits;
        for (size_t i = 0; i < archive.size(); ++i) {
            if (archive[i].find(cue) != string::npos) {
                hits.push_back(archive[i]);
            }
        }
        return hits;
    };

    vector<string> missed = searchArchive("无关环境噪声");
    vector<string> hits = searchArchive("窗口");
    uint64_t afterRecall = memory.root();

    cout << "无效线索命中数量：" << missed.size() << "\n";
    cout << "有效线索“窗口”命中：\n";
    for (size_t i = 0; i < hits.size(); ++i) cout << "  - " << hits[i] << "\n";
    cout << "检索前后链哈希是否不变："
         << (beforeRecall == afterRecall ? "不变" : "发生变化") << "\n";
    cout << "关键词匹配只是文本索引原型，不等同于神经回忆或投影重建机制。\n";
    cout << "原文把回忆写成信息熵抓取、旧连结重连和吸引子重构；本程序没有实现这些机制。\n";

    memory.apply("观测记录");
    cout << "追加一次观测记录后，事件链哈希变为：" << hex64(memory.root()) << "\n";
    cout << "这里只模拟写入留痕，不模拟量子叠加态坍缩或测量对状态的物理改变。\n";
}

static void demoTopologyAndCoupling() {
    printTitle("五、图代理指标与耦合层级");

    vector<GraphEdge> edges;
    edges.push_back({0, 1, 0.4});
    edges.push_back({1, 2, 0.7});
    edges.push_back({2, 3, 1.1});
    edges.push_back({3, 4, 1.4});
    edges.push_back({4, 5, 1.8});
    edges.push_back({1, 4, 2.2});
    edges.push_back({0, 5, 2.8});

    sort(edges.begin(), edges.end(), [](const GraphEdge& a, const GraphEdge& b) {
        return a.distance < b.distance;
    });

    vector<double> thresholds;
    thresholds.push_back(0.8);
    thresholds.push_back(1.5);
    thresholds.push_back(2.3);
    thresholds.push_back(3.0);

    cout << "按距离阈值逐步连边。β0 是连通分量数，图圈秩是 E-V+C：\n";
    cout << "阈值    边数    β0    圈秩\n";

    for (size_t t = 0; t < thresholds.size(); ++t) {
        DSU dsu(6);
        int usedEdges = 0;
        for (size_t i = 0; i < edges.size(); ++i) {
            if (edges[i].distance <= thresholds[t]) {
                dsu.unite(edges[i].u, edges[i].v);
                ++usedEdges;
            }
        }
        int components = dsu.components();
        int rank = cycleRank(6, usedEdges, components);
        cout << fixed << setprecision(1)
             << setw(5) << thresholds[t]
             << setw(7) << usedEdges
             << setw(6) << components
             << setw(6) << rank << "\n";
    }

    vector<double> channels;
    channels.push_back(0.90);
    channels.push_back(0.65);
    channels.push_back(0.40);
    channels.push_back(0.30);
    channels.push_back(0.20);

    cout << fixed << setprecision(3);
    cout << "参与率 PR = " << participationRatio(channels)
         << "，表示权重分布的有效覆盖数量，不是耦合常数 C 或 y。\n";
    cout << "图圈秩只是一维图上的第一同调代理，不能替代完整持续同调。\n";

    const double vev = sqrt(2.0);
    vector<double> couplings;
    couplings.push_back(0.0);
    couplings.push_back(0.25);
    couplings.push_back(0.50);
    couplings.push_back(1.00);

    cout << "\n逻辑先后：y=0 时 m=0，静态解为 1/r；y 非零后才出现 exp(-mr)/r 衰减项。\n";
    cout << "原文把层级叙述为长程基底、弱耦合投影界面和强耦合局部绑定，\n";
    cout << "但没有给出 y_n 的递推公式；下面的离散取值只是演示采样，不是实验阈值。\n";
    cout << "归一化关系 m = y*v/sqrt(2)，本演示取 v=sqrt(2)，因此数值上 m=y。\n";
    cout << "  y     m    lambda   r=1     r=2     r=3\n";

    vector<double> distances;
    distances.push_back(1.0);
    distances.push_back(2.0);
    distances.push_back(3.0);

    for (size_t i = 0; i < couplings.size(); ++i) {
        double y = couplings[i];
        double m = massFromCoupling(y, vev);
        cout << fixed << setprecision(2)
             << setw(5) << y << setw(6) << m;
        if (m <= 1e-9) {
            cout << setw(9) << "inf";
        } else {
            cout << setw(9) << 1.0 / m;
        }
        for (size_t j = 0; j < distances.size(); ++j) {
            double r = distances[j];
            cout << setw(9) << couplingStrength(r, m);
        }
        cout << "\n";
    }
    cout << "这些都是无量纲演示值，不是核力力程、粒子质量或生物信号测量值。\n";
}

static void demoBoundary() {
    printTitle("六、这个演示能说明什么，不能说明什么");
    cout << "能展示的内容：\n";
    cout << "  1. 耦合强度变化后，归一化质量、力程和衰减曲线如何变化。\n";
    cout << "  2. 投影快照不可用时，只要逻辑事件序列还在，就可以重放重建。\n";
    cout << "  3. 算子顺序会改变经典矩阵结果，哈希链可以给事件顺序留痕。\n";
    cout << "  4. 低通窗口可以作为感知过滤的信号处理类比。\n";
    cout << "  5. 文本索引读取和观测记录写入可以分开建模。\n";
    cout << "  6. 连通分量、图圈秩和参与率可以作为后续数据程序的接口原型。\n\n";

    cout << "不能宣称的内容：\n";
    cout << "  - 不能证明量子不可克隆、量子相干意识或文章中的物理模型。\n";
    cout << "  - 不能把定性耦合层级冒充成已有递推公式、粒子质量或实验阈值。\n";
    cout << "  - 不能把事件链可重放冒充成意识本体守恒的物理证明。\n";
    cout << "  - 不能把逻辑序号当成物理时间，也不能把归一化滑块当成实验参数。\n";
    cout << "  - 不能把关键词检索等同于神经回忆，不能把追加日志等同于量子测量。\n";
    cout << "  - 不能用图圈秩替代完整持续同调，不能用参与率替代耦合常数。\n";
    cout << "  - 不能替代微针阵列实验、真实数据采集、伦理审批和跨被试验证。\n";
}

int main() {
    setupConsole();

    cout << "意识数据流示意演示模型 v0.3\n";
    cout << "对应四篇文章的经典结构类比，不是量子模拟或硬件实测。\n";

    demoOperatorOrder();
    demoSnapshotRebuild();
    demoObserverFilter();
    demoIndexAndRecord();
    demoTopologyAndCoupling();
    demoBoundary();

    cout << "\n演示结束。\n";
    cout << "按回车键关闭窗口...";
    cin.get();
    return 0;
}
