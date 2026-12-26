/*
 * 意识数据流示意演示模型 v0.1
 * 对应文章：
 *   01 意识的不可复制绝对定理
 *   02 我即看见世界的一扇窗口
 *   03 微针阵列与无坍缩量子旁路映射系统
 *   05 阿贝尔群单一性与微观意识模型
 *
 * 说明：这是一个运行在普通计算机上的经典信息流程模型。
 * 它用矩阵、哈希链、低通滤波、图论指标和衰减函数做“结构类比”，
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

/* ---------------- 1. 非交换路径：AB 不等于 BA ---------------- */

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

/* ---------------- 2. 状态快照与单向意识流 ---------------- */

struct FlowEvent {
    int seq;
    string name;
    double energy;
    uint64_t previousHash;
    uint64_t selfHash;
};

static double eventDelta(const string& name) {
    if (name == "看见") return 0.30;
    if (name == "理解") return 0.50;
    if (name == "回忆") return 0.10;
    if (name == "测量") return -0.20;
    if (name == "遗忘") return -0.40;
    return 0.05;
}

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

/* ---------------- 3. 低通观测窗口 ---------------- */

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

/* ---------------- 4. 图拓扑代理指标 ---------------- */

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

static double couplingStrength(double distance, double mass) {
    if (distance <= 1e-9) return 0.0;
    if (mass <= 1e-9) return 1.0 / distance;
    return exp(-mass * distance) / distance;
}

/* ---------------- 演示章节 ---------------- */

static void demoNonCommutativePath() {
    printTitle("一、路径依赖：同样两个动作，顺序不同结果不同");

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

    FlowStream firstOrder;
    firstOrder.apply("看见");
    firstOrder.apply("理解");

    FlowStream secondOrder;
    secondOrder.apply("理解");
    secondOrder.apply("看见");

    cout << "事件链哈希，看见→理解：" << hex64(firstOrder.root()) << "\n";
    cout << "事件链哈希，理解→看见：" << hex64(secondOrder.root()) << "\n";
    cout << "这对应文章里的说法：意识携带顺序和历史，不能只保留可交换的总量。\n";
}

static void demoSnapshotAndFlow() {
    printTitle("二、状态快照可以复制，河流仍在继续");

    FlowStream flow;
    flow.apply("看见");
    flow.apply("理解");

    Snapshot saved = takeSnapshot(flow, "理解后的第二帧");
    uint64_t savedRoot = saved.rootHash;

    flow.apply("回忆");
    flow.apply("遗忘");

    cout << fixed << setprecision(2);
    cout << "快照[" << saved.tag << "] 序号=" << saved.seq
         << "，能量=" << saved.energy
         << "，哈希=" << hex64(saved.rootHash) << "\n";
    cout << "当前河流 序号=" << flow.sequence()
         << "，能量=" << flow.energy()
         << "，哈希=" << hex64(flow.root()) << "\n";
    cout << "快照哈希是否停留在旧位置：" << (savedRoot == saved.rootHash ? "是" : "否") << "\n";
    cout << "当前事件链校验：" << (flow.verifyChain() ? "通过" : "失败") << "\n";
    cout << "注意：哈希链只是历史连续性的经典类比，不是量子不可克隆定理的证明。\n";
}

static void demoObserverFilter() {
    printTitle("三、观测窗口：保留慢趋势，降低高频波动");

    FilterReport report = runLowPassFilter(0.18);

    cout << fixed << setprecision(3);
    cout << "原始信号方差：" << report.rawVariance << "\n";
    cout << "滤波后方差：" << report.filteredVariance << "\n";
    cout << "高频残差能量：" << report.residualEnergy << "\n";
    cout << "滤波结果与慢趋势相关系数：" << report.slowCorrelation << "\n";
    cout << "这个低通系数是演示参数。文章没有给出“黄金绝对率”的可计算公式，\n";
    cout << "所以这里不把 0.18 或某个黄金比例冒充成文章已经证明的物理常数。\n";
}

static void demoRecallAndMeasurement() {
    printTitle("四、回忆与测量：局部读取不等于改写历史");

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
    cout << "两次取回都没有改写事件链，哈希是否不变："
         << (beforeRecall == afterRecall ? "不变" : "发生变化") << "\n";
    cout << "这只是检索匹配演示：取不到不等于快照被销毁，线索命中也不等于发生量子坍缩。\n";

    memory.apply("外部测量并记录快照");
    cout << "加入一次测量记录后，事件链哈希变为：" << hex64(memory.root()) << "\n";
    cout << "这里区分的是读取和写入：回忆复制索引，测量则留下新的不可逆记录。\n";
    cout << "它不是量子坍缩过程的数值求解，只是信息操作层面的示意。\n";
}

static void demoTopologyAndCoupling() {
    printTitle("五、拓扑代理指标与耦合层级");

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

    cout << "按距离阈值逐步连边，β0 是连通分量数，β1 用图的圈秩近似：\n";
    cout << "阈值    边数    β0    β1\n";

    for (size_t t = 0; t < thresholds.size(); ++t) {
        DSU dsu(6);
        int usedEdges = 0;
        for (size_t i = 0; i < edges.size(); ++i) {
            if (edges[i].distance <= thresholds[t]) {
                if (dsu.unite(edges[i].u, edges[i].v)) {
                    ++usedEdges;
                } else {
                    ++usedEdges;
                }
            }
        }
        int components = dsu.components();
        int beta1 = cycleRank(6, usedEdges, components);
        cout << fixed << setprecision(1)
             << setw(5) << thresholds[t]
             << setw(7) << usedEdges
             << setw(6) << components
             << setw(6) << beta1 << "\n";
    }

    vector<double> channels;
    channels.push_back(0.90);
    channels.push_back(0.65);
    channels.push_back(0.40);
    channels.push_back(0.30);
    channels.push_back(0.20);

    cout << fixed << setprecision(3);
    cout << "参与率 PR = " << participationRatio(channels)
         << "，表示权重分布覆盖了多少个有效通道。\n";
    cout << "注意：β1 和 PR 只是经典代理量；完整方案需要从微针数据计算持续同调，\n";
    cout << "本程序没有采集硬件，也没有生成真实实验数据。\n";

    cout << "\n耦合强度示意，质量参数 m 越大，随距离衰减越快：\n";
    cout << "  r     m=0      m=0.25   m=0.50   m=1.00\n";
    vector<double> masses;
    masses.push_back(0.0);
    masses.push_back(0.25);
    masses.push_back(0.50);
    masses.push_back(1.00);

    vector<double> distances;
    distances.push_back(1.0);
    distances.push_back(2.0);
    distances.push_back(3.0);

    for (size_t i = 0; i < distances.size(); ++i) {
        double r = distances[i];
        cout << fixed << setprecision(2) << setw(5) << r;
        for (size_t j = 0; j < masses.size(); ++j) {
            cout << setw(9) << couplingStrength(r, masses[j]);
        }
        cout << "\n";
    }
}

static void demoBoundary() {
    printTitle("六、这个演示能说明什么，不能说明什么");
    cout << "能展示的内容：\n";
    cout << "  1. 事件顺序会改变经典状态和历史哈希。\n";
    cout << "  2. 快照是副本，持续演化的事件流不能被一帧快照替代。\n";
    cout << "  3. 低通窗口可以分离慢趋势和高频波动。\n";
    cout << "  4. 回忆读取与写入测量可以在程序里分开处理。\n";
    cout << "  5. 图连通性、圈秩、参与率和衰减函数可以作为后续数据程序的接口原型。\n\n";

    cout << "不能宣称的内容：\n";
    cout << "  - 不能证明量子不可克隆、量子相干意识或文章中的物理模型。\n";
    cout << "  - 不能替代微针阵列实验、持续同调计算或真实生理信号处理。\n";
    cout << "  - 不能把这里的任意参数当成实验测量值。\n";
    cout << "  - 若后续接入真实数据，应保留来源、采样率、电极位置和失败样本。\n";
}

int main() {
    setupConsole();

    cout << "意识数据流示意演示模型 v0.1\n";
    cout << "对应四篇文章的经典结构类比，不是量子模拟或硬件实测。\n";

    demoNonCommutativePath();
    demoSnapshotAndFlow();
    demoObserverFilter();
    demoRecallAndMeasurement();
    demoTopologyAndCoupling();
    demoBoundary();

    cout << "\n演示结束。\n";
    cout << "按回车键关闭窗口...";
    cin.get();
    return 0;
}
