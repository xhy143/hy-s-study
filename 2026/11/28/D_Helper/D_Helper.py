#!/usr/bin/env python3
import sys
import subprocess
from collections import deque


def die(msg):
    """输出错误信息并退出。"""
    print(msg, file=sys.stderr, flush=True)
    sys.exit(1)


def parse_args(argv):
    """
    命令行用法：

        python D_Helper.py input.txt -- ./solution
        python D_Helper.py input.txt -- python solution.py

    其中：
    - '--' 之前是测试器自己的参数
    - '--' 之后是要运行的选手程序命令
    """
    if "--" not in argv:
        die("Usage: python D_Helper.py <input-file> -- <solver command...>")

    sep = argv.index("--")
    if sep < 2 or sep == len(argv) - 1:
        die("Usage: python D_Helper.py <input-file> -- <solver command...>")

    input_file = argv[1]
    cmd = argv[sep + 1:]
    return input_file, cmd


def load_case(path):
    """
    读取输入文件。

    文件格式为：
        第一行：n q
        接下来 n-1 行：u v，表示树边
        接下来 q 行：u v，表示询问的点对
    """
    with open(path, "r", encoding="utf-8") as f:
        tokens = f.read().split()

    p = 0

    try:
        n = int(tokens[p])
        p += 1
        q = int(tokens[p])
        p += 1

        edges = []
        for _ in range(n - 1):
            u = int(tokens[p])
            p += 1
            v = int(tokens[p])
            p += 1
            edges.append((u, v))

        queries = []
        for _ in range(q):
            u = int(tokens[p])
            p += 1
            v = int(tokens[p])
            p += 1
            queries.append((u, v))

    except IndexError:
        die("Bad input file: unexpected end of file")
    except ValueError:
        die("Bad input file: some token is not an integer")

    if p != len(tokens):
        die("Bad input file: extra tokens at the end")

    return n, q, edges, queries


class Interactor:
    """
    与选手程序进行标准输入 / 标准输出交互。

    这里会把交互过程打印到 stderr，方便本地调试：
    - [judge -> Alice] / [judge -> Bob] 表示测试器发给程序的内容
    - [Alice -> judge] / [Bob -> judge] 表示程序返回给测试器的内容
    """

    def __init__(self, cmd, role_name):
        self.role_name = role_name
        self.proc = subprocess.Popen(
            cmd,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=None,   # 选手程序自己的 stderr 会直接显示在终端
            text=True,
            bufsize=1
        )

    def send_line(self, s):
        """向选手程序发送一行。"""
        print(f"[judge -> {self.role_name}] {s}", file=sys.stderr, flush=True)
        self.proc.stdin.write(s + "\n")
        self.proc.stdin.flush()

    def read_line(self):
        """从选手程序读取一行。"""
        line = self.proc.stdout.readline()
        if line == "":
            code = self.proc.poll()
            raise RuntimeError(
                f"{self.role_name} process exited unexpectedly, return code = {code}"
            )

        line = line.rstrip("\r\n")
        print(f"[{self.role_name} -> judge] {line}", file=sys.stderr, flush=True)
        return line

    def close_stdin(self):
        """关闭写给选手程序的输入流。"""
        try:
            self.proc.stdin.close()
        except Exception:
            pass

    def close(self):
        """结束选手程序。"""
        try:
            self.proc.stdin.close()
        except Exception:
            pass

        try:
            self.proc.kill()
        except Exception:
            pass


def parse_ints_exact(line, cnt, err_msg):
    """
    读取一行，要求恰好有 cnt 个整数。
    否则报错。
    """
    parts = line.split()
    if len(parts) != cnt:
        raise RuntimeError(err_msg)

    try:
        return list(map(int, parts))
    except ValueError:
        raise RuntimeError(err_msg)


def print_screen(screen):
    """
    按当前状态打印 Alice 屏幕上的所有行。

    screen 是一个二维数组：
    - screen[0] 表示第 1 行
    - screen[1] 表示第 2 行
    - ...
    """
    print("[screen]", file=sys.stderr, flush=True)
    for i, row in enumerate(screen, start=1):
        print(
            f"  row {i:>3}: " + " ".join(map(str, row)),
            file=sys.stderr,
            flush=True
        )


def build_tree(n, edges):
    """
    根据边表建立无向图邻接表。
    同时检查边的端点是否合法。
    """
    g = [[] for _ in range(n + 1)]
    for u, v in edges:
        if not (1 <= u <= n and 1 <= v <= n and u != v):
            raise RuntimeError("Bad input file: invalid tree edge")
        g[u].append(v)
        g[v].append(u)
    return g


def compute_parent_depth(n, g):
    """
    以 1 为根，朴素 BFS 求出每个点的：
    - parent[u]：父亲
    - depth[u]：深度

    本地测试器只用于小数据调试，因此不做任何优化。
    """
    parent = [0] * (n + 1)
    depth = [-1] * (n + 1)

    q = deque([1])
    depth[1] = 0
    parent[1] = 0

    visited_count = 0

    while q:
        u = q.popleft()
        visited_count += 1
        for v in g[u]:
            if depth[v] == -1:
                depth[v] = depth[u] + 1
                parent[v] = u
                q.append(v)

    if visited_count != n:
        raise RuntimeError("Bad input file: the graph is not a connected tree")

    return parent, depth


def lca_naive(u, v, parent, depth):
    """
    朴素求 LCA。

    做法：
    - 先把更深的点不断向上跳，直到两点深度相同
    - 再让两点一起向上跳，直到重合

    复杂度不是最优，但本地小数据调试足够。
    """
    while depth[u] > depth[v]:
        u = parent[u]
    while depth[v] > depth[u]:
        v = parent[v]
    while u != v:
        u = parent[u]
        v = parent[v]
    return u


def run_alice(cmd, n, edges):
    """
    进行 Alice Round。

    按题意，测试器发给程序的输入为：
        Alice
        n
        接下来 n-1 行树边

    选手程序需要输出：
        第一行：m，表示按下回车的次数
        接下来 m 行：l r k
        最后一行：长度为 n 的排列 p

    本地测试器会：
    - 检查输出格式是否合法
    - 按题意模拟屏幕变化
    - 打印屏幕内容
    - 返回最终屏幕和排列 p，供 Bob Round 使用
    """
    print("========== Alice Round ==========", file=sys.stderr, flush=True)

    io = Interactor(cmd, "Alice")

    try:
        # 按题面协议，把 Alice 阶段输入发给程序
        io.send_line("Alice")
        io.send_line(str(n))
        for u, v in edges:
            io.send_line(f"{u} {v}")

        # Alice 阶段输入已经全部发送完成
        io.close_stdin()

        # 读取 Alice 输出的 m
        line = io.read_line().strip()
        m = parse_ints_exact(line, 1, "Alice output error: expected one integer m")[0]

        if not (0 <= m <= n):
            raise RuntimeError(f"Alice output error: m must satisfy 0 <= m <= n, got {m}")

        print(f"[judge] Alice reported m = {m}", file=sys.stderr, flush=True)

        # 初始屏幕只有一行 n 个 0
        screen = [[0] * (n)]
        print_screen(screen)

        # 依次处理 Alice 的 m 次操作
        for step in range(1, m + 1):
            line = io.read_line().strip()
            l, r, k = parse_ints_exact(
                line,
                3,
                f"Alice output error at operation {step}: expected 'l r k'"
            )

            if not (1 <= l <= r <= n):
                raise RuntimeError(
                    f"Alice output error at operation {step}: require 1 <= l <= r <= n-1"
                )
            if not (1 <= k <= n):
                raise RuntimeError(
                    f"Alice output error at operation {step}: require 1 <= k <= n"
                )

            # 题意：复制上一行，然后把新区间 [l, r] 改成 k
            new_row = screen[-1].copy()
            for j in range(l - 1, r):
                new_row[j] = k
            screen.append(new_row)

            print(
                f"[judge] Alice operation {step}: l={l}, r={r}, k={k}",
                file=sys.stderr,
                flush=True
            )
            print_screen(screen)

        # 读取 Alice 最后输出的排列 p
        line = io.read_line().strip()
        perm = parse_ints_exact(
            line,
            n,
            f"Alice output error: expected a permutation of length {n}"
        )

        if sorted(perm) != list(range(1, n+1)):
            raise RuntimeError("Alice output error: the last line is not a permutation of 1..n")

        print(
            "[judge] Alice permutation p = " + " ".join(map(str, perm)),
            file=sys.stderr,
            flush=True
        )

        return screen, perm

    finally:
        io.close()


def run_bob(cmd, n, qnum, perm, queries, screen, parent, depth):
    """
    进行 Bob Round。

    按题意，测试器发给程序的输入为：
        Bob
        n q
        一行排列 p
        接下来 q 行，每行一个询问 u v

    注意：
    Bob Round 是“离线”的。
    也就是说，测试器与程序实际通信时会：
        1. 先把全部 q 个询问一次性发给程序
        2. 再读取程序输出的 q 个回答

    但为了方便调试，日志仍然会严格按通信顺序输出。

    对每个询问 (u, v)，程序输出一对 (i, j)。
    若 Alice 屏幕第 i 行第 j 列上的数恰好等于 LCA(u, v)，则该询问回答正确。
    """
    print("========== Bob Round ==========", file=sys.stderr, flush=True)

    io = Interactor(cmd, "Bob")
    all_correct = True

    try:
        # 先把 Bob 阶段的全部输入发给程序
        io.send_line("Bob")
        io.send_line(f"{n} {qnum}")
        io.send_line(" ".join(map(str, perm)))

        rows = len(screen)   # 屏幕总行数 = 1 + m
        cols = n         # 每行长度固定为 n

        # 按离线协议：先把所有询问全部发送
        for u, v in queries:
            io.send_line(f"{u} {v}")

        io.close_stdin()

        # 再逐个读取 Bob 的回答
        # 每读取一个回答，就立刻判定并输出结果
        for idx, (u, v) in enumerate(queries, start=1):
            line = io.read_line().strip()
            i, j = parse_ints_exact(
                line,
                2,
                f"Bob output error at answer {idx}: expected 'i j'"
            )

            if not (1 <= i <= rows):
                raise RuntimeError(
                    f"Bob output error at answer {idx}: row index i out of range, "
                    f"got {i}, valid range is 1..{rows}"
                )

            if not (1 <= j <= cols):
                raise RuntimeError(
                    f"Bob output error at answer {idx}: column index j out of range, "
                    f"got {j}, valid range is 1..{cols}"
                )

            real_ans = lca_naive(u, v, parent, depth)
            chosen_val = screen[i - 1][j - 1]
            ok = (chosen_val == real_ans)

            print(
                f"[judge] query {idx}: LCA({u}, {v}) = {real_ans}, "
                f"Bob answered ({i}, {j}), screen[{i}][{j}] = {chosen_val}, "
                f"{'Correct' if ok else 'Wrong'}",
                file=sys.stderr,
                flush=True
            )

            if not ok:
                all_correct = False

        return all_correct

    finally:
        io.close()


def main():
    """
    主流程：

    1. 读取输入文件中的树和询问
    2. 先运行一次程序，作为 Alice
       - 得到屏幕内容
       - 得到发给 Bob 的排列 p
    3. 再运行一次程序，作为 Bob
       - 利用排列 p 和所有询问进行回答
       - 本地测试器检查回答是否正确
    """
    input_file, cmd = parse_args(sys.argv)
    n, qnum, edges, queries = load_case(input_file)

    print(f"[judge] n = {n}, q = {qnum}", file=sys.stderr, flush=True)

    print("[judge] edges:", file=sys.stderr, flush=True)
    for u, v in edges:
        print(f"  {u} {v}", file=sys.stderr, flush=True)

    print("[judge] queries:", file=sys.stderr, flush=True)
    for u, v in queries:
        print(f"  {u} {v}", file=sys.stderr, flush=True)

    g = build_tree(n, edges)
    parent, depth = compute_parent_depth(n, g)

    try:
        screen, perm = run_alice(cmd, n, edges)
        ok = run_bob(cmd, n, qnum, perm, queries, screen, parent, depth)

        if ok:
            print("Accepted")
            sys.exit(0)
        else:
            print("Wrong Answer")
            sys.exit(1)

    except Exception as e:
        print(f"Judge Error: {e}", file=sys.stderr, flush=True)
        print("Wrong Answer")
        sys.exit(1)


if __name__ == "__main__":
    main()