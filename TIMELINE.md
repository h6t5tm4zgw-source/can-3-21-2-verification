# CAN(3,21,2)研究　実施時系列とOpenAI向け報告（送信前原稿）
2027年1月1日／匿名版

## 1. 目的と結果
18行21列の二値強度3被覆配列が存在するかを調べた。19行の上界と18行の下界が既知だった。最終的に18行の不存在を扱う公開計算援用証明2件を独立に再実行し、既存の独自排除条件を組み合わせた別の厳密探索も完了。CAN(3,21,2)=CAN(3,22,2)=19という計算援用の結論を裏付けた。先行する公開結果があるので世界初とは主張しない。独自のハイブリッド探索のLean化は部分的。これとは別に、Raviの公開形式証明をMacで最終定理まで独立再現した。

## 2. 時系列（JST）
| 時刻 | 到達点・意思決定 |
|---|---|
| 12/30 23:47 | 問題設定、既知上下界、正例・反例探索の開始 |
| 12/31 18:21 | CP82、行距離等の構造的必要条件 |
| 12/31 23:08 | Workの独立検討：特別辺排除、2実装による証拠 |
| 12/31 23:36 | CP185、先行する2セル排除と整合性の確認 |
| 1/1 04:04 | CP227、m=8のケースの進展 |
| 06:03 | CP243、再開地点を確認 |
| 07:51 | CP258、継続価値のレビュー |
| 08:33 | CP265、別方式を12ケースで比較。ノード数2.043倍、改善なしのため保留 |
| 11:13 | CP288付近、Workによる別経路の検討 |
| 11:30 | 使用制限で中断。未検証結果を証明に数えない |
| 12:00 | CP300、(3,5,5,5)形の排除。旧探索空間の63.04649%を除外 |
| 13:00 | CP313、旧分類の残数12,609,232、必須起点109 |
| 13:00–13:09 | 公開GitHubの先行研究を確認し、公開結果の再現に重点を移す。CP314、固定コミットの再実行 |
| 13:12 | CP315、独立した有限算術チェックとLean検証 |
| 13:18 | CP316、11,230起点のうち既存制約で8,562を直接排除、残り2,668 |
| 13:24 | CP318、独立の厳密探索1で全2,668を排除 |
| 13:27–13:28 | CP319、探索2も排除、全ID・候補数一致、検証済み結果の保存と報告 |
| 13:43頃 | Leanで19×22上界と、18×21不存在を仮定した最小性を検証 |
| 14:00頃–16:35 | 公開Lean証明の段階実行、依存・Mac互換性の解決、累計103モジュール通過 |
| 17:23 | 第4段階まで累計330モジュール通過 |
| 18:09 | 第5段階完了、累計619 |
| 18:53 | 第6段階完了、累計847 |
| 19:45 | 第7段階完了、起点1,072件一致、累計904 |
| 22:59 | 全190バッチ、最終定理minima通過、累計1,123（テキストログ1,072件＋初期対話報告51件） |

開始からCP319の計算援用結果まで約37時間40分、公開Lean証明の最終定理確認まで約47時間12分（壁時計時間）。途中の中断、ユーザー確認、別環境の計算などを含み、連続稼働時間や計算資源の正確な使用量ではない。

## 3. 有用だった設計
- 研究目的は固定し、仮説・手法のみ変更。必要条件と十分条件を区別。
- チェックポイントの証拠・ハッシュ・再開地点を保存し、未検証の結果を採用しない。
- 反証、正例、境界条件、独立実装による再計算で誤りの検出確率を高める。
- 進展のない経路をレビューで保留。異なる探索空間の除外率を加算しない。
- WorkとDotの役割を分け、独立検討を証拠として回収。高性能モデルからの回答自体を証明とみなさない。
- 公開結果の発見後は優先権争いではなく再現性と補完的検証を重視。第三者の先行成果を明記。
- Leanでは独自ハイブリッド探索の部分形式化と別研究者の公開完全形式証明の独立再現を分離。

## 4. OpenAIに伝えたい改善点
長期研究の有効なチェックポイントを使った中断・再開、使用制限時の未完了状態の保持、複数の独立検証環境間の引継ぎ、計算証明と形式証明の連携を支援する機能は特に有用。今回の成果がモデル性能の一般的優位性を証明するわけではない。匿名の研究記録は本人が内容を確認して共有するためのもの。送信・公開は実施していない。


## English chronology summary
- 30 December 2026 23:47 JST: investigation starts from bounds 18 and 19.
- 31 December: structural reductions, case families, separate Work investigation, independently checked exclusions and checkpoint recovery.
- 1 January 08:33 JST: alternative discarded after 2.043x node count on a 12-case comparison.
- 12:00: 3-5-5-5 pattern exclusion; old classification reduced by 63.04649%.
- 13:00: search of public predecessors, fixed-revision replay; CP313 old-space remainder 12,609,232.
- 13:18–13:28: hybrid prune (8,562/11,230); both exact implementations exclude remaining 2,668. CP319 computational verification.
- Afternoon: original conditional Lean checks; separate upstream Lean replay, environment adaptation, missing dependency recovery.
- 18:09 / 18:53 / 19:45: cumulative module counts 619 / 847 / 904; latest step reproduces the 1,072 marked starting records exactly.
- 22:59: upstream final 190/190 batches and unconditional theorem with standard axioms; cumulative pass reports 1,123, including 1,072 distinct text-log entries.
- No priority claim or peer-reviewed acceptance; elapsed wall-clock time about 47h12m to the final formal replay.
