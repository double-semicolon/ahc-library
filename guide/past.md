---
title: 過去問の一覧（型別）
words: [過去問, 似た問題, 類題, 一覧, AHC, 型]
---

# 過去問の一覧（型別）

`python tools/index.py` が過去問カードの先頭の欄から作るファイル（手では直さない）。似た問題を探すときは、ここを眺めるより [search.html](../search.html) で問題文の言葉（「長方形」「配送」「ノイズ」など）を打ち、「過去問」で絞るほうが速い。

## 番号順

| 問題 | 期間 | 解の形 | 上位の主な手法 |
|---|---|---|---|
| [AHC001 AtCoder Ad（長方形の広告を重ならないように置く）](../problems/ahc001.md) | 長期 | 長方形の配置（各長方形の左上と右下の座標） | 山登り・焼きなまし（辺を1つ動かす、ずらす） |
| [AHC002 Walking on Tiles（同じタイルを踏まずに歩く経路）](../problems/ahc002.md) | 短期 | 操作列（UDLR の経路。1本のパス） | 焼きなまし（経路の途中の区間を壊して DFS でつなぎ直す） |
| [AHC003 Shortest Path Queries（見えない辺の長さを当てながら最短路）](../problems/ahc003.md) | 長期 | 質問して当てる（1000 回、経路を出して長さを聞く） | 推定（入力生成の形に合わせたモデル）＋推定値でダイクストラ |
| [AHC004 Alien's Genome Assembly（断片の文字列をマス目に埋め込む）](../problems/ahc004.md) | 短期 | マス目を文字で埋める（20×20、端がつながっている） | 断片を先につなげる＋置く順番の貪欲・山登り（別解: 1行ずつビームサーチでつなぐ） |
| [AHC005 Patrolling（全部の道が見えるように巡回する）](../problems/ahc005.md) | 短期 | 訪問順（道を回る順番）＋最短路でつないだ操作列 | 直線の道を訪問の単位にして、順番を 2-opt の焼きなまし |
| [AHC006 Food Delivery（1000 件から 50 件選んで集配する経路）](../problems/ahc006.md) | 短期 | 集合を選ぶ（50 件）＋訪問順（受け取りが届け先より前） | 挿入法の貪欲（出典の範囲）。選ぶ注文と訪問順を同時に決める |
| [AHC007 Online MST（辺が1本ずつ来て、その場で採用を決める全域木）](../problems/ahc007.md) | 短期 | その場で決める（辺ごとに採用 1 か不採用 0） | 未来の辺の長さを乱数で何通りも作り、採用・不採用の両方でクラスカルして比べる |
| [AHC008 Territory（柵を作ってペットを締め出す）](../problems/ahc008.md) | 長期 | 操作列（300 ターン、人ごとに 動く・柵を置く・何もしない） | 決めた形の柵（通路）を作る構築＋ペットが入ったら閉じるルール |
| [AHC009 Robust Memory of Commuting Routes（確率で動かない移動の指示列）](../problems/ahc009.md) | 短期 | 操作列（UDLR の文字列、長さ 200 以下） | 確率 DP で期待値を正確に計算して、文字列を焼きなまし |
| [AHC010 Loop Lines（タイルを回して長い輪を2つ作る）](../problems/ahc010.md) | 短期 | マス目（各タイルの回転 0〜3）。実際に持つのは輪2つの経路 | 焼きなまし（輪の区間を壊して乱択 DFS でつなぎ直す） |
| [AHC011 Sliding Tree Puzzle（スライドパズルで全域木を作る）](../problems/ahc011.md) | 長期 | 操作列（空きマスを動かす UDLR、2N^3 手まで） | 完成図を焼きなましで作る → タイルの対応を決める → スライドパズルをビームサーチなどで解く |
| [AHC012 AtCoder 10th Anniversary（ケーキを直線で切ってイチゴの数を合わせる）](../problems/ahc012.md) | 短期 | 直線を 100 本まで引く（実際は縦線と横線の位置の列） | 縦線・横線の格子にして、線を少し動かす焼きなまし（別解: 縦に分けて DP） |
| [AHC013 Server Room（コンピュータを動かして同じ種類をケーブルでつなぐ）](../problems/ahc013.md) | 長期 | 操作列（移動の列＋接続の列。合計 100K 回まで） | 移動を焼きなまし。接続は評価のたびに作り直す（または移動と接続を同時に焼きなます） |
| [AHC014 RectJoin（格子点に長方形で印を増やす）](../problems/ahc014.md) | 長期 | 操作列（長方形を1つずつ足す。後の操作が前の操作の印に依存する） | 焼きなまし（1個消して依存するものも消し、貪欲に足し直す） |
| [AHC015 Halloween Candy（箱を傾けて同じ味を固める）](../problems/ahc015.md) | 短期 | 操作列（毎ターン4方向から1つ選ぶ。次に来る場所は分からない） | モンテカルロ法（残りをルールベースの方策で最後まで進めて平均を比べる） |
| [AHC016 Graphorean（ノイズに強いグラフで番号を伝える）](../problems/ahc016.md) | 長期 | 見分けやすいグラフを M 個設計し、壊されたグラフから元の番号を当てる | 符号の設計（クリークの塊で区別）＋一番近い候補を選ぶ推定＋パラメータごとの前計算 |
| [AHC017 Road Repair（道路工事の日程を割り振る）](../problems/ahc017.md) | 長期 | 割り当て（各辺を D 日のどれかに。1日 K 本まで） | 焼きなまし（辺を別の日へ移す）＋代表点だけのダイクストラを差分更新して評価 |
| [AHC018 Excavation（硬さの分からない岩盤を掘って水路を引く）](../problems/ahc018.md) | 長期 | 家と水源をつなぐ道（掘るマスの集合）と、叩くパワーの列。硬さは見えない | 粗い格子で硬さを推定しながら最短路で道を引き直す＋パワーは無駄の期待値で決める |
| [AHC019 Silhouette Block Puzzle Creation（2つのシルエットを共通のブロックで作る）](../problems/ahc019.md) | 長期 | 図形の配置（2つの立体のマスを、回転で一致するブロックの組に分ける） | 構築のくり返し（乱択貪欲の多点スタート、ビームサーチ）。共通ブロックを両側同時に BFS で伸ばす |
| [AHC020 Broadcasting（放送局の出力とケーブルを決める）](../problems/ahc020.md) | 短期 | 集合を選ぶ（使う放送局）＋各局の半径。辺は使う局から自動で決める | 山登り／焼きなまし（局を消す・足す → 半径は貪欲に決め直す → 辺は最小全域木） |
| [AHC021 Pyramid Sorting（ピラミッドのボールを入れ替えて並べる）](../problems/ahc021.md) | 短期 | 操作列（隣り合う2個の入れ替えの列） | 小さい番号から順に上へ運ぶ貪欲＋その選択をビームサーチ |
| [AHC022 Exploring Another Space（温度の配置と計測でワームホールの行き先を当てる）](../problems/ahc022.md) | 長期 | 自分で作る温度のマス目（目印）と計測の列で、見えない順列を当てる | ベイズ推定（入口×出口の確率の表を計測ごとに更新）＋見分けやすく安い温度配置の設計 |
| [AHC023 Crops on Grid（畑の区画に作物を割り当てる）](../problems/ahc023.md) | 長期 | 割り当て（作物 → 区画と植える月）。出入口からの道がふさがらない制約つき | 貪欲（収穫が遅いものを奥へ）＋月ごとの空き領域を1マス増減する焼きなまし |
| [AHC024 Topological Map（隣接関係を保ったまま地図を小さくする）](../problems/ahc024.md) | 短期 | マス目の塗り分け（各マスの色。区の連結と、区どうしの隣接関係を保つ） | 山登り／焼きなまし（1マスを隣の色に塗り替える＋行・列をまるごと消す） |
| [AHC025 Balancing by Balance（天秤だけで重さを均等に分ける）](../problems/ahc025.md) | 長期 | 割り当て（各アイテムを D 個の袋のどれかに）。重さは見えず、天秤の比較だけが使える | 山登り（最重と最軽の袋の間で移動・交換し、天秤で確かめる）＋重さの推定で試す手を選ぶ |
| [AHC026 Stack of Boxes（積まれた箱を番号順に運び出す）](../problems/ahc026.md) | 短期 | 操作列（箱 v から上をまとめて山 i へ移す／一番上の箱を運び出す） | 貪欲（次に出す箱の上を、最小の番号が一番大きい山へどかす）＋どかし方をビームサーチや乱択で改善 |
| [AHC027 Recurring Cleaning Route（掃除ロボットの巡回路）](../problems/ahc027.md) | 長期 | 全マスを通って出発点に戻る巡回路（同じマスを何度通ってもよい、長さ 10^5 以下） | 貪欲かビームサーチで巡回路を組み立て＋焼きなまし（訪問回数を汚れやすさの平方根に比例させる） |
| [AHC028 Lucky Words（キーボードで単語を全部打つ）](../problems/ahc028.md) | 短期 | 単語を並べる順列＋各文字をどのキーで打つか | 単語の順番を焼きなまし・ビームサーチ、キーの選び方は DP |
| [AHC029 Business Simulation Game（カードでプロジェクトを進めて所持金を増やす）](../problems/ahc029.md) | 長期 | 毎ターン「使うカード・対象・買うカード」を選ぶ（先のカードは見えない） | 価値を所持金に換算した貪欲＋上位の手だけ数ターン先まで試し打ち（モンテカルロ） |
| [AHC030 Polyomino Mining（油田の位置を占いと掘削で当てる）](../problems/ahc030.md) | 長期 | 見えない配置（各ポリオミノの位置）を、質問して当てる | ベイズ推定（配置の候補に確率をつける）＋焼きなましで有力な配置を集める＋得られる情報が多い質問を選ぶ |
| [AHC031 Event Hall（毎日ちがう面積の長方形に区切る）](../problems/ahc031.md) | 長期 | 日ごとに、正方形を N 個の長方形に区切る（前の日と仕切りを共有すると得） | 縦の列（短冊）に分けてから、列の中の並びを焼きなまし |
| [AHC032 Mod Stamp（スタンプを押して mod の合計を最大に）](../problems/ahc032.md) | 短期 | 「どのスタンプを、どこに押すか」を最大 81 個選ぶ（押す順番は関係ない） | 左上から1マスずつ値を確定させていくビームサーチ |
| [AHC033 Container Handling with Cranes（クレーンでコンテナを並べ替えて搬出）](../problems/ahc033.md) | 長期 | 5台のクレーンそれぞれの操作列（同じターンに同時に動く） | 運ぶ順番（タスク）を決め、クレーンへの割り当てをビームサーチ、動きは時間つきの最短路 |
| [AHC034 Leveling with a Dump Truck（ダンプカーで土を運んで平らにする）](../problems/ahc034.md) | 短期 | トラックの移動経路＋各マスで積む・降ろす量 | 経路を決めると運ぶ量は最小費用流で最適に決まる。経路を山登りで直す |
| [AHC035 Breed Improvement（種を畑に並べて交配し、最強の種を作る）](../problems/ahc035.md) | 短期 | 毎ターン、60 個から 36 個を選んで 6×6 のマス目に置く | 種と隣どうしの組に点をつけ、配置を貪欲または焼きなましで決める（評価関数の勝負） |
| [AHC036 Efficient Signal Control（信号を切り替えながら都市を順に訪ねる）](../problems/ahc036.md) | 長期 | 配列 A（頂点を並べたもの）＋経路＋信号の切り替え列 | 頂点を連結なグループに分けて A に並べる。グループ分けを焼きなまし、切り替えは DP |
| [AHC037 Soda（甘さと炭酸を足して全種類の飲料を作る）](../problems/ahc037.md) | 短期 | 原点を根にした木（辺は右・上向きだけ。途中に点を足してよい） | 右上の点から順に、2点を「共通の左下の点」にまとめていく貪欲。それをビームサーチにする |
| [AHC038 Tree Robot Arm（木の形のロボットアームでたこ焼きを運ぶ）](../problems/ahc038.md) | 長期 | アームの形（木と辺の長さ）＋毎ターンの操作列（移動・回転・つかむ/置く） | アームの形は決め打ちか数通り、操作はビームサーチ（深さ＝ターン、評価＝運び終えた数） |
| [AHC039 Purse Seine Fishing（サバを囲みイワシを避ける多角形）](../problems/ahc039.md) | 短期 | 軸に平行な辺だけの多角形1つ（頂点 1000 以下、周の長さ 4×10^5 以下） | 平面をマス目に区切り、マスの ON/OFF を焼きなまし（連結・穴なしを保つ。マス目を段階的に細かくする） |
| [AHC040 Packing Uncertain Rectangles](../problems/ahc040.md) | 長期 | 長方形を置く順・向き・押し付ける相手（配置の列）。大きさは誤差つきでしか見えない | 計測で大きさを推定（並べて和を測る＋尤度）→ 推定した大きさでビームサーチで詰める |
| [AHC041 Christmas Tree Cutting](../problems/ahc041.md) | 短期 | 各頂点の親（＝グラフを高さ H 以下の根付き木に分ける） | 各頂点の高さを状態にした焼きなまし／高さ 0 から順に頂点集合を決めるビームサーチ |
| [AHC042 Oni wa Soto, Fuku wa Uchi](../problems/ahc042.md) | 短期 | 行・列を1マスずらす操作の列 | ビームサーチ（＋操作列の山登り）／操作列の焼きなまし／乱数入りのルールベース貪欲のやり直し |
| [AHC043 Railway Company](../problems/ahc043.md) | 長期 | 駅の位置と、駅どうしをつなぐ木（辺＝線路、頂点の番号＝建てる順） | 駅を1つ足すことを1手にしたビームサーチ → 駅の木を焼きなまし |
| [AHC044 Cleaning Up](../problems/ahc044.md) | 短期 | 各頂点の行き先2つ（a_i, b_i）＝各頂点から2本出る有向グラフ | 行き先を変える焼きなまし（評価は短くしたシミュレーション、または「回数の半分ずつが流れる」という近似） |
| [AHC045 Oracle-Guided Road Network Planning](../problems/ahc045.md) | 長期 | 都市をサイズ指定の M グループに分け、各グループ内を木でつなぐ（座標は範囲でしか見えない） | クエリの答えから「この辺はあの辺より短い」の不等式を集めて座標を推定 → 全域木の辺を切る・つなぐ焼きなましでグループ分け |
| [AHC046 Skating with Blocks](../problems/ahc046.md) | 短期 | 移動・滑走・ブロックの設置と除去の行動列（目的地 40 個を決まった順に回る） | 目的地から目的地への最短経路（BFS）をつなぐ貪欲。差は「どこにブロックを置いて滑走で止まるか」で、後から過去にブロックを置く貪欲や、ブロックの置き場所の焼きなまし |
| [AHC047 Lovely Language Model](../problems/ahc047.md) | 短期 | 12 個の状態に付ける文字と、12×12 の遷移確率の表（各行の和が 100 の整数） | 遷移確率の表の焼きなまし（評価は出現確率を p^e などでならしたもの。文字は aabbccddeeff に固定） |
| [AHC048 Mixing on the Palette](../problems/ahc048.md) | 長期 | 仕切りの初期配置と、注入・取り出し・廃棄・仕切りの出し入れの操作列（目標色を 1000 個、順に作る） | 仕切りで「決まった分数の量を取り出す仕組み」を組み、目標色ごとに混ぜる色と量を選ぶ（1色ぶんを1手にしたビームサーチ）。T と D で仕組みを切り替える |
| [AHC049 Durability-Constrained Transport](../problems/ahc049.md) | 短期 | 箱を「1往復で運ぶグループ」に分け、各グループの中で拾う順を決める | グループ分けの焼きなまし（1個移す・2個入れ替え・末尾のまとまりの入れ替え。潰れる分け方は禁止） |
| [AHC050 Gamble on Ice](../problems/ahc050.md) | 短期 | 空きマスに岩を置く順番（順列） | 存在確率を DP で追いながらの貪欲（同点の決め方を工夫）＋乱数を変えてやり直し＋1個抜いて入れ直す改善 |
| [AHC051 Probabilistic Waste Sorting](../problems/ahc051.md) | 長期 | 各設置場所に置く分別器の種類と2つの出口の行き先（平面上で交差せず、閉路のない有向グラフ） | 分別器をほぼ一列に並べた形から始め、種類と行き先を変える焼きなまし（評価は前から・後ろからの確率 DP で差分、序盤は対数の和） |
| [AHC052 Single Controller Multiple Robots](../problems/ahc052.md) | 短期 | ボタン 10 個 × ロボット 10 台の動きの表と、押すボタンの列 | 「まず各ロボットを開始点へ運ぶ → 共通のジグザグ（蛇行）で一斉に塗る」に形を決め、開始点と向きを山登り・焼きなまし |
| [AHC053 Random Sum Game](../problems/ahc053.md) | 短期 | 500 個の数を自分で決め、あとから来る 50 個の目標値へ割り当てる | 数の作り方の設計＋半分全列挙で K 枚組を探す（別解: 等比数列＋貪欲＋山登り） |
| [AHC054 Treant's Forest](../problems/ahc054.md) | 長期 | マス目に木（障害物）を置いて迷路を作る | 配置を最初に全部決める。一本道＋袋小路の迷路を焼きなまし（評価は訪問回数の見積もりやシミュレーション） |
| [AHC055 Weakpoint](../problems/ahc055.md) | 短期 | 各武器の各回の攻撃先（割り当て）と、宝箱を開ける順番 | 貪欲で初期解 → 攻撃先の割り当てを直接焼きなまし（差分は O(1)） |
| [AHC056 Grid Turing Robot](../problems/ahc056.md) | 長期 | マス目の色塗り＋（色, 状態）ごとの遷移規則の表 | 経路を表す仕組みの構築（市松模様 → 滑る床）＋盤面の焼きなまし＋状態をまとめる山登り |
| [AHC057 Molecules](../problems/ahc057.md) | 短期 | 点を同じ大きさの組に分け、どの時刻にどの2点を結ぶかを決める（割り当て＋木＋時刻） | 先の位置で組分け → 近づいた所で結ぶ貪欲。組分けを焼きなまし（別解: 段階ごとの最小重みマッチング） |
| [AHC058 Apple Incremental Game](../problems/ahc058.md) | 短期 | 500 ターンの操作列（各ターンにどの機械を強化するか、何もしないか） | 「以後何もしなかったときの最終値」を評価にしたビームサーチ＋購入順序の焼きなまし |
| [AHC059 Stack to Match Pairs](../problems/ahc059.md) | 短期 | 400 枚のカードを拾う順番（順列。ペアが入れ子になる制約つき） | ペアを抜いて最良の位置へ入れ直す局所探索（区間を壊して作り直す／焼きなまし） |
| [AHC060 Ice Cream Collection](../problems/ahc060.md) | 短期 | 1 万手の移動の列＋各頂点の色をいつ変えるか | 「頂点ごとの切り替え時刻」を山登り・焼きなましし、移動は BFS の貪欲で決める |
| [AHC061 Multi-Player Territory Game](../problems/ahc061.md) | 長期 | 毎ターン、自分の駒の移動先を1つ選ぶ（相手は規則が公開された AI） | 相手のパラメータを推定し、候補の手ごとに先を乱数で何度も進めて平均で選ぶ（モンテカルロ法） |
| [AHC062 King's Tour](../problems/ahc062.md) | 短期 | 200×200 の全マスの訪問順（隣り合うマスへ進む一筆書き） | 盤面を幅 2〜4 の帯に分け、帯の中を「小さい値の道 → 大きい値の道」に分ける DP で構築。仕上げに焼きなまし |
| [AHC063 Colorful Ouroboros](../problems/ahc063.md) | 長期 | 蛇の移動の操作列（上下左右） | ビームサーチ（1マスずつ、または「次の餌まで行く」などのまとまりを1手にする） |
| [AHC064 Non-Crossing Railcar Rearrangement](../problems/ahc064.md) | 短期 | ターンごとの移動の組の列（線路の端から何両かをまとめて移す） | 1 ターンを1手とするビームサーチ（ターン内の交差しない移動の組は、線の番号順に組み立てる） |
| [AHC065 Conveyor Design（環状コンベアで箱を番号順に搬出）](../problems/ahc065.md) | 短期 | 閉路（コンベア）の配置＋それを回す操作列 | 構築（長い巡回路＋長さ2の入れ替えコンベア）＋貪欲 |
| [AHC066 Macro Controller（マクロ記録つきロボットで片付け）](../problems/ahc066.md) | 長期 | 操作列（F・R・L・S とマクロの記録 M・再生 P） | 差分更新のビームサーチ（位置・向き・手持ちで候補を分けて残す） |
| [AHC067 Castle Renovation with Linked Doors（連動する扉とスイッチで最短手数を伸ばす）](../problems/ahc067.md) | 短期 | 扉（最大50枚）とスイッチの配置 | 構築（指数回の往復を強いる仕掛け）＋残りの扉を焼きなまし |
| [AHC068 Rectangle Swap（長方形の半分どうしを入れ替えて整列）](../problems/ahc068.md) | 短期 | 操作列（長方形と向きの列） | 遠いマスから順に確定させる貪欲＋ビームサーチ（先を貪欲で最後まで進めて評価） |
| [AHC069 Picnic（公園にグループの場所を割り当てる）](../problems/ahc069.md) | 長期 | 来た順に「受けるか断るか」と領域（連結なマスの集合）を決める。既存のグループの移動もできる | 領域の候補を作って評価値で選ぶ貪欲（空きマスの将来の価値を見積もる）＋少数の玉突き移動 |
| [AHC070 Ward the Village（3種類の移動だけでお札を立てて回る）](../problems/ahc070.md) | 短期 | 3本の移動ベクトル＋各ターンの3択の列（長さ 10000） | ベクトルは決め打ち、3択の列を差分更新のビームサーチ（または短い先読みの DP） |
| [AHC071 Brick Cover（中央で支えるレンガで穴を覆う）](../problems/ahc071.md) | 短期 | レンガ（横長の長方形）の配置。行ごとの区切り方 | 上の行から下へのビームサーチ（状態は「下の行で覆う義務のある列」のビット列）。別解は行の仕切りの焼きなまし |
| [AHC072 Somersault Slimes（スライムの塔を宙返りで運んで巣へ帰す）](../problems/ahc072.md) | 長期 | 操作列（どの塔の上何匹を、どの向きへ何マス跳ばすか） | 1匹ずつ最短路で操作列に挿し込む構築＋数匹を抜いて挿し直す破壊再構築（焼きなましで受理） |
| [AHC073 Circles of Inversion（魔法陣で点対称に跳びながら順に巡る）](../problems/ahc073.md) | 短期 | 最初の魔法陣3個の位置＋操作列（歩く・転移） | 目的地を逆順に見たビームサーチ（状態は現在地と魔法陣3個の位置）＋山登りの後処理 |
| [AHC074 Layered Barcode Display（穴あきの紙を重ねてバーコードを表示）](../problems/ahc074.md) | 長期 | 紙 192 枚の模様の設計＋注文ごとの並べ替えの操作列 | 構築（階段状の紙＋1枚置けば多くの窓がそろう紙＋2商品で共有する紙）と、注文ごとの貪欲・小さな全探索 |
| [AHC075 Testcase Generation（部分和の個数を S に合わせる）](../problems/ahc075.md) | 短期 | 整数 k と長さ 60 の数列 a | 構成（桁で分けて上から決める／最後の数要素で個数を微調整）＋乱択の繰り返し |

## 手法別

上位の主な手法に、その言葉が入っている問題。1つの問題が2か所に出ることがある。

### 焼きなまし・山登り（46）

- [AHC001 AtCoder Ad（長方形の広告を重ならないように置く）](../problems/ahc001.md)：長方形の配置（各長方形の左上と右下の座標）
- [AHC002 Walking on Tiles（同じタイルを踏まずに歩く経路）](../problems/ahc002.md)：操作列（UDLR の経路。1本のパス）
- [AHC004 Alien's Genome Assembly（断片の文字列をマス目に埋め込む）](../problems/ahc004.md)：マス目を文字で埋める（20×20、端がつながっている）
- [AHC005 Patrolling（全部の道が見えるように巡回する）](../problems/ahc005.md)：訪問順（道を回る順番）＋最短路でつないだ操作列
- [AHC009 Robust Memory of Commuting Routes（確率で動かない移動の指示列）](../problems/ahc009.md)：操作列（UDLR の文字列、長さ 200 以下）
- [AHC010 Loop Lines（タイルを回して長い輪を2つ作る）](../problems/ahc010.md)：マス目（各タイルの回転 0〜3）。実際に持つのは輪2つの経路
- [AHC011 Sliding Tree Puzzle（スライドパズルで全域木を作る）](../problems/ahc011.md)：操作列（空きマスを動かす UDLR、2N^3 手まで）
- [AHC012 AtCoder 10th Anniversary（ケーキを直線で切ってイチゴの数を合わせる）](../problems/ahc012.md)：直線を 100 本まで引く（実際は縦線と横線の位置の列）
- [AHC013 Server Room（コンピュータを動かして同じ種類をケーブルでつなぐ）](../problems/ahc013.md)：操作列（移動の列＋接続の列。合計 100K 回まで）
- [AHC014 RectJoin（格子点に長方形で印を増やす）](../problems/ahc014.md)：操作列（長方形を1つずつ足す。後の操作が前の操作の印に依存する）
- [AHC017 Road Repair（道路工事の日程を割り振る）](../problems/ahc017.md)：割り当て（各辺を D 日のどれかに。1日 K 本まで）
- [AHC020 Broadcasting（放送局の出力とケーブルを決める）](../problems/ahc020.md)：集合を選ぶ（使う放送局）＋各局の半径。辺は使う局から自動で決める
- [AHC023 Crops on Grid（畑の区画に作物を割り当てる）](../problems/ahc023.md)：割り当て（作物 → 区画と植える月）。出入口からの道がふさがらない制約つき
- [AHC024 Topological Map（隣接関係を保ったまま地図を小さくする）](../problems/ahc024.md)：マス目の塗り分け（各マスの色。区の連結と、区どうしの隣接関係を保つ）
- [AHC025 Balancing by Balance（天秤だけで重さを均等に分ける）](../problems/ahc025.md)：割り当て（各アイテムを D 個の袋のどれかに）。重さは見えず、天秤の比較だけが使える
- [AHC027 Recurring Cleaning Route（掃除ロボットの巡回路）](../problems/ahc027.md)：全マスを通って出発点に戻る巡回路（同じマスを何度通ってもよい、長さ 10^5 以下）
- [AHC028 Lucky Words（キーボードで単語を全部打つ）](../problems/ahc028.md)：単語を並べる順列＋各文字をどのキーで打つか
- [AHC030 Polyomino Mining（油田の位置を占いと掘削で当てる）](../problems/ahc030.md)：見えない配置（各ポリオミノの位置）を、質問して当てる
- [AHC031 Event Hall（毎日ちがう面積の長方形に区切る）](../problems/ahc031.md)：日ごとに、正方形を N 個の長方形に区切る（前の日と仕切りを共有すると得）
- [AHC034 Leveling with a Dump Truck（ダンプカーで土を運んで平らにする）](../problems/ahc034.md)：トラックの移動経路＋各マスで積む・降ろす量
- [AHC035 Breed Improvement（種を畑に並べて交配し、最強の種を作る）](../problems/ahc035.md)：毎ターン、60 個から 36 個を選んで 6×6 のマス目に置く
- [AHC036 Efficient Signal Control（信号を切り替えながら都市を順に訪ねる）](../problems/ahc036.md)：配列 A（頂点を並べたもの）＋経路＋信号の切り替え列
- [AHC039 Purse Seine Fishing（サバを囲みイワシを避ける多角形）](../problems/ahc039.md)：軸に平行な辺だけの多角形1つ（頂点 1000 以下、周の長さ 4×10^5 以下）
- [AHC041 Christmas Tree Cutting](../problems/ahc041.md)：各頂点の親（＝グラフを高さ H 以下の根付き木に分ける）
- [AHC042 Oni wa Soto, Fuku wa Uchi](../problems/ahc042.md)：行・列を1マスずらす操作の列
- [AHC043 Railway Company](../problems/ahc043.md)：駅の位置と、駅どうしをつなぐ木（辺＝線路、頂点の番号＝建てる順）
- [AHC044 Cleaning Up](../problems/ahc044.md)：各頂点の行き先2つ（a_i, b_i）＝各頂点から2本出る有向グラフ
- [AHC045 Oracle-Guided Road Network Planning](../problems/ahc045.md)：都市をサイズ指定の M グループに分け、各グループ内を木でつなぐ（座標は範囲でしか見えない）
- [AHC046 Skating with Blocks](../problems/ahc046.md)：移動・滑走・ブロックの設置と除去の行動列（目的地 40 個を決まった順に回る）
- [AHC047 Lovely Language Model](../problems/ahc047.md)：12 個の状態に付ける文字と、12×12 の遷移確率の表（各行の和が 100 の整数）
- [AHC049 Durability-Constrained Transport](../problems/ahc049.md)：箱を「1往復で運ぶグループ」に分け、各グループの中で拾う順を決める
- [AHC051 Probabilistic Waste Sorting](../problems/ahc051.md)：各設置場所に置く分別器の種類と2つの出口の行き先（平面上で交差せず、閉路のない有向グラフ）
- [AHC052 Single Controller Multiple Robots](../problems/ahc052.md)：ボタン 10 個 × ロボット 10 台の動きの表と、押すボタンの列
- [AHC053 Random Sum Game](../problems/ahc053.md)：500 個の数を自分で決め、あとから来る 50 個の目標値へ割り当てる
- [AHC054 Treant's Forest](../problems/ahc054.md)：マス目に木（障害物）を置いて迷路を作る
- [AHC055 Weakpoint](../problems/ahc055.md)：各武器の各回の攻撃先（割り当て）と、宝箱を開ける順番
- [AHC056 Grid Turing Robot](../problems/ahc056.md)：マス目の色塗り＋（色, 状態）ごとの遷移規則の表
- [AHC057 Molecules](../problems/ahc057.md)：点を同じ大きさの組に分け、どの時刻にどの2点を結ぶかを決める（割り当て＋木＋時刻）
- [AHC058 Apple Incremental Game](../problems/ahc058.md)：500 ターンの操作列（各ターンにどの機械を強化するか、何もしないか）
- [AHC059 Stack to Match Pairs](../problems/ahc059.md)：400 枚のカードを拾う順番（順列。ペアが入れ子になる制約つき）
- [AHC060 Ice Cream Collection](../problems/ahc060.md)：1 万手の移動の列＋各頂点の色をいつ変えるか
- [AHC062 King's Tour](../problems/ahc062.md)：200×200 の全マスの訪問順（隣り合うマスへ進む一筆書き）
- [AHC067 Castle Renovation with Linked Doors（連動する扉とスイッチで最短手数を伸ばす）](../problems/ahc067.md)：扉（最大50枚）とスイッチの配置
- [AHC071 Brick Cover（中央で支えるレンガで穴を覆う）](../problems/ahc071.md)：レンガ（横長の長方形）の配置。行ごとの区切り方
- [AHC072 Somersault Slimes（スライムの塔を宙返りで運んで巣へ帰す）](../problems/ahc072.md)：操作列（どの塔の上何匹を、どの向きへ何マス跳ばすか）
- [AHC073 Circles of Inversion（魔法陣で点対称に跳びながら順に巡る）](../problems/ahc073.md)：最初の魔法陣3個の位置＋操作列（歩く・転移）

### ビームサーチ（24）

- [AHC004 Alien's Genome Assembly（断片の文字列をマス目に埋め込む）](../problems/ahc004.md)：マス目を文字で埋める（20×20、端がつながっている）
- [AHC011 Sliding Tree Puzzle（スライドパズルで全域木を作る）](../problems/ahc011.md)：操作列（空きマスを動かす UDLR、2N^3 手まで）
- [AHC019 Silhouette Block Puzzle Creation（2つのシルエットを共通のブロックで作る）](../problems/ahc019.md)：図形の配置（2つの立体のマスを、回転で一致するブロックの組に分ける）
- [AHC021 Pyramid Sorting（ピラミッドのボールを入れ替えて並べる）](../problems/ahc021.md)：操作列（隣り合う2個の入れ替えの列）
- [AHC026 Stack of Boxes（積まれた箱を番号順に運び出す）](../problems/ahc026.md)：操作列（箱 v から上をまとめて山 i へ移す／一番上の箱を運び出す）
- [AHC027 Recurring Cleaning Route（掃除ロボットの巡回路）](../problems/ahc027.md)：全マスを通って出発点に戻る巡回路（同じマスを何度通ってもよい、長さ 10^5 以下）
- [AHC028 Lucky Words（キーボードで単語を全部打つ）](../problems/ahc028.md)：単語を並べる順列＋各文字をどのキーで打つか
- [AHC032 Mod Stamp（スタンプを押して mod の合計を最大に）](../problems/ahc032.md)：「どのスタンプを、どこに押すか」を最大 81 個選ぶ（押す順番は関係ない）
- [AHC033 Container Handling with Cranes（クレーンでコンテナを並べ替えて搬出）](../problems/ahc033.md)：5台のクレーンそれぞれの操作列（同じターンに同時に動く）
- [AHC037 Soda（甘さと炭酸を足して全種類の飲料を作る）](../problems/ahc037.md)：原点を根にした木（辺は右・上向きだけ。途中に点を足してよい）
- [AHC038 Tree Robot Arm（木の形のロボットアームでたこ焼きを運ぶ）](../problems/ahc038.md)：アームの形（木と辺の長さ）＋毎ターンの操作列（移動・回転・つかむ/置く）
- [AHC040 Packing Uncertain Rectangles](../problems/ahc040.md)：長方形を置く順・向き・押し付ける相手（配置の列）。大きさは誤差つきでしか見えない
- [AHC041 Christmas Tree Cutting](../problems/ahc041.md)：各頂点の親（＝グラフを高さ H 以下の根付き木に分ける）
- [AHC042 Oni wa Soto, Fuku wa Uchi](../problems/ahc042.md)：行・列を1マスずらす操作の列
- [AHC043 Railway Company](../problems/ahc043.md)：駅の位置と、駅どうしをつなぐ木（辺＝線路、頂点の番号＝建てる順）
- [AHC048 Mixing on the Palette](../problems/ahc048.md)：仕切りの初期配置と、注入・取り出し・廃棄・仕切りの出し入れの操作列（目標色を 1000 個、順に作る）
- [AHC058 Apple Incremental Game](../problems/ahc058.md)：500 ターンの操作列（各ターンにどの機械を強化するか、何もしないか）
- [AHC063 Colorful Ouroboros](../problems/ahc063.md)：蛇の移動の操作列（上下左右）
- [AHC064 Non-Crossing Railcar Rearrangement](../problems/ahc064.md)：ターンごとの移動の組の列（線路の端から何両かをまとめて移す）
- [AHC066 Macro Controller（マクロ記録つきロボットで片付け）](../problems/ahc066.md)：操作列（F・R・L・S とマクロの記録 M・再生 P）
- [AHC068 Rectangle Swap（長方形の半分どうしを入れ替えて整列）](../problems/ahc068.md)：操作列（長方形と向きの列）
- [AHC070 Ward the Village（3種類の移動だけでお札を立てて回る）](../problems/ahc070.md)：3本の移動ベクトル＋各ターンの3択の列（長さ 10000）
- [AHC071 Brick Cover（中央で支えるレンガで穴を覆う）](../problems/ahc071.md)：レンガ（横長の長方形）の配置。行ごとの区切り方
- [AHC073 Circles of Inversion（魔法陣で点対称に跳びながら順に巡る）](../problems/ahc073.md)：最初の魔法陣3個の位置＋操作列（歩く・転移）

### 貪欲・構築（29）

- [AHC004 Alien's Genome Assembly（断片の文字列をマス目に埋め込む）](../problems/ahc004.md)：マス目を文字で埋める（20×20、端がつながっている）
- [AHC006 Food Delivery（1000 件から 50 件選んで集配する経路）](../problems/ahc006.md)：集合を選ぶ（50 件）＋訪問順（受け取りが届け先より前）
- [AHC008 Territory（柵を作ってペットを締め出す）](../problems/ahc008.md)：操作列（300 ターン、人ごとに 動く・柵を置く・何もしない）
- [AHC014 RectJoin（格子点に長方形で印を増やす）](../problems/ahc014.md)：操作列（長方形を1つずつ足す。後の操作が前の操作の印に依存する）
- [AHC015 Halloween Candy（箱を傾けて同じ味を固める）](../problems/ahc015.md)：操作列（毎ターン4方向から1つ選ぶ。次に来る場所は分からない）
- [AHC019 Silhouette Block Puzzle Creation（2つのシルエットを共通のブロックで作る）](../problems/ahc019.md)：図形の配置（2つの立体のマスを、回転で一致するブロックの組に分ける）
- [AHC020 Broadcasting（放送局の出力とケーブルを決める）](../problems/ahc020.md)：集合を選ぶ（使う放送局）＋各局の半径。辺は使う局から自動で決める
- [AHC021 Pyramid Sorting（ピラミッドのボールを入れ替えて並べる）](../problems/ahc021.md)：操作列（隣り合う2個の入れ替えの列）
- [AHC023 Crops on Grid（畑の区画に作物を割り当てる）](../problems/ahc023.md)：割り当て（作物 → 区画と植える月）。出入口からの道がふさがらない制約つき
- [AHC026 Stack of Boxes（積まれた箱を番号順に運び出す）](../problems/ahc026.md)：操作列（箱 v から上をまとめて山 i へ移す／一番上の箱を運び出す）
- [AHC027 Recurring Cleaning Route（掃除ロボットの巡回路）](../problems/ahc027.md)：全マスを通って出発点に戻る巡回路（同じマスを何度通ってもよい、長さ 10^5 以下）
- [AHC029 Business Simulation Game（カードでプロジェクトを進めて所持金を増やす）](../problems/ahc029.md)：毎ターン「使うカード・対象・買うカード」を選ぶ（先のカードは見えない）
- [AHC035 Breed Improvement（種を畑に並べて交配し、最強の種を作る）](../problems/ahc035.md)：毎ターン、60 個から 36 個を選んで 6×6 のマス目に置く
- [AHC037 Soda（甘さと炭酸を足して全種類の飲料を作る）](../problems/ahc037.md)：原点を根にした木（辺は右・上向きだけ。途中に点を足してよい）
- [AHC042 Oni wa Soto, Fuku wa Uchi](../problems/ahc042.md)：行・列を1マスずらす操作の列
- [AHC046 Skating with Blocks](../problems/ahc046.md)：移動・滑走・ブロックの設置と除去の行動列（目的地 40 個を決まった順に回る）
- [AHC050 Gamble on Ice](../problems/ahc050.md)：空きマスに岩を置く順番（順列）
- [AHC053 Random Sum Game](../problems/ahc053.md)：500 個の数を自分で決め、あとから来る 50 個の目標値へ割り当てる
- [AHC055 Weakpoint](../problems/ahc055.md)：各武器の各回の攻撃先（割り当て）と、宝箱を開ける順番
- [AHC056 Grid Turing Robot](../problems/ahc056.md)：マス目の色塗り＋（色, 状態）ごとの遷移規則の表
- [AHC057 Molecules](../problems/ahc057.md)：点を同じ大きさの組に分け、どの時刻にどの2点を結ぶかを決める（割り当て＋木＋時刻）
- [AHC060 Ice Cream Collection](../problems/ahc060.md)：1 万手の移動の列＋各頂点の色をいつ変えるか
- [AHC062 King's Tour](../problems/ahc062.md)：200×200 の全マスの訪問順（隣り合うマスへ進む一筆書き）
- [AHC065 Conveyor Design（環状コンベアで箱を番号順に搬出）](../problems/ahc065.md)：閉路（コンベア）の配置＋それを回す操作列
- [AHC067 Castle Renovation with Linked Doors（連動する扉とスイッチで最短手数を伸ばす）](../problems/ahc067.md)：扉（最大50枚）とスイッチの配置
- [AHC068 Rectangle Swap（長方形の半分どうしを入れ替えて整列）](../problems/ahc068.md)：操作列（長方形と向きの列）
- [AHC069 Picnic（公園にグループの場所を割り当てる）](../problems/ahc069.md)：来た順に「受けるか断るか」と領域（連結なマスの集合）を決める。既存のグループの移動もできる
- [AHC072 Somersault Slimes（スライムの塔を宙返りで運んで巣へ帰す）](../problems/ahc072.md)：操作列（どの塔の上何匹を、どの向きへ何マス跳ばすか）
- [AHC074 Layered Barcode Display（穴あきの紙を重ねてバーコードを表示）](../problems/ahc074.md)：紙 192 枚の模様の設計＋注文ごとの並べ替えの操作列

### 推定（ベイズ・最尤など）（9）

- [AHC003 Shortest Path Queries（見えない辺の長さを当てながら最短路）](../problems/ahc003.md)：質問して当てる（1000 回、経路を出して長さを聞く）
- [AHC016 Graphorean（ノイズに強いグラフで番号を伝える）](../problems/ahc016.md)：見分けやすいグラフを M 個設計し、壊されたグラフから元の番号を当てる
- [AHC018 Excavation（硬さの分からない岩盤を掘って水路を引く）](../problems/ahc018.md)：家と水源をつなぐ道（掘るマスの集合）と、叩くパワーの列。硬さは見えない
- [AHC022 Exploring Another Space（温度の配置と計測でワームホールの行き先を当てる）](../problems/ahc022.md)：自分で作る温度のマス目（目印）と計測の列で、見えない順列を当てる
- [AHC025 Balancing by Balance（天秤だけで重さを均等に分ける）](../problems/ahc025.md)：割り当て（各アイテムを D 個の袋のどれかに）。重さは見えず、天秤の比較だけが使える
- [AHC030 Polyomino Mining（油田の位置を占いと掘削で当てる）](../problems/ahc030.md)：見えない配置（各ポリオミノの位置）を、質問して当てる
- [AHC040 Packing Uncertain Rectangles](../problems/ahc040.md)：長方形を置く順・向き・押し付ける相手（配置の列）。大きさは誤差つきでしか見えない
- [AHC045 Oracle-Guided Road Network Planning](../problems/ahc045.md)：都市をサイズ指定の M グループに分け、各グループ内を木でつなぐ（座標は範囲でしか見えない）
- [AHC061 Multi-Player Territory Game](../problems/ahc061.md)：毎ターン、自分の駒の移動先を1つ選ぶ（相手は規則が公開された AI）

### モンテカルロ・プレイアウト（3）

- [AHC015 Halloween Candy（箱を傾けて同じ味を固める）](../problems/ahc015.md)：操作列（毎ターン4方向から1つ選ぶ。次に来る場所は分からない）
- [AHC029 Business Simulation Game（カードでプロジェクトを進めて所持金を増やす）](../problems/ahc029.md)：毎ターン「使うカード・対象・買うカード」を選ぶ（先のカードは見えない）
- [AHC061 Multi-Player Territory Game](../problems/ahc061.md)：毎ターン、自分の駒の移動先を1つ選ぶ（相手は規則が公開された AI）

### DP・最短路・フローなどの厳密な道具（13）

- [AHC009 Robust Memory of Commuting Routes（確率で動かない移動の指示列）](../problems/ahc009.md)：操作列（UDLR の文字列、長さ 200 以下）
- [AHC012 AtCoder 10th Anniversary（ケーキを直線で切ってイチゴの数を合わせる）](../problems/ahc012.md)：直線を 100 本まで引く（実際は縦線と横線の位置の列）
- [AHC018 Excavation（硬さの分からない岩盤を掘って水路を引く）](../problems/ahc018.md)：家と水源をつなぐ道（掘るマスの集合）と、叩くパワーの列。硬さは見えない
- [AHC028 Lucky Words（キーボードで単語を全部打つ）](../problems/ahc028.md)：単語を並べる順列＋各文字をどのキーで打つか
- [AHC033 Container Handling with Cranes（クレーンでコンテナを並べ替えて搬出）](../problems/ahc033.md)：5台のクレーンそれぞれの操作列（同じターンに同時に動く）
- [AHC036 Efficient Signal Control（信号を切り替えながら都市を順に訪ねる）](../problems/ahc036.md)：配列 A（頂点を並べたもの）＋経路＋信号の切り替え列
- [AHC050 Gamble on Ice](../problems/ahc050.md)：空きマスに岩を置く順番（順列）
- [AHC051 Probabilistic Waste Sorting](../problems/ahc051.md)：各設置場所に置く分別器の種類と2つの出口の行き先（平面上で交差せず、閉路のない有向グラフ）
- [AHC057 Molecules](../problems/ahc057.md)：点を同じ大きさの組に分け、どの時刻にどの2点を結ぶかを決める（割り当て＋木＋時刻）
- [AHC062 King's Tour](../problems/ahc062.md)：200×200 の全マスの訪問順（隣り合うマスへ進む一筆書き）
- [AHC070 Ward the Village（3種類の移動だけでお札を立てて回る）](../problems/ahc070.md)：3本の移動ベクトル＋各ターンの3択の列（長さ 10000）
- [AHC072 Somersault Slimes（スライムの塔を宙返りで運んで巣へ帰す）](../problems/ahc072.md)：操作列（どの塔の上何匹を、どの向きへ何マス跳ばすか）
- [AHC074 Layered Barcode Display（穴あきの紙を重ねてバーコードを表示）](../problems/ahc074.md)：紙 192 枚の模様の設計＋注文ごとの並べ替えの操作列

### そのほか（2）

- [AHC007 Online MST（辺が1本ずつ来て、その場で採用を決める全域木）](../problems/ahc007.md)：未来の辺の長さを乱数で何通りも作り、採用・不採用の両方でクラスカルして比べる
- [AHC075 Testcase Generation（部分和の個数を S に合わせる）](../problems/ahc075.md)：構成（桁で分けて上から決める／最後の数要素で個数を微調整）＋乱択の繰り返し
