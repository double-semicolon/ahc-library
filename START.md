# 最初に開くファイル

AHC の問題を前にしたら、このファイルだけを開く。いまの場面の節を見て、当てはまる行の右のファイルを開く。言葉が思い浮かぶなら、[search.html](search.html) に打つほうが速い（問題文の言葉で、技法も過去問も出る）。

## 1. いま何をする時間か

短期（4時間）の目安。くわしい手順は [開始からの手順と時間配分](guide/first.md)。

| 経過 | すること | 開くファイル |
|---|---|---|
| 0:00〜0:20 | 問題文を読む。解の形・スコアの式・入力の大きさを書き出す | [開始からの手順](guide/first.md)、[スコアの式と入力生成の読み方](guide/score.md) |
| 〃 | 公式ツールを落として、手元でまとめて実行・採点できるようにする | [手元の道具](guide/tools.md) の「開始直後にやること」 |
| 0:20〜0:45 | 正しい出力を出す最小の解を書いて提出する。**0:45 までに正の点** | [貪欲・構築の進め方](guide/greedy.md)、[解答の骨組み（シミュレータを中に持つ）](pattern/sim_state.md)、[スコア計算を自分で書いて確かめる](pattern/local_score.md) |
| 0:45〜1:15 | 可視化して眺め、軸にする手法を決める | [手法の選び方](guide/approach.md)（下の 2 が早見） |
| 1:15〜2:15 | 軸の手法の最初の版を書く。**2:15 に貪欲を超えていなければ見直す** | 手法ごとの手順書（下の 2） |
| 2:15〜3:15 | 改善を1つずつ。版ごとに同じケースで比べる | [手元の道具](guide/tools.md) の「案を比べるとき」、[ログ・可視化・分析](guide/analysis.md) |
| 伸びない | 確かめる順に確かめる | [伸びないとき](guide/stuck.md) |
| 3:15〜3:45 | パラメータの調整、高速化 | [パラメータ調整](guide/tune.md)、[高速化](guide/speed.md) |
| 3:45〜4:00 | 提出前の確認。新しいことはしない | [提出前の確認](guide/check.md) |

長期（1〜2週間）のときは [長期コンテストの進め方](guide/long.md) も開く。

## 2. 手法を選ぶ

上から順に問い、最初に「はい」になった行を軸にする。理由と見分け方は [手法の選び方](guide/approach.md)。どれを選んでも、最初に作るのは貪欲。

| 問い | 軸にする手法 | 開くファイル |
|---|---|---|
| 見えない値があり、質問や観測で少しずつ分かるか | 推定してから、下のどれか | [推定・インタラクティブの進め方](guide/estimate.md) |
| 先の入力が来る前に、その場で手を決めるか | 評価つきの貪欲、未来を乱数で作って試す | [貪欲・構築](guide/greedy.md)、[プレイアウト](pattern/playout.md) |
| 完成した解を1つ持ち、一部だけ変えた解が作れて、スコアが少ししか変わらないか | 焼きなまし | [焼きなましの進め方](guide/sa.md) |
| 手を1つずつ決めていき、前の手で後が大きく変わるか。途中の状態に良し悪しを付けられるか | ビームサーチ | [ビームサーチの進め方](guide/beam.md) |
| どれでもない | 貪欲に乱数を混ぜて時間いっぱい繰り返す | [貪欲・構築](guide/greedy.md)、[乱択貪欲](pattern/greedy_random.md) |

## 3. 解の形から、近傍と部品を引く

| 解の形 | 問題文の言葉の例 | 開くファイル |
|---|---|---|
| 順列・訪問順 | 回る順、並べる順、処理する順 | [順列の近傍](pattern/nb_perm.md)、[経路・巡回](guide/route.md)、[2-opt](pattern/tsp_2opt.md)、[Or-opt](pattern/or_opt.md)、部品 [巡回路](src/route/tsp.md) |
| 割り当て | グループに分ける、担当を決める、日に振り分ける | [割り当ての近傍](pattern/nb_assign.md)、[仕事を時間に並べる](pattern/schedule.md)、[割り当てを厳密に解く](pattern/matching.md) |
| 集合を選ぶ | N 個から選ぶ、使う・使わない | [集合の近傍](pattern/nb_subset.md)、[差し込んで作る](pattern/route_insert.md) |
| マス目を塗る・埋める | N×N のマス、色、タイル、連結 | [マス目](guide/grid.md)、[マス目の近傍](pattern/nb_grid.md)、[連結を保つ](pattern/grid_connect.md)、[領域に分ける](pattern/grid_region.md) |
| 図形を配置する | 長方形、区間、重ならない、面積 | [長方形・区間の近傍](pattern/nb_rect.md)、[長方形を詰める](pattern/rect_pack.md)、[点・線分・長方形の判定](pattern/geom_basic.md) |
| 操作列（ターン制） | T ターン、毎ターン1つ操作、UDLR | [ビームサーチ](guide/beam.md)、[操作列の近傍](pattern/nb_seq.md)、[マス目の上を動く](pattern/grid_moves.md) |
| 配送・運ぶ | 受け取って届ける、積む、複数台 | [受け取りと配達](pattern/pickup_delivery.md)、[複数台に分ける](pattern/multi_vehicle.md) |
| 見えない値を当てる | 質問、ノイズ、正規分布、推定 | [推定の進め方](guide/estimate.md)、[候補の確からしさを更新](pattern/bayes_candidates.md)、[何を質問するか](pattern/query_design.md)、[何回聞くか](pattern/noise_avg.md) |
| インタラクティブ | 出力のたびに入力が返る、flush | [インタラクティブの入出力](pattern/interactive_io.md) |

似た過去問は [過去問の一覧（型別）](guide/past.md)。search.html で問題文の言葉を打ち、「過去問」で絞ると、その問題の要点と上位の方針が読める。

実在の過去問を、このライブラリのカードと部品だけで「最小の解 → 貪欲 → 本命の手法」と進めた通し例。どのカードのどの雛形を貼り、どこを書き換えたかが分かる。

| 型 | 通し例 |
|---|---|
| 図形を配置する・焼きなまし | [AHC001](example/ahc001.md) |
| 見えない値を当てる・インタラクティブ | [AHC003](example/ahc003.md) |
| 選んで回る・配送・焼きなまし | [AHC006](example/ahc006.md) |
| その場で決める・プレイアウト | [AHC015](example/ahc015.md) |
| マス目・連結を保つ | [AHC024](example/ahc024.md) |
| 確定する順を決めてビームサーチ | [AHC032](example/ahc032.md) |

## 4. 手法ごとに、やりたいことから引く

### 焼きなまし・山登り

| やりたいこと・困っていること | 開くファイル |
|---|---|
| まず「少し変えて、良ければ残す」を回したい | [山登り](pattern/hill_climb.md) |
| 焼きなましのコードをすぐ貼りたい | [焼きなましの雛形](pattern/sa_basic.md)、部品 [Sa](src/sa/sa.md) |
| 温度に入れる数が分からない | [温度の決め方](pattern/sa_temp.md) |
| 回数が伸びない。exp が重い | [採用判定を速く](pattern/sa_accept.md)、[差分計算](pattern/diff_calc.md) |
| 何ミリ秒まで回すか。時計を見る回数 | [時間管理](pattern/sa_time.md) |
| 近傍を増やしたい。どれをどの確率で選ぶか | [近傍の混ぜ方](pattern/nb_select.md) |
| 変えてみて駄目なら戻す、を速く・間違えずに書きたい | [変更の取り消し](pattern/undo.md) |
| 制約があって、近傍がほとんど無効になる | [制約を罰則にする](pattern/penalty.md) |
| スコアがほとんどの変更で変わらない（同点が多い、max、段々） | [評価をなめらかにする](pattern/eval_smooth.md)、[評価関数の作り方](guide/eval.md) |
| 山登りが止まる。同じ所から抜けない | [少し壊してやり直す](pattern/kick.md)、[壊して作り直す](pattern/lns.md) |
| 1手では条件を破ってしまう。数手だけ違反を許して直したい | [違反を数手許して直す近傍](pattern/repair_move.md) |
| 1回を長くやるか、何回もやるか | [多点スタート](pattern/multi_start.md) |
| 温度を決めにくい。もっと単純な受理条件にしたい | [しきい値で受理する](pattern/threshold_accept.md) |
| スコアが期待値。運まかせの部分を、何度も試さずに確率の計算でぴったり出したい | [確率の DP で期待値を出して評価にする](pattern/expect_dp.md) |
| 正確なスコア計算が重くて回数が出ない。途中は軽い近似で見たい | [評価を軽い近似に置き換える](pattern/approx_eval.md) |

### ビームサーチ・探索

| やりたいこと・困っていること | 開くファイル |
|---|---|
| ビームサーチのコードをすぐ貼りたい | [ビームサーチの雛形](pattern/beam_basic.md)、部品 [Beam](src/beam/beam.md) |
| 状態が大きくて、コピーが重い | [差分更新型のビームサーチ](pattern/beam_diff.md)、部品 [BeamDiff](src/beam/beam_diff.md) |
| 同じ状態ばかり残る | [同じ状態を消す](pattern/beam_hash.md)、部品 [Zobrist](src/core/zobrist.md)、[HashSet](src/core/hash_set.md) |
| 幅をいくつにするか。時間を使い切りたい | [幅を時間から決める](pattern/beam_width.md)、[chokudai サーチ](pattern/chokudai_search.md) |
| 途中の状態の良さを数字にしたい | [評価関数の作り方](guide/eval.md) |
| 数手先を読んで次の一手を決めたい | [先読み](pattern/lookahead.md)、[プレイアウト](pattern/playout.md)、[モンテカルロ木探索](pattern/mcts.md) |
| 手の順番が無い問題（どの順に押しても同じ）をビームサーチにしたい | [確定する順を自分で決める](pattern/fix_order.md) |
| 1手が細かすぎてビームが先へ進まない。「次の目標に着くまで」を1手にしたい | [意味のあるまとまりを1手にする](pattern/macro_move.md) |
| 評価値の上位が似た状態ばかりになる。場所や進み具合ごとに残したい | [ビームの候補をグループごとに残す](pattern/beam_group.md) |
| 小さい部分だけ全部試したい | [枝刈りつきの全探索](pattern/dfs_prune.md) |
| 乱数のせいで、候補のどちらが良いか分からない | [乱数を揃えて比べる](pattern/common_random.md) |

### 貪欲・組み立て

| やりたいこと・困っていること | 開くファイル |
|---|---|
| 次の一手を評価値で選ぶ貪欲を作りたい | [評価つき貪欲](pattern/greedy_eval.md) |
| 貪欲を時間いっぱい使って強くしたい | [乱択貪欲](pattern/greedy_random.md) |
| 問題が大きすぎる。大枠と細部に分けたい | [大枠を決めてから細部](pattern/two_stage.md) |
| 一部を決めると、残りが DP や最短路で最適に解ける | [部分を厳密に解く](pattern/partial_dp.md) |
| 探索より先に、うまい仕組み・形を考える問題に見える | [仕組みを先に設計する](pattern/design_first.md)、[規則的な形を手で組む](pattern/construct.md) |
| 前から作るとうまくいかない。片付ける・そろえる問題 | [後ろから作る](pattern/reverse.md) |
| 来たものを受けるか断るかを、その場で決める | [受けるか断るかを空きの値段で決める](pattern/accept_price.md) |
| 選んだ物の和を、目標の値にぴったり近づけたい | [和を目標に近づける](pattern/sum_match.md) |
| N の大小などで、良い作戦が変わる | [入力のパラメータで作戦を変える](pattern/param_switch.md) |
| 相手にする物が多すぎる。見込みのある一部だけに絞ってから最適化したい | [候補を先に絞る](pattern/cand_prune.md) |

### 推定

| やりたいこと・困っていること | 開くファイル |
|---|---|
| 候補が多すぎて並べられない | [観測に合う候補を探す（MCMC）](pattern/mcmc_estimate.md) |
| 推定の途中で、調べるか稼ぐか | [推定してから最適化](pattern/est_then_opt.md) |
| 値は聞けず、どちらが大きいかだけ返ってくる | [比較しかできないときの進め方](pattern/compare_only.md) |
| 隠れた値が「まとまりの値＋1つずつのずれ」で、個数が多くて最小二乗の部品では解けない | [まとまりの値とずれを一緒に推定する](pattern/group_resid.md) |
| 正規分布の乱数・確率が要る。重みを最小二乗で求めたい | 部品 [正規分布](src/prob/normal.md)、[最小二乗](src/prob/linreg.md) |

### マス目・経路

| やりたいこと・困っていること | 開くファイル |
|---|---|
| マスの番号化、方向、壁の入力、UDLR | 部品 [Grid](src/grid/grid.md) |
| BFS を何万回も呼ぶ。全マス間の距離 | [速い BFS](pattern/grid_bfs.md)、部品 [時刻印](src/core/stamp.md) |
| 1マス変えても連結が切れないかを速く知りたい | 部品 [連結の判定](src/grid/conn_check.md) |
| マス目をビットでまとめて計算したい | 部品 [ビットボード](src/grid/bitboard.md) |
| 辺を足したり戻したりしながら連結を見たい | 部品 [戻せる Union-Find](src/ds/undo_uf.md) |
| 一般のグラフで、辺や頂点を外しても連結かを知りたい | [辺を外したときの連結の判定](pattern/graph_cut.md) |
| マス目でないグラフで、使う頂点だけ決めて、つなぐ辺は自動で決めたい | [選んだ頂点をつなぐ辺を自動で決める](pattern/graph_tree.md) |
| マスごとにコストが違う最短路。コストが 0 と 1 だけ | [重みつきのマス目の最短路](pattern/grid_dijkstra.md) |
| 壁に当たるまで滑る移動。向きも状態に入る | [滑る移動・向きつきの BFS](pattern/grid_slide.md) |
| 盤面全体を上下左右に寄せる（箱を傾ける、重力で落とす） | [盤面全体を一方向に詰める](pattern/grid_tilt.md) |
| 座標で与えられた点や線を、マス目に区切って扱いたい | [座標の問題をマス目に直す](pattern/coord_grid.md) |
| 複数の駒・ロボットを、ぶつからないように動かす | [複数の駒を動かす](pattern/grid_multi.md) |
| 2-opt や入れ替えの相手を、近い点だけにしたい | [近い点だけを相手にする](pattern/near_list.md) |
| 訪問先に「この時刻までに」がある | [時間の窓・締め切りつきの巡回](pattern/time_window.md) |
| 同じ所を何度も回り、放っておく時間を短くする | [何度も回る巡回](pattern/patrol.md) |
| 10〜15 個の順番を、厳密に一番良くしたい | [順番の bit DP](pattern/perm_bitdp.md) |

### 速くする・小さな道具

| やりたいこと・困っていること | 開くファイル |
|---|---|
| どこが遅いか分からない | [どこが遅いか測る](pattern/profile.md)、[高速化](guide/speed.md) |
| 集合から O(1) でランダムに1つ取りたい | 部品 [IndexSet](src/core/index_set.md) |
| 状態をコピーするのが遅い（vector の確保） | 部品 [固定長の配列](src/core/svec.md) |
| 自分のテンプレートの乱数が片寄っていないか確かめたい | [乱数の質](pattern/rng_quality.md) |
| 2 秒では計算できない表を、手元で作って解答に貼りたい | [前もって計算した表を埋め込む](pattern/precompute.md) |
| 重みに比例して選ぶ、並べ替える、k 個選ぶ | 部品 [乱数の道具](src/core/rand_util.md) |
| 重みが1か所ずつ変わる中で、重みに比例して選ぶ | 部品 [重みつきの抽選](src/ds/weighted_pick.md) |
| スコアが「上位 k 個の合計」で、差分で持ちたい | 部品 [上位 k 個の和](src/ds/topk_sum.md) |

## 5. 手元の道具（打つコマンド）

どれも `C:\competitive-programming` で打つ。くわしくは [手元の道具](guide/tools.md)。

| 場面 | コマンド |
|---|---|
| 作業フォルダを作る | `python heuristic/kit/new.py ahc077 --zip 落とした.zip --tl 2` |
| まとめて実行して採点 | `python heuristic/kit/run.py ahc077` |
| 結果に名前を付けて残す／前の版と比べる | `python heuristic/kit/run.py ahc077 --name v2 --cmp base` |
| パラメータを調整する | [パラメータ調整](guide/tune.md)（`heuristic/kit/tune.py`） |
| 絵で見る | [ログ・可視化・分析](guide/analysis.md)（`heuristic/kit/vis.html`） |
| カードを言葉で探す | `python heuristic/tools/find.py 言葉` |
| 提出用に `#include` を展開 | `python heuristic/tools/expand.py 解答.cpp --clip` |
