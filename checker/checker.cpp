// checker.cpp - independent checker for "every colouring of 1..N with C colours has a+b+c=d in one colour (a,b,c,d different)".
//
// It shares no code with the search program and does not trust it. The search program only sends hints (which number to
// branch on, which value to rule out); every step is re-derived here. Standard C++17, no CPU-specific instructions.
//
//   checker check N C THREADS LOG < hints    verify a stream of hints, append one line per verified unit to LOG
//   checker final N C LOG                    check that the verified units in LOG cover everything
//   checker selftest SEED ROUNDS             compare the propagation rule with the definition by brute force
//
// WHAT IS PROVED
// A unit "x1:c1,x2:c2,..." stands for all good colourings with 1 in colour 0, x1 in colour c1, and so on ("root": only 1:0).
// Verifying a unit shows: every good colouring in it is, up to renaming colours not used yet, a listed solution or lies in one
// of the listed open sub-units. If all units reachable from root are verified and no solution was listed, no good colouring exists.
//
// RULES (state: some numbers coloured, for the others the colours still allowed)
//  put    x gets colour c. A free y may no longer get c if x, y and two numbers a,b of colour c satisfy the equation:
//         y=x+a+b,  x=y+a+b,  or d=x+y+a with a,d of colour c. (y is free, so it differs from x,a,b,d by itself.)
//  force  a free number with one allowed colour gets it; with none, the state is contradictory.
//  F x m  hint: every colour in the mask m is impossible for x. Accepted only if put+force ends in a contradiction for each.
//  B x    hint: branch on x. All allowed colours are tried. Colours not used so far are interchangeable (their allowed sets are
//         compared to make sure), so of those only the first is tried, and an F for one of them rules out all of them.
//  O      hint: leave this case open. It is logged as a sub-unit, which must be verified separately.
#include <algorithm>
#include <bitset>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <mutex>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

constexpr int K = 383;                    // numbers up to K fit
using Bits = std::bitset<K + 1>;
using Path = std::vector<std::pair<int, int>>;
int N, C;

struct Colour {
    Bits in, in_r;                        // numbers with this colour; the _r sets are mirrored (bit K-i stands for i)
    Bits sum, sum_r;                      // a+b for different a,b of this colour
    Bits dif;                             // d-a for d>a of this colour
    Bits allowed;                         // free numbers that may still get this colour (only meaningful for free numbers)
};

struct State {
    Colour col[4];
    Bits free;
    bool used[4] = {false, false, false, false};

    void clear() {
        *this = State();
        for (int i = 1; i <= N; i++) free.set(i);
        for (int c = 0; c < C; c++) col[c].allowed = free;
    }
    void put(int x, int c) {
        Colour& k = col[c];
        k.allowed &= ~((k.sum << x) | (k.sum_r >> (K - x)) | (k.dif >> x));
        k.sum |= k.in << x;               // x+a
        k.sum_r |= k.in_r >> x;
        k.dif |= (k.in >> x) | (k.in_r >> (K - x));   // a-x and x-a
        k.in.set(x);
        k.in_r.set(K - x);
        free.reset(x);
        used[c] = true;
    }
    // false: contradiction
    bool force() {
        for (;;) {
            Bits one, two;                // allowed for at least one / at least two colours
            for (int c = 0; c < C; c++) {
                two |= one & col[c].allowed;
                one |= col[c].allowed;
            }
            if ((free & ~one).any()) return false;
            Bits single = free & ~two;
            if (single.none()) return true;
            for (int x = (int)single._Find_first(); x <= K; x = (int)single._Find_next(x)) {
                int c = 0;
                while (c < C && !col[c].allowed[x]) c++;
                if (c == C) return false; // its last colour was just lost
                put(x, c);
            }
        }
    }
    int first_unused() const {
        int c = 0;
        while (c < C && used[c]) c++;
        return c;                         // C if all are used
    }
    void check_unused_alike() const {
        int f = first_unused();
        for (int c = f + 1; c < C; c++)
            if (!used[c] && ((col[c].allowed ^ col[f].allowed) & free).any()) throw std::runtime_error("unused colours are not interchangeable");
    }
};

std::string text(const Path& p) {
    if (p.empty()) return "root";
    std::string s;
    for (auto& d : p) s += (s.empty() ? "" : ",") + std::to_string(d.first) + ":" + std::to_string(d.second);
    return s;
}
Path parse(const std::string& s) {
    Path p;
    if (s == "root") return p;
    std::istringstream is(s);
    std::string w;
    while (std::getline(is, w, ',')) {
        size_t q = w.find(':');
        if (q == std::string::npos) throw std::runtime_error("bad unit " + s);
        p.push_back({std::stoi(w.substr(0, q)), std::stoi(w.substr(q + 1))});
    }
    if (text(p) != s) throw std::runtime_error("bad unit " + s);
    return p;
}

// is this a good colouring? (straight from the definition)
bool good(const std::vector<int>& col) {
    int n = (int)col.size() - 1;
    for (int a = 1; a <= n; a++)
        for (int b = a + 1; a + b <= n; b++)
            if (col[a] == col[b])
                for (int c = b + 1; a + b + c <= n; c++)
                    if (col[c] == col[a] && col[a + b + c] == col[a]) return false;
    return true;
}

struct Result {
    std::vector<std::string> open, solutions;
    unsigned long long nodes = 0;
};

struct Verifier {
    const std::vector<uint16_t>& hint;
    size_t pos = 0;
    Path path;
    Result res;
    explicit Verifier(const std::vector<uint16_t>& h) : hint(h) {}

    void node(State& s) {                 // s has been through force() without contradiction
        res.nodes++;
        for (;;) {
            if (s.free.none()) {
                std::vector<int> col(N + 1, -1);
                std::string w;
                for (int i = 1; i <= N; i++)
                    for (int c = 0; c < C; c++)
                        if (s.col[c].in[i]) col[i] = c;
                for (int i = 1; i <= N; i++) w += col[i] < 0 ? '?' : char('A' + col[i]);
                if (!good(col)) throw std::runtime_error("completed state is not a good colouring");
                res.solutions.push_back(w);
                return;
            }
            if (pos >= hint.size()) throw std::runtime_error("hints end too early");
            int h = hint[pos++], kind = h >> 13, x = h & 511, mask = h >> 9 & 15;
            if (kind == 3) {              // O
                res.open.push_back(text(path));
                return;
            }
            if (x < 1 || x > N || !s.free[x]) throw std::runtime_error("hint names a number that is not free");
            if (kind == 1) {              // F
                if (!mask || mask >> C) throw std::runtime_error("bad colour mask");
                s.check_unused_alike();
                for (int c = 0; c < C; c++)
                    if (mask >> c & 1) {
                        State t = s;
                        if (t.col[c].allowed[x]) {
                            t.put(x, c);
                            if (t.force()) throw std::runtime_error("a colour was said to be impossible, but it leads to no contradiction");
                        }
                    }
                for (int c = 0; c < C; c++)
                    if (mask >> c & 1) {
                        if (s.used[c]) s.col[c].allowed.reset(x);
                        else for (int d = 0; d < C; d++) if (!s.used[d]) s.col[d].allowed.reset(x);
                    }
                if (!s.force()) return;
            } else if (kind == 2) {       // B
                s.check_unused_alike();
                int f = s.first_unused();
                for (int c = 0; c < C; c++) {
                    if (!s.col[c].allowed[x] || (!s.used[c] && c != f)) continue;
                    State t = s;
                    path.push_back({x, c});
                    t.put(x, c);
                    if (t.force()) node(t);
                    path.pop_back();
                }
                return;
            } else throw std::runtime_error("unknown hint");
        }
    }
    void unit(const std::string& name) {
        path = parse(name);
        State s;
        s.clear();
        s.put(1, 0);
        bool ok = s.force();
        for (auto& d : path) {
            int x = d.first, c = d.second;
            if (x < 1 || x > N || c < 0 || c >= C) throw std::runtime_error("bad unit " + name);
            if (!ok) break;
            if (s.free[x] ? !s.col[c].allowed[x] : !s.col[c].in[x]) ok = false;
            else if (s.free[x]) s.put(x, c), ok = s.force();
        }
        if (ok) node(s);
        if (pos != hint.size()) throw std::runtime_error("hints left over");
    }
};

// LOG lines: "D unit nodes solutions seconds" or "S unit nodes solutions seconds k sub-unit1 .. sub-unitk"
struct Line { unsigned long long nodes, sols; double sec; std::vector<std::string> open; };
std::map<std::string, Line> read_log(const std::string& file) {
    std::map<std::string, Line> m;
    std::ifstream in(file);
    std::string l;
    while (std::getline(in, l)) {
        if (in.eof()) break;              // no newline at the end: line was cut off
        std::istringstream is(l);
        std::string k, u, w;
        Line r;
        size_t n = 0;
        if (!(is >> k >> u >> r.nodes >> r.sols >> r.sec) || (k != "D" && k != "S")) throw std::runtime_error("bad log line");
        if (k == "S") is >> n;
        while (is >> w) r.open.push_back(w);
        if (r.open.size() != n) throw std::runtime_error("bad log line for " + u);
        if (!m.emplace(u, r).second) throw std::runtime_error("unit verified twice: " + u);
    }
    return m;
}

int final_check(const std::string& file) {
    auto m = read_log(file);
    std::vector<std::string> todo{"root"};
    std::set<std::string> seen{"root"};
    unsigned long long nodes = 0, sols = 0, missing = 0, count = 0;
    double sec = 0;
    while (!todo.empty()) {
        std::string u = todo.back();
        todo.pop_back();
        auto it = m.find(u);
        if (it == m.end()) { missing++; continue; }
        count++, nodes += it->second.nodes, sols += it->second.sols, sec += it->second.sec;
        for (auto& w : it->second.open) {
            if (!seen.insert(w).second) throw std::runtime_error("unit listed twice: " + w);
            todo.push_back(w);
        }
    }
    printf("N=%d colours=%d: %llu units verified, %llu still open, %llu solutions, %llu nodes, %.0f checker cpu-seconds\n", N, C, count, missing, sols, nodes, sec);
    if (count != m.size()) printf("note: %llu lines are not reachable from root\n", (unsigned long long)m.size() - count);
    puts(missing ? "NOT FINISHED" : sols ? "VERIFIED: complete, good colourings exist" : "VERIFIED: complete, no good colouring exists");
    return missing ? 2 : 0;
}

int check(int threads, const std::string& file) {
    std::set<std::string> done;
    for (auto& e : read_log(file)) done.insert(e.first);
    struct Job { std::string unit; std::vector<uint16_t> hint; };
    std::deque<Job> q;
    std::mutex mx;
    std::condition_variable more, room;
    bool eof = false;
    FILE* log = fopen(file.c_str(), "a");
    if (!log) throw std::runtime_error("cannot open log");
    std::vector<std::thread> pool;
    for (int i = 0; i < threads; i++)
        pool.emplace_back([&] {
            std::unique_lock<std::mutex> l(mx);
            for (;;) {
                more.wait(l, [&] { return eof || !q.empty(); });
                if (q.empty()) return;
                Job j = std::move(q.front());
                q.pop_front();
                room.notify_one();
                l.unlock();
                auto t0 = std::chrono::steady_clock::now();
                Verifier v(j.hint);
                try { v.unit(j.unit); }
                catch (std::exception& e) {
                    fprintf(stderr, "REJECTED unit %s at hint %zu of %zu: %s\n", j.unit.c_str(), v.pos, j.hint.size(), e.what());
                    _Exit(1);
                }
                double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
                l.lock();
                if (!done.insert(j.unit).second) continue;   // verified before (possible after a restart): keep the first line
                if (!v.res.solutions.empty()) {
                    FILE* f = fopen((file + ".solutions").c_str(), "a");
                    for (auto& s : v.res.solutions) fprintf(f, "%s\n", s.c_str());
                    fclose(f);
                }
                fprintf(log, "%c %s %llu %zu %.3f", v.res.open.empty() ? 'D' : 'S', j.unit.c_str(), v.res.nodes, v.res.solutions.size(), sec);
                if (!v.res.open.empty()) fprintf(log, " %zu", v.res.open.size());
                for (auto& s : v.res.open) fprintf(log, " %s", s.c_str());
                fputc('\n', log);
                fflush(log);
            }
        });
    // input: repeated  int32 length of unit name, name, int32 number of hints, hints (uint16)
    auto rd = [](void* p, size_t n) { return fread(p, 1, n, stdin) == n; };
    for (;;) {
        int32_t n;
        Job j;
        if (!rd(&n, 4) || n < 1 || n > 1 << 20) break;
        j.unit.resize(n);
        if (!rd(&j.unit[0], n) || !rd(&n, 4) || n < 0) break;
        j.hint.resize(n);
        if (!rd(j.hint.data(), 2 * (size_t)n)) break;   // cut off: not verified, not logged
        std::unique_lock<std::mutex> l(mx);
        room.wait(l, [&] { return q.size() < 64; });
        q.push_back(std::move(j));
        more.notify_one();
    }
    { std::lock_guard<std::mutex> l(mx); eof = true; more.notify_all(); }
    for (auto& t : pool) t.join();
    fclose(log);
    return final_check(file);
}

// random states: allowed sets must equal the definition "y may get c iff no equation inside colour c plus y"
int selftest(unsigned seed, int rounds) {
    std::mt19937 g(seed);
    long states = 0, values = 0, forced = 0;
    for (int r = 0; r < rounds; r++) {
        N = 10 + g() % 374;
        if (r % 2) N = 10 + g() % 90;
        C = 2 + g() % 3;
        State s;
        s.clear();
        std::vector<int> col(N + 1, -1);
        int steps = 1 + g() % (N < 100 ? N : 60);
        for (int i = 0; i < steps && s.free.any(); i++) {
            int x = 1 + g() % N, c = g() % C;
            if (g() % 2) x = 1 + g() % std::min(N, 40);
            if (!s.free[x] || !s.col[c].allowed[x]) continue;
            s.put(x, c), col[x] = c;
        }
        auto allowed_by_definition = [&](int y, int c) {
            std::vector<int> v;
            for (int i = 1; i <= N; i++) if (col[i] == c || i == y) v.push_back(i);
            std::vector<char> in(N + 1, 0);
            for (int i : v) in[i] = 1;
            for (size_t i = 0; i < v.size(); i++) for (size_t j = i + 1; j < v.size(); j++) for (size_t k = j + 1; k < v.size(); k++) {
                int d = v[i] + v[j] + v[k];
                if (d > N) break;
                if (in[d]) return false;
            }
            return true;
        };
        auto compare = [&](const State& t) {
            for (int y = 1; y <= N; y++) {
                if (t.free[y] != (col[y] < 0)) { printf("BUG free N=%d y=%d\n", N, y); exit(1); }
                for (int c = 0; c < C; c++) {
                    if (col[y] >= 0) { if (t.col[c].in[y] != (col[y] == c)) { puts("BUG in"); exit(1); } continue; }
                    values++;
                    if (t.col[c].allowed[y] != allowed_by_definition(y, c)) { printf("BUG allowed N=%d y=%d c=%d\n", N, y, c); exit(1); }
                }
            }
            states++;
        };
        compare(s);
        // force(): replay its steps by the definition in any order; result and contradiction must agree
        State t = s;
        bool ok = t.force(), ok2 = true;
        for (bool again = true; again && ok2;) {
            again = false;
            for (int y = 1; y <= N && ok2; y++) if (col[y] < 0) {
                int n = 0, last = -1;
                for (int c = 0; c < C; c++) if (allowed_by_definition(y, c)) n++, last = c;
                if (!n) ok2 = false;
                else if (n == 1) col[y] = last, again = true, forced++;
            }
        }
        if (ok != ok2) { printf("BUG force N=%d\n", N); exit(1); }
        if (ok) compare(t);
    }
    printf("selftest ok: %ld states, %ld allowed-values compared with the definition, %ld forced steps\n", states, values, forced);
    return 0;
}

int main(int argc, char** argv) {
    std::string m = argc > 1 ? argv[1] : "";
    try {
        if (m == "selftest" && argc == 4) return selftest(atoi(argv[2]), atoi(argv[3]));
        if (argc > 3) N = atoi(argv[2]), C = atoi(argv[3]);
        if (N < 1 || N > K || C < 1 || C > 4) { fprintf(stderr, "usage: checker check N C THREADS LOG | final N C LOG | selftest SEED ROUNDS\n"); return 1; }
        if (m == "final" && argc == 5) return final_check(argv[4]);
        if (m == "check" && argc == 6) return check(atoi(argv[4]), argv[5]);
    } catch (std::exception& e) { fprintf(stderr, "ERROR: %s\n", e.what()); return 1; }
    return 1;
}
