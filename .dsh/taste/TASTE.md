<!-- dsh-code-taste: one rule per line, `- [id] text @confidence src:source ev:count`.
     Edit freely: unparsed lines are comments. Decay and merges rewrite this file. -->

## stack
- [r_0c72dea5] Write contest C++ with #include<bits/stdc++.h>, global using namespace std, #define int long long and signed main(). @0.85 src:tool ev:1

- [r_9cc5c481] For combinatorics, precompute fac[] and invf[] globally once and answer C(n,m) in O(1) through a bounds-checked c() helper. @0.50 src:proposed ev:1 [pending]

## code-style
- [r_0b3ff477] Declare bounds once as const int maxn=...,maxm=... and read graphs through adjacency lists like vector<int> g[maxn]. @0.85 src:tool ev:1


- [r_94bf24bd] Use 1-based loops for indices, no braces around single statements, multiple declarations per line, short lowercase names, and no comments. @0.80 src:tool ev:1

## avoid
- [r_fa865ab5] Size maxn from the problem's actual n, since two long long fac/invf arrays at 2e7 already cost 320MB. @0.50 src:proposed ev:1 [pending]

## workflow
- [r_91979c2a] 你不需要文件I/O。如果样例正确，禁止过多对拍，只需要生成**一组**大数据测时间即可。最坏时间预估进入限制后请作为正解。注意，这是竞赛题目，不是工程！你不需要过多地测试，通过题目即可，你不需要抢最优解！！！ @0.50 src:guardrail ev:1 [pending]
